/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Window: a window with no window server. The window keeps its frame,
 * its order and its state in memory. The content view draws to the
 * current Display PostScript context, in the base coordinates of the
 * window (the content rectangle). The window gives events to its views.
 */
#import "appkitpriv.h"
#import <appkit/Application.h>
#import <appkit/View.h>
#import <appkit/Window.h>
#import <dpsclient/dpsNeXT.h>
#import <dpsclient/psops.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* The width of the border and the height of the title bar and of the
 * resize bar. */
#define BORDER 1.0f
#define TITLEBAR 23.0f
#define RESIZEBAR 9.0f

/* A tracking rectangle. */
typedef struct {
    NXRect rect;
    int tag;
    id owner;
    BOOL inside, left, right;
} tracking;

/* A cursor rectangle. */
typedef struct {
    NXRect rect;
    id cursor;
    id view;
} cursorRect;

/* The private data of a window. */
typedef struct {
    char *title;
    char *miniTitle;
    char *miniIcon;
    char *autosaveName;
    id miniImage;
    NXSize minSize, maxSize;
    NXWindowDepth depthLimit;
    tracking *tracks;
    int nTracks;
    cursorRect *cursors;
    int nCursors;
    NXPoint mouse;
    NXColor background;
} winPrivate;

#define PRIV ((winPrivate *)_private)

/* The saved frames: name and string. */
typedef struct savedFrame {
    struct savedFrame *next;
    char *name;
    char frame[NX_MAXFRAMESTRINGLENGTH];
} savedFrame;

static savedFrame *savedFrames;
static int nextWindowNum = 1;

/* The list of all the windows, front to back. */
List *
_NXWindowList(void)
{
    static List *list;

    if (!list)
        list = [[List alloc] init];
    return list;
}

/* The screen of the program. */
const NXScreen *
_NXMainScreen(void)
{
    static NXScreen screen = {0, {{0, 0}, {1120, 832}}, {0}, NX_TwoBitGrayDepth, {0}};

    return &screen;
}

/* Get the border sizes of a style: left, bottom, right and top. */
static void
borders(int style, float *l, float *b, float *r, float *t)
{
    *l = *b = *r = *t = 0;
    switch (style) {
    case NX_TITLEDSTYLE:
    case NX_MENUSTYLE:
        *l = *b = *r = BORDER;
        *t = TITLEBAR;
        break;
    case NX_RESIZEBARSTYLE:
        *l = *r = BORDER;
        *b = RESIZEBAR + BORDER;
        *t = TITLEBAR;
        break;
    default:
        break;
    }
}

/* Copy a string into new memory, or return NULL. */
static char *
copy(const char *s)
{
    return s ? strdup(s) : NULL;
}

@implementation Window

/* Get the frame rectangle for a content rectangle. */
+ getFrameRect:(NXRect *)fRect forContentRect:(const NXRect *)cRect style:(int)aStyle
{
    float l, b, r, t;

    borders(aStyle, &l, &b, &r, &t);
    fRect->origin.x = cRect->origin.x - l;
    fRect->origin.y = cRect->origin.y - b;
    fRect->size.width = cRect->size.width + l + r;
    fRect->size.height = cRect->size.height + b + t;
    return self;
}

/* Get the content rectangle for a frame rectangle. */
+ getContentRect:(NXRect *)cRect forFrameRect:(const NXRect *)fRect style:(int)aStyle
{
    float l, b, r, t;

    borders(aStyle, &l, &b, &r, &t);
    cRect->origin.x = fRect->origin.x + l;
    cRect->origin.y = fRect->origin.y + b;
    cRect->size.width = fRect->size.width - l - r;
    cRect->size.height = fRect->size.height - b - t;
    return self;
}

/* The smallest frame width for a title: 7 points for each character,
 * and the buttons. */
+ (NXCoord)minFrameWidth:(const char *)aTitle forStyle:(int)aStyle buttonMask:(int)aMask
{
    float w = aTitle ? 7.0f * strlen(aTitle) : 0;

    if (aStyle != NX_TITLEDSTYLE && aStyle != NX_RESIZEBARSTYLE && aStyle != NX_MENUSTYLE)
        return 0;
    if (aMask & NX_CLOSEBUTTONMASK)
        w += TITLEBAR;
    if (aMask & NX_MINIATURIZEBUTTONMASK)
        w += TITLEBAR;
    return w + 2 * BORDER;
}

/* The depth limit of new windows. */
+ (NXWindowDepth)defaultDepthLimit
{
    return _NXMainScreen()->depth;
}

/* Remove a saved frame. */
+ (void)removeFrameUsingName:(const char *)name
{
    savedFrame **p;

    for (p = &savedFrames; *p; p = &(*p)->next)
        if (strcmp((*p)->name, name) == 0) {
            savedFrame *f = *p;
            *p = f->next;
            free(f->name);
            free(f);
            return;
        }
}

/* Make a window. */
+ newContent:(const NXRect *)contentRect
         style:(int)aStyle
       backing:(int)bufferingType
    buttonMask:(int)mask
         defer:(BOOL)flag
{
    return [[self alloc] initContent:contentRect
                               style:aStyle
                             backing:bufferingType
                          buttonMask:mask
                               defer:flag];
}

/* Make a window on a screen. */
+ newContent:(const NXRect *)contentRect
         style:(int)aStyle
       backing:(int)bufferingType
    buttonMask:(int)mask
         defer:(BOOL)flag
        screen:(const NXScreen *)screen
{
    return [[self alloc] initContent:contentRect
                               style:aStyle
                             backing:bufferingType
                          buttonMask:mask
                               defer:flag
                              screen:screen];
}

/* Make a window with the default values. */
+ new { return [[self alloc] init]; }

/* Initialize a titled, buffered window of 300 by 200 points. */
- init
{
    NXRect r = {{100, 100}, {300, 200}};

    return [self initContent:&r
                       style:NX_TITLEDSTYLE
                     backing:NX_BUFFERED
                  buttonMask:NX_CLOSEBUTTONMASK | NX_MINIATURIZEBUTTONMASK
                       defer:NO];
}

/* Initialize a window. */
- initContent:(const NXRect *)contentRect
         style:(int)aStyle
       backing:(int)bufferingType
    buttonMask:(int)mask
         defer:(BOOL)flag
{
    return [self initContent:contentRect
                       style:aStyle
                     backing:bufferingType
                  buttonMask:mask
                       defer:flag
                      screen:NULL];
}

/* Initialize a window on a screen. The window has a content view of the
 * size of the content rectangle. */
- initContent:(const NXRect *)contentRect
         style:(int)aStyle
       backing:(int)bufferingType
    buttonMask:(int)mask
         defer:(BOOL)flag
        screen:(const NXScreen *)screen
{
    NXRect c = {{0, 0}, {0, 0}};
    View *v;

    (void)screen;
    [super init];
    _private = calloc(1, sizeof(winPrivate));
    if (contentRect)
        c = *contentRect;
    wFlags.style = aStyle;
    wFlags.backing = bufferingType;
    wFlags.dontFreeWhenClosed = YES;
    wFlags.buttonMask = mask;
    wFlags2.deferred = flag;
    wFlags2.dynamicDepthLimit = 1;
    [Window getFrameRect:&frame forContentRect:&c style:aStyle];
    windowNum = nextWindowNum++;
    backgroundGray = NX_LTGRAY;
    PRIV->background = NXConvertGrayAlphaToColor(NX_LTGRAY, NX_NOALPHA);
    PRIV->maxSize.width = PRIV->maxSize.height = 10000;
    PRIV->depthLimit = [Window defaultDepthLimit];
    winEventMask = NX_LMOUSEDOWNMASK | NX_LMOUSEUPMASK | NX_RMOUSEDOWNMASK | NX_RMOUSEUPMASK |
                   NX_KEYDOWNMASK | NX_KEYUPMASK | NX_FLAGSCHANGEDMASK | NX_MOUSEENTEREDMASK |
                   NX_MOUSEEXITEDMASK | NX_KITDEFINEDMASK | NX_SYSDEFINEDMASK | NX_APPDEFINEDMASK;
    firstResponder = self;
    c.origin.x = c.origin.y = 0;
    v = [[View alloc] initFrame:&c];
    [self setContentView:v];
    [_NXWindowList() addObject:self];
    return self;
}

/* Free the window and its views. */
- free
{
    [self orderOut:self];
    [_NXWindowList() removeObject:self];
    if (NXApp && [NXApp keyWindow] == self)
        [NXApp _setKeyWindow:nil];
    if (NXApp && [NXApp mainWindow] == self)
        [NXApp _setMainWindow:nil];
    [contentView free];
    if (PRIV) {
        free(PRIV->title);
        free(PRIV->miniTitle);
        free(PRIV->miniIcon);
        free(PRIV->autosaveName);
        free(PRIV->tracks);
        free(PRIV->cursors);
        free(PRIV);
    }
    return [super free];
}

/* Finish reading. */
- awake
{
    [super awake];
    if (!_private)
        _private = calloc(1, sizeof(winPrivate));
    windowNum = nextWindowNum++;
    [_NXWindowList() addObject:self];
    return self;
}

/* Set the title. */
- setTitle:(const char *)aString
{
    free(PRIV->title);
    PRIV->title = copy(aString);
    return self;
}

/* Set the title from a file name: "name  —  directory". */
- setTitleAsFilename:(const char *)aString
{
    const char *slash;
    char *t;
    size_t n;

    if (!aString)
        return [self setTitle:NULL];
    slash = strrchr(aString, '/');
    if (!slash)
        return [self setTitle:aString];
    n = strlen(aString) + 8;
    t = malloc(n);
    if (!t)
        return self;
    snprintf(t, n, "%s   %.*s", slash + 1, slash > aString ? (int)(slash - aString) : 1, aString);
    [self setTitle:t];
    free(t);
    return self;
}

/* Return the title. */
- (const char *)title
{
    return PRIV->title ? PRIV->title : "";
}

/* Keep the window out of the Windows menu. */
- setExcludedFromWindowsMenu:(BOOL)flag
{
    wFlags2.excludedFromWindowsMenu = flag;
    return self;
}

/* Return YES if the window is not in the Windows menu. */
- (BOOL)isExcludedFromWindowsMenu
{
    return wFlags2.excludedFromWindowsMenu;
}

/* Set the content view. Return the old one. */
- setContentView:aView
{
    id old = contentView;
    NXRect c, f;

    if (old) {
        [old windowChanged:nil];
        [old setNextResponder:nil];
    }
    contentView = aView;
    if (aView) {
        [Window getContentRect:&c forFrameRect:&frame style:wFlags.style];
        if ([aView superview])
            [aView removeFromSuperview];
        f.origin.x = f.origin.y = 0;
        f.size = c.size;
        [aView setFrame:&f];
        [aView windowChanged:self];
        [aView setNextResponder:self];
    }
    if (firstResponder == old)
        firstResponder = self;
    return old;
}

/* Return the content view. */
- contentView
{
    return contentView;
}

/* Set the delegate. */
- setDelegate:anObject
{
    delegate = anObject;
    return self;
}

/* Return the delegate. */
- delegate
{
    return delegate;
}

/* Return the title bar buttons. */
- (int)buttonMask
{
    return wFlags.buttonMask;
}

/* Return the window number. */
- (int)windowNum
{
    return windowNum;
}

/* Return the style. */
- (int)style
{
    return wFlags.style;
}

/* Get the field editor. The delegate can give one. The Text class is not
 * in this release, so the window has no field editor of its own. */
- getFieldEditor:(BOOL)createFlag for:anObject
{
    id e;

    (void)createFlag;
    if (delegate && [delegate respondsTo:@selector(windowWillReturnFieldEditor:toObject:)] &&
        (e = [delegate windowWillReturnFieldEditor:self toObject:anObject]) != nil)
        return e;
    return fieldEditor;
}

/* Stop the editing of the field editor. */
- endEditingFor:anObject
{
    (void)anObject;
    if (fieldEditor && firstResponder == fieldEditor)
        [self makeFirstResponder:self];
    return self;
}

/* Send a message to the delegate if it responds. */
- _tellDelegate:(SEL)sel
{
    if (delegate && [delegate respondsTo:sel])
        [delegate perform:sel with:self];
    return self;
}

/* Set the frame and display. */
- placeWindowAndDisplay:(const NXRect *)frameRect
{
    [self placeWindow:frameRect];
    return [self display];
}

/* Set the frame: move and resize. */
- placeWindow:(const NXRect *)frameRect
{
    NXRect c;

    if (!frameRect)
        return self;
    [Window getContentRect:&c forFrameRect:frameRect style:wFlags.style];
    [self moveTo:frameRect->origin.x:frameRect->origin.y];
    return [self sizeWindow:c.size.width:c.size.height];
}

/* Set the frame on a screen. */
- placeWindow:(const NXRect *)frameRect screen:(const NXScreen *)screen
{
    (void)screen;
    return [self placeWindow:frameRect];
}

/* Move a frame down so that its top is on the screen. Return YES if it
 * changes. */
- (BOOL)constrainFrameRect:(NXRect *)frameRect toScreen:(const NXScreen *)screen
{
    const NXRect *s = &(screen ? screen : _NXMainScreen())->screenBounds;
    float top = s->origin.y + s->size.height;

    if (frameRect->origin.y + frameRect->size.height > top) {
        frameRect->origin.y = top - frameRect->size.height;
        return YES;
    }
    return NO;
}

/* Change the size of the content. */
- sizeWindow:(NXCoord)width :(NXCoord)height
{
    NXRect c, f;
    NXSize want;

    [Window getContentRect:&c forFrameRect:&frame style:wFlags.style];
    if (width < PRIV->minSize.width)
        width = PRIV->minSize.width;
    if (height < PRIV->minSize.height)
        height = PRIV->minSize.height;
    if (width > PRIV->maxSize.width)
        width = PRIV->maxSize.width;
    if (height > PRIV->maxSize.height)
        height = PRIV->maxSize.height;
    c.size.width = width;
    c.size.height = height;
    [Window getFrameRect:&f forContentRect:&c style:wFlags.style];
    want = f.size;
    if (delegate && [delegate respondsTo:@selector(windowWillResize:toSize:)])
        [delegate windowWillResize:self toSize:&want];
    f.size = want;
    frame.size = f.size;
    [Window getContentRect:&c forFrameRect:&frame style:wFlags.style];
    [contentView sizeTo:c.size.width:c.size.height];
    [self _tellDelegate:@selector(windowDidResize:)];
    if ([self isVisible])
        [self display];
    return self;
}

/* Move the frame origin. */
- moveTo:(NXCoord)x :(NXCoord)y
{
    if (frame.origin.x == x && frame.origin.y == y)
        return self;
    [self _tellDelegate:@selector(windowWillMove:)];
    frame.origin.x = x;
    frame.origin.y = y;
    return [self _tellDelegate:@selector(windowDidMove:)];
}

/* Move the upper left corner of the frame. */
- moveTopLeftTo:(NXCoord)x :(NXCoord)y
{
    return [self moveTo:x:y - frame.size.height];
}

/* Move the frame origin on a screen. */
- moveTo:(NXCoord)x :(NXCoord)y screen:(const NXScreen *)screen
{
    (void)screen;
    return [self moveTo:x:y];
}

/* Move the upper left corner on a screen. */
- moveTopLeftTo:(NXCoord)x :(NXCoord)y screen:(const NXScreen *)screen
{
    (void)screen;
    return [self moveTopLeftTo:x:y];
}

/* Get the frame. */
- getFrame:(NXRect *)theRect
{
    if (theRect)
        *theRect = frame;
    return self;
}

/* Get the frame and the screen. */
- getFrame:(NXRect *)rect andScreen:(const NXScreen **)screen
{
    if (screen)
        *screen = _NXMainScreen();
    return [self getFrame:rect];
}

/* Get the place of the mouse in base coordinates: the place of the last
 * mouse event of the window. */
- getMouseLocation:(NXPoint *)thePoint
{
    if (thePoint)
        *thePoint = PRIV->mouse;
    return self;
}

/* Put the window in the center of the screen. */
- center
{
    const NXRect *s = &_NXMainScreen()->screenBounds;

    return [self moveTo:s->origin.x + (s->size.width - frame.size.width) /
                      2:s->origin.y + (s->size.height - frame.size.height) / 2];
}

/* Get the smallest content size. */
- getMinSize:(NXSize *)size
{
    if (size)
        *size = PRIV->minSize;
    return self;
}

/* Get the largest content size. */
- getMaxSize:(NXSize *)size
{
    if (size)
        *size = PRIV->maxSize;
    return self;
}

/* Set the smallest content size. */
- setMinSize:(const NXSize *)size
{
    if (size)
        PRIV->minSize = *size;
    return self;
}

/* Set the largest content size. */
- setMaxSize:(const NXSize *)size
{
    if (size)
        PRIV->maxSize = *size;
    return self;
}

/* The modifier flags of the last resize: there is no window server. */
- (int)resizeFlags
{
    return 0;
}

/* Change a point from base to screen coordinates. */
- convertBaseToScreen:(NXPoint *)aPoint
{
    NXRect c;

    [Window getContentRect:&c forFrameRect:&frame style:wFlags.style];
    aPoint->x += c.origin.x;
    aPoint->y += c.origin.y;
    return self;
}

/* Change a point from screen to base coordinates. */
- convertScreenToBase:(NXPoint *)aPoint
{
    NXRect c;

    [Window getContentRect:&c forFrameRect:&frame style:wFlags.style];
    aPoint->x -= c.origin.x;
    aPoint->y -= c.origin.y;
    return self;
}

/* Return the screen of the window. */
- (const NXScreen *)screen
{
    return _NXMainScreen();
}

/* Return the best screen for the window. */
- (const NXScreen *)bestScreen
{
    return _NXMainScreen();
}

/* There is only one way to draw. */
- useOptimizedDrawing:(BOOL)flag
{
    (void)flag;
    return self;
}

/* Stop the flushes. The calls nest. */
- disableFlushWindow
{
    _flushDisabled++;
    return self;
}

/* Start the flushes again. */
- reenableFlushWindow
{
    if (_flushDisabled > 0)
        _flushDisabled--;
    return self;
}

/* Return YES if the flushes are stopped. */
- (BOOL)isFlushWindowDisabled
{
    return _flushDisabled > 0;
}

/* Send the drawing to the screen: flush the context. */
- flushWindow
{
    if (_flushDisabled == 0 && DPSGetCurrentContext())
        DPSFlushContext(DPSGetCurrentContext());
    return self;
}

/* Flush if the window is buffered. */
- flushWindowIfNeeded
{
    return [self flushWindow];
}

/* Stop the display. The calls nest. */
- disableDisplay
{
    _displayDisabled++;
    return self;
}

/* Start the display again. */
- reenableDisplay
{
    if (_displayDisabled > 0)
        _displayDisabled--;
    return self;
}

/* Return YES if the views can display. */
- (BOOL)isDisplayEnabled
{
    return _displayDisabled == 0;
}

/* Display the views that must display. */
- displayIfNeeded
{
    if (_displayDisabled)
        return self;
    [contentView displayIfNeeded];
    return self;
}

/* Fill the background, then display all the views. */
- display
{
    NXRect c;

    if (_displayDisabled || !DPSGetCurrentContext())
        return self;
    [self displayBorder];
    [Window getContentRect:&c forFrameRect:&frame style:wFlags.style];
    PSgsave();
    NXSetColor(PRIV->background);
    PSrectfill(0, 0, c.size.width, c.size.height);
    PSgrestore();
    [contentView display];
    return [self flushWindow];
}

/* The window server draws the border. */
- displayBorder
{
    return self;
}

/* Tell the delegate that the window updates. */
- update
{
    return [self _tellDelegate:@selector(windowDidUpdate:)];
}

/* Set the background gray. */
- setBackgroundGray:(float)value
{
    backgroundGray = value;
    PRIV->background = NXConvertGrayAlphaToColor(value, NX_NOALPHA);
    return self;
}

/* Return the background gray. */
- (float)backgroundGray
{
    return backgroundGray;
}

/* Set the background color. */
- setBackgroundColor:(NXColor)color
{
    PRIV->background = color;
    backgroundGray = NXGrayComponent(color);
    return self;
}

/* Return the background color. */
- (NXColor)backgroundColor
{
    return PRIV->background;
}

/* There are no graphics states with no window server. */
- (int)gState
{
    return 0;
}

/* Set the backing type. */
- setBackingType:(int)bufferingType
{
    wFlags.backing = bufferingType;
    return self;
}

/* Return the backing type. */
- (int)backingType
{
    return wFlags.backing;
}

/* Keep no backing store when the window is not visible. */
- setOneShot:(BOOL)flag
{
    wFlags.oneShot = flag;
    return self;
}

/* Return YES for a one-shot window. */
- (BOOL)isOneShot
{
    return wFlags.oneShot;
}

/* Set the depth limit. */
- setDepthLimit:(NXWindowDepth)limit
{
    PRIV->depthLimit = limit;
    return self;
}

/* Return the depth limit. */
- (NXWindowDepth)depthLimit
{
    return PRIV->depthLimit;
}

/* Let the depth follow the screen. */
- setDynamicDepthLimit:(BOOL)flag
{
    wFlags2.dynamicDepthLimit = flag;
    return self;
}

/* Return YES if the depth follows the screen. */
- (BOOL)hasDynamicDepthLimit
{
    return wFlags2.dynamicDepthLimit;
}

/* Return YES if the window can keep color. */
- (BOOL)canStoreColor
{
    return NXNumberOfColorComponents(NXColorSpaceFromDepth(PRIV->depthLimit)) > 1;
}

/* Set the event mask. Return the old mask. */
- (int)setEventMask:(int)newMask
{
    int old = winEventMask;

    winEventMask = newMask;
    return old;
}

/* Add events to the mask. Return the old mask. */
- (int)addToEventMask:(int)newEvents
{
    return [self setEventMask:winEventMask | newEvents];
}

/* Remove events from the mask. Return the old mask. */
- (int)removeFromEventMask:(int)oldEvents
{
    return [self setEventMask:winEventMask & ~oldEvents];
}

/* Return the event mask. */
- (int)eventMask
{
    return winEventMask;
}

/* Add a tracking rectangle (base coordinates). The owner gets
 * mouseEntered: and mouseExited:. */
- setTrackingRect:(const NXRect *)aRect
           inside:(BOOL)insideFlag
            owner:anObject
              tag:(int)trackNum
             left:(BOOL)leftDown
            right:(BOOL)rightDown
{
    tracking *t;

    [self discardTrackingRect:trackNum];
    t = realloc(PRIV->tracks, (PRIV->nTracks + 1) * sizeof(*t));
    if (!t)
        return nil;
    PRIV->tracks = t;
    t += PRIV->nTracks++;
    t->rect = *aRect;
    t->tag = trackNum;
    t->owner = anObject;
    t->inside = insideFlag;
    t->left = leftDown;
    t->right = rightDown;
    return self;
}

/* Remove a tracking rectangle. */
- discardTrackingRect:(int)trackNum
{
    int i;

    for (i = 0; i < PRIV->nTracks; i++)
        if (PRIV->tracks[i].tag == trackNum) {
            PRIV->tracks[i] = PRIV->tracks[--PRIV->nTracks];
            break;
        }
    return self;
}

/* Make aResponder the first responder. The old one must resign and the
 * new one must accept. Return nil if they do not. */
- makeFirstResponder:aResponder
{
    if (aResponder == firstResponder)
        return self;
    if (firstResponder && firstResponder != self && ![firstResponder resignFirstResponder])
        return nil;
    firstResponder = self;
    if (!aResponder || aResponder == self)
        return self;
    if (![aResponder acceptsFirstResponder] || ![aResponder becomeFirstResponder])
        return nil;
    firstResponder = aResponder;
    return self;
}

/* Return the first responder. */
- firstResponder
{
    return firstResponder;
}

/* Give mouse-entered and mouse-exited events for the tracking
 * rectangles when the mouse moves to p. */
- _trackMouse:(NXPoint)p event:(NXEvent *)ev
{
    int i;

    for (i = 0; i < PRIV->nTracks; i++) {
        tracking *t = &PRIV->tracks[i];
        BOOL in = NXPointInRect(&p, &t->rect);
        NXEvent e = *ev;
        if (in == t->inside)
            continue;
        t->inside = in;
        e.type = in ? NX_MOUSEENTERED : NX_MOUSEEXITED;
        e.data.tracking.trackingNum = t->tag;
        if (in)
            [t->owner mouseEntered:&e];
        else
            [t->owner mouseExited:&e];
    }
    return self;
}

/* Give an event to the views. */
- sendEvent:(NXEvent *)theEvent
{
    id v;
    NXPoint p = theEvent->location;

    switch (theEvent->type) {
    case NX_LMOUSEDOWN:
    case NX_RMOUSEDOWN:
        PRIV->mouse = p;
        if (theEvent->type == NX_LMOUSEDOWN && ![self isKeyWindow] && [self canBecomeKeyWindow])
            [self makeKeyWindow];
        v = [contentView hitTest:&p];
        if (!v)
            v = contentView;
        if (theEvent->type == NX_LMOUSEDOWN) {
            if (v != firstResponder && [v acceptsFirstResponder])
                [self makeFirstResponder:v];
            lastLeftHit = v;
            [v mouseDown:theEvent];
        } else {
            lastRightHit = v;
            [v rightMouseDown:theEvent];
        }
        break;
    case NX_LMOUSEUP:
        PRIV->mouse = p;
        [lastLeftHit ? lastLeftHit : contentView mouseUp:theEvent];
        break;
    case NX_RMOUSEUP:
        PRIV->mouse = p;
        [lastRightHit ? lastRightHit : contentView rightMouseUp:theEvent];
        break;
    case NX_LMOUSEDRAGGED:
        PRIV->mouse = p;
        [self _trackMouse:p event:theEvent];
        [lastLeftHit ? lastLeftHit : contentView mouseDragged:theEvent];
        break;
    case NX_RMOUSEDRAGGED:
        PRIV->mouse = p;
        [self _trackMouse:p event:theEvent];
        [lastRightHit ? lastRightHit : contentView rightMouseDragged:theEvent];
        break;
    case NX_MOUSEMOVED:
        PRIV->mouse = p;
        [self _trackMouse:p event:theEvent];
        [firstResponder mouseMoved:theEvent];
        break;
    case NX_MOUSEENTERED:
    case NX_MOUSEEXITED: {
        int i;
        for (i = 0; i < PRIV->nTracks; i++)
            if (PRIV->tracks[i].tag == theEvent->data.tracking.trackingNum) {
                PRIV->tracks[i].inside = theEvent->type == NX_MOUSEENTERED;
                if (theEvent->type == NX_MOUSEENTERED)
                    [PRIV->tracks[i].owner mouseEntered:theEvent];
                else
                    [PRIV->tracks[i].owner mouseExited:theEvent];
                break;
            }
        break;
    }
    case NX_KEYDOWN:
        if ((theEvent->flags & NX_COMMANDMASK) && [self commandKey:theEvent])
            break;
        [firstResponder keyDown:theEvent];
        break;
    case NX_KEYUP:
        [firstResponder keyUp:theEvent];
        break;
    case NX_FLAGSCHANGED:
        [firstResponder flagsChanged:theEvent];
        break;
    case NX_KITDEFINED:
        if (theEvent->data.compound.subtype == NX_WINEXPOSED)
            [self windowExposed:theEvent];
        else if (theEvent->data.compound.subtype == NX_WINMOVED)
            [self windowMoved:theEvent];
        else if (theEvent->data.compound.subtype == NX_SCREENCHANGED)
            [self screenChanged:theEvent];
        break;
    default:
        break;
    }
    return self;
}

/* Part of the window shows: display it. */
- windowExposed:(NXEvent *)theEvent
{
    (void)theEvent;
    [self display];
    return [self _tellDelegate:@selector(windowDidExpose:)];
}

/* The window server moved the window: the event has the new origin. */
- windowMoved:(NXEvent *)theEvent
{
    return [self moveTo:theEvent->location.x:theEvent->location.y];
}

/* The window moved to another screen. */
- screenChanged:(NXEvent *)theEvent
{
    (void)theEvent;
    return [self _tellDelegate:@selector(windowDidChangeScreen:)];
}

/* A right mouse-down that no view took goes to the application (for
 * the main menu). */
- rightMouseDown:(NXEvent *)theEvent
{
    return NXApp ? [NXApp rightMouseDown:theEvent] : self;
}

/* Do a Command-key equivalent: ask the views. */
- (BOOL)commandKey:(NXEvent *)theEvent
{
    return [contentView performKeyEquivalent:theEvent];
}

/* Try the responder chain, then the delegate. */
- (BOOL)tryToPerform:(SEL)anAction with:anObject
{
    if ([super tryToPerform:anAction with:anObject])
        return YES;
    if (delegate && [delegate respondsTo:anAction]) {
        [delegate perform:anAction with:anObject];
        return YES;
    }
    return NO;
}

/* Find a services requestor: the delegate, then the application. */
- validRequestorForSendType:(NXAtom)sendType andReturnType:(NXAtom)returnType
{
    if (delegate && [delegate respondsTo:@selector(validRequestorForSendType:andReturnType:)]) {
        id r = [delegate validRequestorForSendType:sendType andReturnType:returnType];
        if (r)
            return r;
    }
    return NXApp ? [NXApp validRequestorForSendType:sendType andReturnType:returnType] : nil;
}

/* Make the window the key window. */
- makeKeyWindow
{
    id old = NXApp ? [NXApp keyWindow] : nil;

    if (old == self || ![self canBecomeKeyWindow])
        return self;
    [old resignKeyWindow];
    [NXApp _setKeyWindow:self];
    return [self becomeKeyWindow];
}

/* The window is now the key window. */
- becomeKeyWindow
{
    wFlags.isKeyWindow = 1;
    if (firstResponder != self && [firstResponder respondsTo:@selector(becomeKeyWindow)])
        [firstResponder becomeKeyWindow];
    return [self _tellDelegate:@selector(windowDidBecomeKey:)];
}

/* The window is no longer the key window. */
- resignKeyWindow
{
    wFlags.isKeyWindow = 0;
    if (NXApp && [NXApp keyWindow] == self)
        [NXApp _setKeyWindow:nil];
    if (firstResponder != self && [firstResponder respondsTo:@selector(resignKeyWindow)])
        [firstResponder resignKeyWindow];
    return [self _tellDelegate:@selector(windowDidResignKey:)];
}

/* The window is now the main window. */
- becomeMainWindow
{
    id old = NXApp ? [NXApp mainWindow] : nil;

    if (old != self) {
        [old resignMainWindow];
        [NXApp _setMainWindow:self];
    }
    wFlags.isMainWindow = 1;
    return [self _tellDelegate:@selector(windowDidBecomeMain:)];
}

/* The window is no longer the main window. */
- resignMainWindow
{
    wFlags.isMainWindow = 0;
    if (NXApp && [NXApp mainWindow] == self)
        [NXApp _setMainWindow:nil];
    return [self _tellDelegate:@selector(windowDidResignMain:)];
}

/* Return YES for the key window. */
- (BOOL)isKeyWindow
{
    return wFlags.isKeyWindow;
}

/* Return YES for the main window. */
- (BOOL)isMainWindow
{
    return wFlags.isMainWindow;
}

/* A titled window can become the key window. */
- (BOOL)canBecomeKeyWindow
{
    return wFlags.style == NX_TITLEDSTYLE || wFlags.style == NX_RESIZEBARSTYLE;
}

/* A visible titled window can become the main window. */
- (BOOL)canBecomeMainWindow
{
    return [self canBecomeKeyWindow] && wFlags.visible;
}

/* A window does not get events in a modal loop for another window. */
- (BOOL)worksWhenModal
{
    return NO;
}

/* Bring the window to the front and make it the key window. */
- makeKeyAndOrderFront:sender
{
    [self orderFront:sender];
    [self makeKeyWindow];
    if ([self canBecomeMainWindow])
        [self becomeMainWindow];
    return self;
}

/* Put the window in front of the others. */
- orderFront:sender
{
    return [self orderWindow:NX_ABOVE relativeTo:0];
}

/* Put the window behind the others. */
- orderBack:sender
{
    return [self orderWindow:NX_BELOW relativeTo:0];
}

/* Take the window off the screen. */
- orderOut:sender
{
    return [self orderWindow:NX_OUT relativeTo:0];
}

/* Put the window above or below the window otherWin (0: all the
 * windows), or off the screen. A window that comes on the screen
 * displays. */
- orderWindow:(int)place relativeTo:(int)otherWin
{
    List *list = _NXWindowList();
    BOOL was = wFlags.visible;
    unsigned i = NX_NOT_IN_LIST, n;

    if (place == NX_OUT) {
        wFlags.visible = 0;
        if (wFlags.isKeyWindow)
            [self resignKeyWindow];
        if (wFlags.isMainWindow)
            [self resignMainWindow];
        return self;
    }
    [list removeObject:self];
    if (otherWin)
        for (i = 0, n = [list count]; i < n; i++)
            if ([[list objectAt:i] windowNum] == otherWin)
                break;
    if (i == NX_NOT_IN_LIST || i >= [list count])
        i = place == NX_ABOVE ? 0 : [list count];
    else if (place == NX_BELOW)
        i++;
    [list insertObject:self at:i];
    wFlags.visible = 1;
    if (!was)
        [self display];
    return self;
}

/* Bring the window to the front even if the program is not active. */
- orderFrontRegardless
{
    return [self orderFront:self];
}

/* Return YES if the window is on the screen. */
- (BOOL)isVisible
{
    return wFlags.visible;
}

/* Close the window: take it off the screen, and free it if it must. */
- close
{
    [self _tellDelegate:@selector(windowWillClose:)];
    [self orderOut:self];
    if (!wFlags.dontFreeWhenClosed && NXApp)
        [NXApp delayedFree:self];
    return self;
}

/* Close the window as if the user clicked the close button. The
 * delegate can stop it: windowWillClose: returns nil. */
- performClose:sender
{
    if (delegate && [delegate respondsTo:@selector(windowWillClose:)] &&
        ![delegate windowWillClose:self])
        return self;
    [self orderOut:self];
    if (!wFlags.dontFreeWhenClosed && NXApp)
        [NXApp delayedFree:self];
    return self;
}

/* Free the window when it closes. */
- setFreeWhenClosed:(BOOL)flag
{
    wFlags.dontFreeWhenClosed = !flag;
    return self;
}

/* Make the window a miniwindow: it goes off the screen. */
- miniaturize:sender
{
    if (delegate && [delegate respondsTo:@selector(windowWillMiniaturize:toMiniwindow:)])
        [delegate windowWillMiniaturize:self toMiniwindow:nil];
    [self orderOut:sender];
    return [self _tellDelegate:@selector(windowDidMiniaturize:)];
}

/* Bring the window back from its miniwindow. */
- deminiaturize:sender
{
    [self orderFront:sender];
    return [self _tellDelegate:@selector(windowDidDeminiaturize:)];
}

/* Miniaturize as if the user clicked the button. */
- performMiniaturize:sender
{
    return [self miniaturize:sender];
}

/* Hide the window when the program is not active. */
- setHideOnDeactivate:(BOOL)flag
{
    wFlags.hideOnDeactivate = flag;
    return self;
}

/* Return YES if the window hides when the program is not active. */
- (BOOL)doesHideOnDeactivate
{
    return wFlags.hideOnDeactivate;
}

/* Do not activate the program for a click in the window. */
- setAvoidsActivation:(BOOL)flag
{
    wFlags2.avoidsActivation = flag;
    return self;
}

/* Return YES if a click does not activate the program. */
- (BOOL)avoidsActivation
{
    return wFlags2.avoidsActivation;
}

/* Note that the document of the window changed. */
- setDocEdited:(BOOL)flag
{
    wFlags2.docEdited = flag;
    return self;
}

/* Return YES if the document changed. */
- (BOOL)isDocEdited
{
    return wFlags2.docEdited;
}

/* Drag the window with the mouse: there is no window server. */
- dragFrom:(float)x :(float)y eventNum:(int)num
{
    (void)x;
    (void)y;
    (void)num;
    return self;
}

/* Return the window that represents this one (the miniwindow). */
- counterpart
{
    return counterpart;
}

/* Set the icon of the miniwindow. */
- setMiniwindowIcon:(const char *)anIcon
{
    free(PRIV->miniIcon);
    PRIV->miniIcon = copy(anIcon);
    return self;
}

/* Set the image of the miniwindow. */
- setMiniwindowImage:image
{
    PRIV->miniImage = image;
    return self;
}

/* Set the title of the miniwindow. */
- setMiniwindowTitle:(const char *)title
{
    free(PRIV->miniTitle);
    PRIV->miniTitle = copy(title);
    return self;
}

/* Return the icon of the miniwindow. */
- (const char *)miniwindowIcon
{
    return PRIV->miniIcon;
}

/* Return the image of the miniwindow. */
- miniwindowImage
{
    return PRIV->miniImage;
}

/* Return the title of the miniwindow (the title if not set). */
- (const char *)miniwindowTitle
{
    return PRIV->miniTitle ? PRIV->miniTitle : [self title];
}

/* Add a cursor rectangle of a view. */
- addCursorRect:(const NXRect *)aRect cursor:anObj forView:aView
{
    cursorRect *c;

    if (!aRect)
        return nil;
    c = realloc(PRIV->cursors, (PRIV->nCursors + 1) * sizeof(*c));
    if (!c)
        return nil;
    PRIV->cursors = c;
    c += PRIV->nCursors++;
    c->rect = *aRect;
    c->cursor = anObj;
    c->view = aView;
    return self;
}

/* Remove a cursor rectangle of a view. */
- removeCursorRect:(const NXRect *)aRect cursor:anObj forView:aView
{
    int i;

    for (i = 0; i < PRIV->nCursors; i++) {
        cursorRect *c = &PRIV->cursors[i];
        if (c->view == aView && c->cursor == anObj && aRect && NXEqualRect(&c->rect, aRect)) {
            *c = PRIV->cursors[--PRIV->nCursors];
            break;
        }
    }
    return self;
}

/* Stop the cursor rectangles. */
- disableCursorRects
{
    wFlags2.cursorRectsDisabled = 1;
    return self;
}

/* Start the cursor rectangles. */
- enableCursorRects
{
    wFlags2.cursorRectsDisabled = 0;
    return self;
}

/* Remove all the cursor rectangles. */
- discardCursorRects
{
    PRIV->nCursors = 0;
    return self;
}

/* Remove the cursor rectangles of a view. */
- invalidateCursorRectsForView:aView
{
    int i = 0;

    while (i < PRIV->nCursors)
        if (PRIV->cursors[i].view == aView)
            PRIV->cursors[i] = PRIV->cursors[--PRIV->nCursors];
        else
            i++;
    return self;
}

/* Ask each view for its cursor rectangles again. */
- _resetCursorRectsOf:aView
{
    List *subs = [aView subviews];
    unsigned i, n = [subs count];

    [aView resetCursorRects];
    for (i = 0; i < n; i++)
        [self _resetCursorRectsOf:[subs objectAt:i]];
    return self;
}

/* Make all the cursor rectangles again. */
- resetCursorRects
{
    [self discardCursorRects];
    return [self _resetCursorRectsOf:contentView];
}

/* Write the frame to a string: "x y w h sx sy sw sh" (the frame and the
 * screen). */
- (void)saveFrameToString:(char *)string
{
    const NXRect *s = &_NXMainScreen()->screenBounds;

    sprintf(string, "%d %d %d %d %d %d %d %d", (int)frame.origin.x, (int)frame.origin.y,
            (int)frame.size.width, (int)frame.size.height, (int)s->origin.x, (int)s->origin.y,
            (int)s->size.width, (int)s->size.height);
}

/* Set the frame from a string of saveFrameToString:. */
- (void)setFrameFromString:(const char *)string
{
    int x, y, w, h;
    NXRect f;

    if (!string || sscanf(string, "%d %d %d %d", &x, &y, &w, &h) != 4)
        return;
    NXSetRect(&f, x, y, w, h);
    [self placeWindow:&f];
}

/* Save the frame with a name (in memory). */
- (void)saveFrameUsingName:(const char *)name
{
    savedFrame *f;

    if (!name)
        return;
    for (f = savedFrames; f; f = f->next)
        if (strcmp(f->name, name) == 0)
            break;
    if (!f) {
        f = calloc(1, sizeof(*f));
        if (!f)
            return;
        f->name = strdup(name);
        f->next = savedFrames;
        savedFrames = f;
    }
    [self saveFrameToString:f->frame];
}

/* Set the frame from a saved frame. Return NO if there is none. */
- (BOOL)setFrameUsingName:(const char *)name
{
    savedFrame *f;

    for (f = savedFrames; name && f; f = f->next)
        if (strcmp(f->name, name) == 0) {
            [self setFrameFromString:f->frame];
            return YES;
        }
    return NO;
}

/* Save the frame with this name at each change. */
- (BOOL)setFrameAutosaveName:(const char *)name
{
    free(PRIV->autosaveName);
    PRIV->autosaveName = copy(name);
    if (name)
        [self saveFrameUsingName:name];
    return YES;
}

/* Return the autosave name. */
- (const char *)frameAutosaveName
{
    return PRIV->autosaveName;
}

/* Write the window: the frame, the style, the title, the background,
 * the content view and the delegate (a reference). */
- write:(NXTypedStream *)stream
{
    int style = wFlags.style, backing = wFlags.backing, mask = wFlags.buttonMask;
    const char *title = [self title];

    [super write:stream];
    NXWriteRect(stream, &frame);
    NXWriteTypes(stream, "iiif*", &style, &backing, &mask, &backgroundGray, &title);
    NXWriteObject(stream, contentView);
    NXWriteObjectReference(stream, delegate);
    return self;
}

/* Read the window. */
- read:(NXTypedStream *)stream
{
    int style, backing, mask;
    char *title = NULL;

    [super read:stream];
    _private = calloc(1, sizeof(winPrivate));
    PRIV->maxSize.width = PRIV->maxSize.height = 10000;
    PRIV->depthLimit = [Window defaultDepthLimit];
    NXReadRect(stream, &frame);
    NXReadTypes(stream, "iiif*", &style, &backing, &mask, &backgroundGray, &title);
    wFlags.style = style;
    wFlags.backing = backing;
    wFlags.buttonMask = mask;
    wFlags.dontFreeWhenClosed = YES;
    PRIV->background = NXConvertGrayAlphaToColor(backgroundGray, NX_NOALPHA);
    PRIV->title = title;
    contentView = NXReadObject(stream);
    delegate = NXReadObject(stream);
    firstResponder = self;
    [contentView windowChanged:self];
    [contentView setNextResponder:self];
    return self;
}

@end
