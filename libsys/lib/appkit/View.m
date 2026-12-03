/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * View: the view tree, the coordinate systems and the display. A view
 * has a transform from its bounds to its superview: translate to the
 * frame origin, rotate by the frame angle, flip if necessary, rotate by
 * the bounds angle, scale the bounds size to the frame size, and
 * translate by the bounds origin. lockFocus sends this transform to the
 * current Display PostScript context.
 */
#import "appkitpriv.h"
#import <appkit/View.h>
#import <appkit/Window.h>
#import <dpsclient/dpsNeXT.h>
#import <dpsclient/psops.h>
#include <math.h>
#include <stdlib.h>

const _NXMatrix _NXIdentity = {1, 0, 0, 1, 0, 0};

/* Return m1 after m2. */
_NXMatrix
_NXMatrixConcat(_NXMatrix m1, _NXMatrix m2)
{
    _NXMatrix r;

    r.a = m1.a * m2.a + m1.c * m2.b;
    r.b = m1.b * m2.a + m1.d * m2.b;
    r.c = m1.a * m2.c + m1.c * m2.d;
    r.d = m1.b * m2.c + m1.d * m2.d;
    r.tx = m1.a * m2.tx + m1.c * m2.ty + m1.tx;
    r.ty = m1.b * m2.tx + m1.d * m2.ty + m1.ty;
    return r;
}

/* Return the inverse of m. */
_NXMatrix
_NXMatrixInvert(_NXMatrix m)
{
    float det = m.a * m.d - m.b * m.c;
    _NXMatrix r;

    if (det == 0)
        return _NXIdentity;
    r.a = m.d / det;
    r.b = -m.b / det;
    r.c = -m.c / det;
    r.d = m.a / det;
    r.tx = -(r.a * m.tx + r.c * m.ty);
    r.ty = -(r.b * m.tx + r.d * m.ty);
    return r;
}

/* Transform a point. */
NXPoint
_NXMatrixApply(_NXMatrix m, NXPoint p)
{
    NXPoint q;

    q.x = m.a * p.x + m.c * p.y + m.tx;
    q.y = m.b * p.x + m.d * p.y + m.ty;
    return q;
}

/* Transform a rectangle; return the rectangle around the result. */
NXRect
_NXMatrixApplyRect(_NXMatrix m, const NXRect *r)
{
    NXPoint p[4];
    NXRect out;
    float x0, y0, x1, y1;
    int i;

    p[0] = r->origin;
    p[1].x = r->origin.x + r->size.width;
    p[1].y = r->origin.y;
    p[2].x = r->origin.x;
    p[2].y = r->origin.y + r->size.height;
    p[3].x = p[1].x;
    p[3].y = p[2].y;
    for (i = 0; i < 4; i++)
        p[i] = _NXMatrixApply(m, p[i]);
    x0 = x1 = p[0].x;
    y0 = y1 = p[0].y;
    for (i = 1; i < 4; i++) {
        x0 = p[i].x < x0 ? p[i].x : x0;
        x1 = p[i].x > x1 ? p[i].x : x1;
        y0 = p[i].y < y0 ? p[i].y : y0;
        y1 = p[i].y > y1 ? p[i].y : y1;
    }
    out.origin.x = x0;
    out.origin.y = y0;
    out.size.width = x1 - x0;
    out.size.height = y1 - y0;
    return out;
}

/* Return a translation. */
static _NXMatrix
translation(float x, float y)
{
    _NXMatrix m = _NXIdentity;

    m.tx = x;
    m.ty = y;
    return m;
}

/* Return a rotation by angle degrees. */
static _NXMatrix
rotation(float angle)
{
    _NXMatrix m = _NXIdentity;
    double r = angle * M_PI / 180.0;

    if (angle == 0)
        return m;
    m.a = m.d = (float)cos(r);
    m.b = (float)sin(r);
    m.c = -m.b;
    return m;
}

/* Return a scale. */
static _NXMatrix
scaling(float sx, float sy)
{
    _NXMatrix m = _NXIdentity;

    m.a = sx;
    m.d = sy;
    return m;
}

/* The focus stack. */
List *
_NXFocusStack(void)
{
    static List *stack;

    if (!stack)
        stack = [[List alloc] init];
    return stack;
}

@implementation View

/* Make a view with the frame. */
+ newFrame:(const NXRect *)frameRect
{
    return [[self alloc] initFrame:frameRect];
}

/* Make a view with an empty frame. */
+ new { return [[self alloc] init]; }

/* Initialize a view with an empty frame. */
- init
{
    return [self initFrame:NULL];
}

/* Initialize a view with the frame. The bounds have the size of the
 * frame and the origin (0, 0). */
- initFrame:(const NXRect *)frameRect
{
    [super init];
    if (frameRect)
        frame = *frameRect;
    bounds.origin.x = bounds.origin.y = 0;
    bounds.size = frame.size;
    subviews = [[List alloc] init];
    _vFlags.autoresizeSubviews = 0;
    vFlags.noClip = 0;
    return self;
}

/* Finish reading: the subviews get their superview. */
- awake
{
    unsigned i, n = [subviews count];

    [super awake];
    for (i = 0; i < n; i++)
        [[subviews objectAt:i] _setSuperview:self];
    return self;
}

/* Free the view and its subviews. */
- free
{
    if (superview)
        [self removeFromSuperview];
    while ([subviews count])
        [[subviews lastObject] free];
    [subviews free];
    return [super free];
}

/* Return the window. */
- window
{
    return window;
}

/* Return the superview. */
- superview
{
    return superview;
}

/* Return the list of the subviews. */
- subviews
{
    return subviews;
}

/* Return YES if the view is aView or one of its descendants. */
- (BOOL)isDescendantOf:aView
{
    id v;

    for (v = self; v; v = [v superview])
        if (v == aView)
            return YES;
    return NO;
}

/* Find the closest view that is an ancestor of both views. */
- findAncestorSharedWith:aView
{
    id v;

    for (v = self; v; v = [v superview])
        if ([aView isDescendantOf:v])
            return v;
    return nil;
}

/* Find the closest opaque ancestor, or the view itself. */
- opaqueAncestor
{
    id v;

    for (v = self;[v superview]; v = [v superview])
        if ([v isOpaque])
            return v;
    return v;
}

/* Set the superview and the window of the view only. */
- _setSuperview:aView
{
    superview = aView;
    nextResponder = aView;
    [self windowChanged:aView ? [aView window] : nil];
    return self;
}

/* Add a subview above the others. */
- addSubview:aView
{
    return [self addSubview:aView:NX_ABOVE relativeTo:nil];
}

/* Add a subview above or below otherView (nil: all the others). */
- addSubview:aView :(int)place relativeTo:otherView
{
    unsigned i;

    if (!aView || aView == self || [self isDescendantOf:aView])
        return nil;
    if ([aView superview])
        [aView removeFromSuperview];
    i = otherView ? [subviews indexOf:otherView] : NX_NOT_IN_LIST;
    if (i == NX_NOT_IN_LIST)
        i = place == NX_BELOW ? 0 : [subviews count];
    else if (place != NX_BELOW)
        i++;
    [subviews insertObject:aView at:i];
    [aView _setSuperview:self];
    [aView setNeedsDisplay:YES];
    return aView;
}

/* The view moves to another window: change the window of the subviews. */
- windowChanged:newWindow
{
    unsigned i, n = [subviews count];

    if (window && window != newWindow && [window firstResponder] == self)
        [window makeFirstResponder:window];
    window = newWindow;
    for (i = 0; i < n; i++)
        [[subviews objectAt:i] windowChanged:newWindow];
    return self;
}

/* Remove the view from its superview. */
- removeFromSuperview
{
    if (!superview)
        return self;
    if ([_NXFocusStack() indexOf:self] != NX_NOT_IN_LIST)
        [self unlockFocus];
    [[superview subviews] removeObject:self];
    [superview setNeedsDisplay:YES];
    superview = nil;
    nextResponder = nil;
    [self windowChanged:nil];
    return self;
}

/* Put newView at the place of oldView. */
- replaceSubview:oldView with:newView
{
    unsigned i = [subviews indexOf:oldView];

    if (i == NX_NOT_IN_LIST || !newView)
        return nil;
    if ([newView superview])
        [newView removeFromSuperview];
    [oldView removeFromSuperview];
    [subviews insertObject:newView at:i];
    [newView _setSuperview:self];
    return oldView;
}

/* Find the view with the tag in the view and its descendants. */
- findViewWithTag:(int)aTag
{
    unsigned i, n = [subviews count];
    id v;

    if ([self tag] == aTag)
        return self;
    for (i = 0; i < n; i++)
        if ((v = [[subviews objectAt:i] findViewWithTag:aTag]) != nil)
            return v;
    return nil;
}

/* A view has the tag -1. */
- (int)tag
{
    return -1;
}

/* Send descendantFrameChanged: to the superview when the frame changes. */
- notifyAncestorWhenFrameChanged:(BOOL)flag
{
    _vFlags.needsAncestorNotify = flag;
    return self;
}

/* Stop or start the notifications for a time. */
- suspendNotifyAncestorWhenFrameChanged:(BOOL)flag
{
    if (flag) {
        _vFlags.ancestorNotifyWasEnabled = _vFlags.needsAncestorNotify;
        _vFlags.needsAncestorNotify = 0;
    } else {
        _vFlags.needsAncestorNotify = _vFlags.ancestorNotifyWasEnabled;
    }
    return self;
}

/* Send descendantFlipped: to the superview when the view flips. */
- notifyWhenFlipped:(BOOL)flag
{
    _vFlags.notifyWhenFlipped = flag;
    return self;
}

/* A descendant changed its frame: tell the superview if necessary. */
- descendantFrameChanged:sender
{
    if (_vFlags.needsAncestorNotify && superview)
        [superview descendantFrameChanged:sender];
    return self;
}

/* A descendant flipped: tell the superview if necessary. */
- descendantFlipped:sender
{
    if (_vFlags.notifyWhenFlipped && superview)
        [superview descendantFlipped:sender];
    return self;
}

/* Tell each subview that the size changed. */
- resizeSubviews:(const NXSize *)oldSize
{
    unsigned i, n = [subviews count];

    for (i = 0; i < n; i++)
        [[subviews objectAt:i] superviewSizeChanged:oldSize];
    return self;
}

/* Divide delta between the flexible parts of one axis. */
static void
autosize(float *origin, float *size, float delta, int minFlex, int sizeFlex, int maxFlex)
{
    int n = minFlex + sizeFlex + maxFlex;

    if (n == 0)
        return;
    delta /= n;
    if (minFlex)
        *origin += delta;
    if (sizeFlex)
        *size += delta;
}

/* Change the frame for the new size of the superview, as the autosizing
 * mask tells. */
- superviewSizeChanged:(const NXSize *)oldSize
{
    NXRect r = frame, sb;
    unsigned m = _vFlags.autosizing;

    if (!superview || !oldSize || m == NX_NOTSIZABLE)
        return self;
    [superview getBounds:&sb];
    autosize(&r.origin.x, &r.size.width, sb.size.width - oldSize->width,
             (m & NX_MINXMARGINSIZABLE) != 0, (m & NX_WIDTHSIZABLE) != 0,
             (m & NX_MAXXMARGINSIZABLE) != 0);
    autosize(&r.origin.y, &r.size.height, sb.size.height - oldSize->height,
             (m & NX_MINYMARGINSIZABLE) != 0, (m & NX_HEIGHTSIZABLE) != 0,
             (m & NX_MAXYMARGINSIZABLE) != 0);
    [self setFrame:&r];
    return self;
}

/* Resize the subviews when the size of the view changes. */
- setAutoresizeSubviews:(BOOL)flag
{
    _vFlags.autoresizeSubviews = flag;
    return self;
}

/* Set the autosizing mask. */
- setAutosizing:(unsigned int)mask
{
    _vFlags.autosizing = mask & 63;
    return self;
}

/* Return the autosizing mask. */
- (unsigned int)autosizing
{
    return _vFlags.autosizing;
}

/* Move the frame origin. */
- moveTo:(NXCoord)x :(NXCoord)y
{
    NXRect r = frame;

    r.origin.x = x;
    r.origin.y = y;
    return [self setFrame:&r];
}

/* Change the frame size. */
- sizeTo:(NXCoord)width :(NXCoord)height
{
    NXRect r = frame;

    r.size.width = width;
    r.size.height = height;
    return [self setFrame:&r];
}

/* Set the frame. The bounds keep their scale. The subviews resize if
 * autoresizeSubviews is set. */
- setFrame:(const NXRect *)frameRect
{
    NXSize old = bounds.size, oldFrame = frame.size;

    if (!frameRect)
        return self;
    frame = *frameRect;
    if (oldFrame.width != 0)
        bounds.size.width *= frame.size.width / oldFrame.width;
    else
        bounds.size.width = frame.size.width;
    if (oldFrame.height != 0)
        bounds.size.height *= frame.size.height / oldFrame.height;
    else
        bounds.size.height = frame.size.height;
    if (_vFlags.autoresizeSubviews &&
        (old.width != bounds.size.width || old.height != bounds.size.height))
        [self resizeSubviews:&old];
    if (superview)
        [superview descendantFrameChanged:self];
    [self setNeedsDisplay:YES];
    return self;
}

/* Set the angle of the frame. */
- rotateTo:(NXCoord)angle
{
    _frameAngle = angle;
    [self setNeedsDisplay:YES];
    return self;
}

/* Move the frame origin by a distance. */
- moveBy:(NXCoord)deltaX :(NXCoord)deltaY
{
    return [self moveTo:frame.origin.x + deltaX:frame.origin.y + deltaY];
}

/* Change the frame size by an amount. */
- sizeBy:(NXCoord)deltaWidth :(NXCoord)deltaHeight
{
    return [self sizeTo:frame.size.width + deltaWidth:frame.size.height + deltaHeight];
}

/* Rotate the frame by an angle. */
- rotateBy:(NXCoord)deltaAngle
{
    return [self rotateTo:_frameAngle + deltaAngle];
}

/* Get the frame. */
- getFrame:(NXRect *)theRect
{
    if (theRect)
        *theRect = frame;
    return self;
}

/* Return the angle of the frame. */
- (float)frameAngle
{
    return _frameAngle;
}

/* Set the origin of the bounds. */
- setDrawOrigin:(NXCoord)x :(NXCoord)y
{
    bounds.origin.x = x;
    bounds.origin.y = y;
    return self;
}

/* Set the size of the bounds (this scales the view). */
- setDrawSize:(NXCoord)width :(NXCoord)height
{
    bounds.size.width = width;
    bounds.size.height = height;
    return self;
}

/* Set the angle of the bounds. */
- setDrawRotation:(NXCoord)angle
{
    _boundsAngle = angle;
    return self;
}

/* Move the origin of the coordinates by x and y (in view units). */
- translate:(NXCoord)x :(NXCoord)y
{
    bounds.origin.x -= x;
    bounds.origin.y -= y;
    return self;
}

/* Scale the coordinates by x and y. */
- scale:(NXCoord)x :(NXCoord)y
{
    if (x != 0 && y != 0) {
        bounds.origin.x /= x;
        bounds.origin.y /= y;
        bounds.size.width /= x;
        bounds.size.height /= y;
    }
    return self;
}

/* Rotate the coordinates by an angle. */
- rotate:(NXCoord)angle
{
    _boundsAngle += angle;
    return self;
}

/* Get the bounds. */
- getBounds:(NXRect *)theRect
{
    if (theRect)
        *theRect = bounds;
    return self;
}

/* Return the angle of the bounds. */
- (float)boundsAngle
{
    return _boundsAngle;
}

/* Make the y axis go down. */
- setFlipped:(BOOL)flag
{
    if (vFlags.needsFlipped != flag) {
        vFlags.needsFlipped = flag;
        if (_vFlags.notifyWhenFlipped && superview)
            [superview descendantFlipped:self];
    }
    return self;
}

/* Return YES if the y axis goes down. */
- (BOOL)isFlipped
{
    return vFlags.needsFlipped;
}

/* Return YES if the view or an ancestor is rotated. */
- (BOOL)isRotatedFromBase
{
    id v;

    for (v = self; v; v = [v superview])
        if ([v frameAngle] != 0 || [v boundsAngle] != 0)
            return YES;
    return NO;
}

/* Return YES if the view or an ancestor is rotated or scaled. */
- (BOOL)isRotatedOrScaledFromBase
{
    _NXMatrix m = [self _baseMatrix];

    return m.b != 0 || m.c != 0 || fabsf(m.a) != 1 || fabsf(m.d) != 1;
}

/* Tell that the view fills its frame. */
- setOpaque:(BOOL)flag
{
    vFlags.opaque = flag;
    return self;
}

/* Return YES if the view fills its frame. */
- (BOOL)isOpaque
{
    return vFlags.opaque;
}

/* The transform from the bounds to the superview. */
- (_NXMatrix)_superMatrix
{
    _NXMatrix m = translation(frame.origin.x, frame.origin.y);
    float sx = bounds.size.width != 0 ? frame.size.width / bounds.size.width : 1;
    float sy = bounds.size.height != 0 ? frame.size.height / bounds.size.height : 1;

    m = _NXMatrixConcat(m, rotation(_frameAngle));
    if (vFlags.needsFlipped)
        m = _NXMatrixConcat(m, _NXMatrixConcat(translation(0, frame.size.height), scaling(1, -1)));
    m = _NXMatrixConcat(m, rotation(_boundsAngle));
    m = _NXMatrixConcat(m, scaling(sx, sy));
    return _NXMatrixConcat(m, translation(-bounds.origin.x, -bounds.origin.y));
}

/* The transform from the bounds to the window base. */
- (_NXMatrix)_baseMatrix
{
    _NXMatrix m = [self _superMatrix];
    id v;

    for (v = superview; v; v = [v superview])
        m = _NXMatrixConcat([v _superMatrix], m);
    return m;
}

/* The transform from a view (nil: the base) to the base. */
static _NXMatrix
to_base(id view)
{
    return view ? [view _baseMatrix] : _NXIdentity;
}

/* Change a point from the superview to the view. */
- convertPointFromSuperview:(NXPoint *)aPoint
{
    *aPoint = _NXMatrixApply(_NXMatrixInvert([self _superMatrix]), *aPoint);
    return self;
}

/* Change a point from the view to the superview. */
- convertPointToSuperview:(NXPoint *)aPoint
{
    *aPoint = _NXMatrixApply([self _superMatrix], *aPoint);
    return self;
}

/* Change a rectangle from the superview to the view. */
- convertRectFromSuperview:(NXRect *)aRect
{
    *aRect = _NXMatrixApplyRect(_NXMatrixInvert([self _superMatrix]), aRect);
    return self;
}

/* Change a rectangle from the view to the superview. */
- convertRectToSuperview:(NXRect *)aRect
{
    *aRect = _NXMatrixApplyRect([self _superMatrix], aRect);
    return self;
}

/* Change a point from aView (nil: the window base) to the view. */
- convertPoint:(NXPoint *)aPoint fromView:aView
{
    _NXMatrix m = _NXMatrixConcat(_NXMatrixInvert([self _baseMatrix]), to_base(aView));

    *aPoint = _NXMatrixApply(m, *aPoint);
    return self;
}

/* Change a point from the view to aView (nil: the window base). */
- convertPoint:(NXPoint *)aPoint toView:aView
{
    _NXMatrix m = _NXMatrixConcat(_NXMatrixInvert(to_base(aView)), [self _baseMatrix]);

    *aPoint = _NXMatrixApply(m, *aPoint);
    return self;
}

/* Change a size with a transform. The result is not negative. */
static void
convert_size(_NXMatrix m, NXSize *s)
{
    float w = m.a * s->width + m.c * s->height;
    float h = m.b * s->width + m.d * s->height;

    s->width = fabsf(w);
    s->height = fabsf(h);
}

/* Change a size from aView to the view. */
- convertSize:(NXSize *)aSize fromView:aView
{
    convert_size(_NXMatrixConcat(_NXMatrixInvert([self _baseMatrix]), to_base(aView)), aSize);
    return self;
}

/* Change a size from the view to aView. */
- convertSize:(NXSize *)aSize toView:aView
{
    convert_size(_NXMatrixConcat(_NXMatrixInvert(to_base(aView)), [self _baseMatrix]), aSize);
    return self;
}

/* Change a rectangle from aView to the view. */
- convertRect:(NXRect *)aRect fromView:aView
{
    _NXMatrix m = _NXMatrixConcat(_NXMatrixInvert([self _baseMatrix]), to_base(aView));

    *aRect = _NXMatrixApplyRect(m, aRect);
    return self;
}

/* Change a rectangle from the view to aView. */
- convertRect:(NXRect *)aRect toView:aView
{
    _NXMatrix m = _NXMatrixConcat(_NXMatrixInvert(to_base(aView)), [self _baseMatrix]);

    *aRect = _NXMatrixApplyRect(m, aRect);
    return self;
}

/* Make the edges of a rectangle fall on whole base units. */
- centerScanRect:(NXRect *)aRect
{
    NXRect r = *aRect;
    float x1, y1;

    [self convertRect:&r toView:nil];
    x1 = floorf(r.origin.x + r.size.width + 0.5f);
    y1 = floorf(r.origin.y + r.size.height + 0.5f);
    r.origin.x = floorf(r.origin.x + 0.5f);
    r.origin.y = floorf(r.origin.y + 0.5f);
    r.size.width = x1 - r.origin.x;
    r.size.height = y1 - r.origin.y;
    [self convertRect:&r fromView:nil];
    *aRect = r;
    return self;
}

/* Return YES if the view can draw now: it is in a window, the window
 * displays, and there is a current context. */
- (BOOL)canDraw
{
    return window && [window isDisplayEnabled] && DPSGetCurrentContext() != NULL;
}

/* Display the view at each change (the default). */
- setAutodisplay:(BOOL)flag
{
    vFlags.disableAutodisplay = !flag;
    return self;
}

/* Return YES if the view displays at each change. */
- (BOOL)isAutodisplay
{
    return !vFlags.disableAutodisplay;
}

/* Note that the view must display. */
- setNeedsDisplay:(BOOL)flag
{
    id v;

    vFlags.needsDisplay = flag;
    if (flag)
        for (v = superview; v; v = [v superview])
            [v _markDirtySubview];
    return self;
}

/* Note that a subview must display. */
- _markDirtySubview
{
    vFlags._hasDirtySubview = 1;
    return self;
}

/* Return YES if the view must display. */
- (BOOL)needsDisplay
{
    return vFlags.needsDisplay;
}

/* The view changed: display it now, or later if autodisplay is off. */
- update
{
    if ([self isAutodisplay])
        return [self display];
    return [self setNeedsDisplay:YES];
}

/* Draw in the coordinates of the superview. */
- drawInSuperview
{
    vFlags.drawInSuperview = 1;
    return self;
}

/* There is no window server, thus no graphics states. */
- (int)gState
{
    return 0;
}

/* Ask for a graphics state. */
- allocateGState
{
    _vFlags.wantsGState = 1;
    return self;
}

/* Release the graphics state. */
- freeGState
{
    _vFlags.wantsGState = 0;
    return self;
}

/* Send initGState when the graphics state is made. */
- notifyToInitGState:(BOOL)flag
{
    _vFlags.notifyToInitGState = flag;
    return self;
}

/* Initialize the graphics state. Subclasses add to it. */
- initGState
{
    return self;
}

/* Make the graphics state again. */
- renewGState
{
    vFlags.validGState = 0;
    return self;
}

/* Clip to the frame. Subclasses can clip to another area. */
- clipToFrame:(const NXRect *)frameRect
{
    if (frameRect && DPSGetCurrentContext())
        PSrectclip(frameRect->origin.x, frameRect->origin.y, frameRect->size.width,
                   frameRect->size.height);
    return self;
}

/* Make the view the focus: the drawing goes to its coordinates. Send
 * gsave, the transform and the clip to the current context. */
- (BOOL)lockFocus
{
    _NXMatrix m = [self _baseMatrix];
    float matrix[6];

    [_NXFocusStack() addObject:self];
    if (!DPSGetCurrentContext())
        return YES;
    PSgsave();
    if (!vFlags.noClip && ![self isRotatedFromBase]) {
        NXRect f = frame;
        if (superview)
            f = _NXMatrixApplyRect([superview _baseMatrix], &frame);
        [self clipToFrame:&f];
    }
    matrix[0] = m.a, matrix[1] = m.b, matrix[2] = m.c, matrix[3] = m.d;
    matrix[4] = m.tx, matrix[5] = m.ty;
    if (m.a != 1 || m.b != 0 || m.c != 0 || m.d != 1 || m.tx != 0 || m.ty != 0)
        PSconcat(matrix);
    return YES;
}

/* End the focus: send grestore. */
- unlockFocus
{
    List *stack = _NXFocusStack();
    unsigned i = [stack indexOf:self];

    if (i == NX_NOT_IN_LIST)
        return self;
    [stack removeObjectAt:i];
    if (DPSGetCurrentContext())
        PSgrestore();
    return self;
}

/* Return YES if the view has the focus. */
- (BOOL)isFocusView
{
    return [_NXFocusStack() lastObject] == self;
}

/* Clip the drawing to the frame (the default). */
- setClipping:(BOOL)flag
{
    vFlags.noClip = !flag;
    return self;
}

/* Return YES if the drawing clips to the frame. */
- (BOOL)doesClip
{
    return !vFlags.noClip;
}

/* Get the part of the bounds that the ancestors do not hide. */
- (BOOL)getVisibleRect:(NXRect *)theRect
{
    NXRect r = bounds, vb;
    id v;

    [self convertRect:&r toView:nil];
    for (v = superview; v; v = [v superview]) {
        [v getBounds:&vb];
        [v convertRect:&vb toView:nil];
        if (!NXIntersectionRect(&vb, &r)) {
            if (theRect)
                theRect->size.width = theRect->size.height = 0;
            return NO;
        }
    }
    [self convertRect:&r fromView:nil];
    if (!NXIntersectionRect(&bounds, &r)) {
        if (theRect)
            theRect->size.width = theRect->size.height = 0;
        return NO;
    }
    if (theRect)
        *theRect = r;
    return YES;
}

/* Display the views that must display. */
- displayIfNeeded
{
    unsigned i, n = [subviews count];

    if (vFlags.needsDisplay)
        return [self display];
    if (vFlags._hasDirtySubview) {
        vFlags._hasDirtySubview = 0;
        for (i = 0; i < n; i++)
            [[subviews objectAt:i] displayIfNeeded];
    }
    return self;
}

/* Display the view and its subviews in the rectangles (NULL: the
 * visible rectangle). If clipFlag is YES, clip to the rectangles. */
- display:(const NXRect *)rects :(int)rectCount :(BOOL)clipFlag
{
    NXRect vis, r;
    unsigned i, n;
    int k;

    vFlags.needsDisplay = 0;
    vFlags._hasDirtySubview = 0;
    if (![self canDraw])
        return self;
    if (!rects || rectCount <= 0) {
        if (![self getVisibleRect:&vis])
            return self;
        rects = &vis;
        rectCount = 1;
        clipFlag = NO;
    }
    [self lockFocus];
    if (clipFlag) {
        if (rectCount == 1)
            PSrectclip(rects[0].origin.x, rects[0].origin.y, rects[0].size.width,
                       rects[0].size.height);
        else
            NXRectClipList(rects, rectCount);
    }
    [self drawSelf:rects:rectCount];
    [self unlockFocus];
    n = [subviews count];
    for (i = 0; i < n; i++) {
        id sub = [subviews objectAt:i];
        NXRect sb;
        [sub getBounds:&sb];
        for (k = 0; k < rectCount; k++) {
            r = rects[k];
            [sub convertRect:&r fromView:self];
            if (NXIntersectionRect(&sb, &r)) {
                [sub display:&r:1:NO];
                break;
            }
        }
    }
    if (!superview)
        [window flushWindowIfNeeded];
    return self;
}

/* Display from the closest opaque ancestor. */
- displayFromOpaqueAncestor:(const NXRect *)rects :(int)rectCount :(BOOL)clipFlag
{
    id v = [self opaqueAncestor];
    NXRect r;

    if (v == self || !rects || rectCount <= 0)
        return [v display:rects:rectCount:clipFlag];
    r = rects[0];
    [v convertRect:&r fromView:self];
    return [v display:&r:1:clipFlag];
}

/* Display in the rectangles, with no clip. */
- display:(const NXRect *)rects :(int)rectCount
{
    return [self display:rects:rectCount:NO];
}

/* Display all the view. */
- display
{
    return [self display:NULL:0:NO];
}

/* Draw the view. Subclasses draw here. */
- drawSelf:(const NXRect *)rects :(int)rectCount
{
    (void)rects;
    (void)rectCount;
    return self;
}

/* Return YES if the view must draw in color. */
- (BOOL)shouldDrawColor
{
    return NXDrawingStatus == NX_DRAWING && [window canStoreColor];
}

/* Scroll so that aPoint is at the origin of the visible area. A view
 * that is not in a clip view cannot scroll. */
- scrollPoint:(const NXPoint *)aPoint
{
    (void)aPoint;
    return self;
}

/* Scroll so that aRect is visible: ask the superview. */
- scrollRectToVisible:(const NXRect *)aRect
{
    NXRect r;

    if (!aRect || !superview)
        return self;
    r = *aRect;
    [self convertRectToSuperview:&r];
    [superview scrollRectToVisible:&r];
    return self;
}

/* Scroll for a mouse event out of the view: ask the superview. */
- autoscroll:(NXEvent *)theEvent
{
    return superview ? [superview autoscroll:theEvent] : nil;
}

/* Change the area of a scroll. Subclasses can align it. */
- adjustScroll:(NXRect *)newVisible
{
    (void)newVisible;
    return self;
}

/* There are no update rectangles with no window server. */
- (BOOL)calcUpdateRects:(NXRect *)rects :(int *)rectCount :(NXRect *)enclRect :(NXRect *)goodRect
{
    (void)rects;
    (void)enclRect;
    (void)goodRect;
    if (rectCount)
        *rectCount = 0;
    return NO;
}

/* Note that the rectangles must display. */
- invalidate:(const NXRect *)rects :(int)rectCount
{
    (void)rects;
    (void)rectCount;
    return [self setNeedsDisplay:YES];
}

/* Move the drawing in aRect by delta: the area displays again. */
- scrollRect:(const NXRect *)aRect by:(const NXPoint *)delta
{
    (void)aRect;
    (void)delta;
    return [self setNeedsDisplay:YES];
}

/* Find the deepest view that contains aPoint (in the coordinates of the
 * superview). Return nil if the point is not in the frame. */
- hitTest:(NXPoint *)aPoint
{
    NXPoint p = *aPoint;
    unsigned i;
    id hit;

    if (superview ? ![superview mouse:aPoint inRect:&frame] : !NXPointInRect(aPoint, &frame))
        return nil;
    [self convertPointFromSuperview:&p];
    for (i = [subviews count]; i > 0; i--)
        if ((hit = [[subviews objectAt:i - 1] hitTest:&p]) != nil)
            return hit;
    return self;
}

/* Return YES if the point is in the rectangle. */
- (BOOL)mouse:(NXPoint *)aPoint inRect:(NXRect *)aRect
{
    return NXMouseInRect(aPoint, aRect, [self isFlipped]);
}

/* Ask each subview to do the key equivalent. */
- (BOOL)performKeyEquivalent:(NXEvent *)theEvent
{
    unsigned i, n = [subviews count];

    for (i = 0; i < n; i++)
        if ([[subviews objectAt:i] performKeyEquivalent:theEvent])
            return YES;
    return NO;
}

/* A view does not take the first mouse-down in an inactive window. */
- (BOOL)acceptsFirstMouse
{
    return NO;
}

/* The window can come to the front for a mouse-down. */
- (BOOL)shouldDelayWindowOrderingForEvent:(NXEvent *)theEvent
{
    (void)theEvent;
    return NO;
}

/* Add a cursor rectangle in the window. */
- addCursorRect:(const NXRect *)aRect cursor:anObj
{
    return [window addCursorRect:aRect cursor:anObj forView:self];
}

/* Remove a cursor rectangle. */
- removeCursorRect:(const NXRect *)aRect cursor:anObj
{
    return [window removeCursorRect:aRect cursor:anObj forView:self];
}

/* Remove the cursor rectangles of the view. */
- discardCursorRects
{
    return [window invalidateCursorRectsForView:self];
}

/* Add the cursor rectangles again. Subclasses add theirs here. */
- resetCursorRects
{
    return self;
}

/* Write the view: the frame, the bounds, the angles, the flags and the
 * subviews. The superview and the window are references. */
- write:(NXTypedStream *)stream
{
    unsigned flags = (vFlags.noClip ? 1 : 0) | (vFlags.needsFlipped ? 2 : 0) |
                     (vFlags.opaque ? 4 : 0) | (vFlags.disableAutodisplay ? 8 : 0) |
                     (_vFlags.autoresizeSubviews ? 16 : 0);
    unsigned autosizing = _vFlags.autosizing;

    [super write:stream];
    NXWriteRect(stream, &frame);
    NXWriteRect(stream, &bounds);
    NXWriteTypes(stream, "ffii", &_frameAngle, &_boundsAngle, &flags, &autosizing);
    NXWriteObjectReference(stream, superview);
    NXWriteObject(stream, subviews);
    return self;
}

/* Read the view. */
- read:(NXTypedStream *)stream
{
    unsigned flags, autosizing;

    [super read:stream];
    NXReadRect(stream, &frame);
    NXReadRect(stream, &bounds);
    NXReadTypes(stream, "ffii", &_frameAngle, &_boundsAngle, &flags, &autosizing);
    vFlags.noClip = (flags & 1) != 0;
    vFlags.needsFlipped = (flags & 2) != 0;
    vFlags.opaque = (flags & 4) != 0;
    vFlags.disableAutodisplay = (flags & 8) != 0;
    _vFlags.autoresizeSubviews = (flags & 16) != 0;
    _vFlags.autosizing = autosizing;
    superview = NXReadObject(stream);
    subviews = NXReadObject(stream);
    return self;
}

@end
