/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * View: a rectangle in a window that draws and gets events. Views make a
 * tree: each view has a superview and a list of subviews. The frame is
 * in the coordinates of the superview. The bounds give the coordinates
 * of the view.
 */
#ifndef VIEW_H
#define VIEW_H

#import <appkit/Responder.h>
#import <appkit/graphics.h>
#import <appkit/screens.h>

/* The autosizing mask. */
#define NX_NOTSIZABLE 0
#define NX_MINXMARGINSIZABLE 1
#define NX_WIDTHSIZABLE 2
#define NX_MAXXMARGINSIZABLE 4
#define NX_MINYMARGINSIZABLE 8
#define NX_HEIGHTSIZABLE 16
#define NX_MAXYMARGINSIZABLE 32

/* The values of NXDrawingStatus. */
#define NX_DRAWING 1  /* drawing on the screen */
#define NX_PRINTING 2 /* printing */
#define NX_COPYING 3  /* copying to the pasteboard */

#ifdef __cplusplus
extern "C" {
#endif

/* What the views draw now: NX_DRAWING, NX_PRINTING or NX_COPYING. */
extern short NXDrawingStatus;
/* YES if a print operation draws the selection too. */
extern BOOL NXScreenDump;

#ifdef __cplusplus
}
#endif

@interface View : Responder {
    NXRect frame;
    NXRect bounds;
    id superview;
    id subviews;
    id window;
    struct __vFlags {
        unsigned int noClip : 1;
        unsigned int translatedDraw : 1;
        unsigned int drawInSuperview : 1;
        unsigned int alreadyFlipped : 1;
        unsigned int needsFlipped : 1;
        unsigned int rotatedFromBase : 1;
        unsigned int rotatedOrScaledFromBase : 1;
        unsigned int opaque : 1;
        unsigned int disableAutodisplay : 1;
        unsigned int needsDisplay : 1;
        unsigned int validGState : 1;
        unsigned int newGState : 1;
        unsigned int _RESERVED : 2;
        unsigned int _noVerticalAutosizing : 1;
        unsigned int _hasDirtySubview : 1;
    } vFlags;
    struct ___vFlags {
        unsigned int autosizing : 6;
        unsigned int autoresizeSubviews : 1;
        unsigned int notifyWhenFlipped : 1;
        unsigned int ancestorNotifyWasEnabled : 1;
        unsigned int needsAncestorNotify : 1;
        unsigned int notifyToInitGState : 1;
        unsigned int wantsGState : 1;
        unsigned int noCopyOnScroll : 1;
        unsigned int noDisplayOnScroll : 1;
        unsigned int specialClip : 1;
        unsigned int mark : 1;
    } _vFlags;
    int _gState;
    float _frameAngle;
    float _boundsAngle;
    NXAtom *_dragTypes;
    void *_vPrivate;
}

/* Make and free a view. */
+ newFrame:(const NXRect *)frameRect;
+ new;
- init;
- initFrame:(const NXRect *)frameRect;
- awake;
- free;

/* The view tree. */
- window;
- superview;
- subviews;
- (BOOL)isDescendantOf:aView;
- findAncestorSharedWith:aView;
- opaqueAncestor;
- addSubview:aView;
- addSubview:aView :(int)place relativeTo:otherView;
- windowChanged:newWindow;
- removeFromSuperview;
- replaceSubview:oldView with:newView;
- findViewWithTag:(int)aTag;
- (int)tag;

/* Frame changes and autosizing. */
- notifyAncestorWhenFrameChanged:(BOOL)flag;
- suspendNotifyAncestorWhenFrameChanged:(BOOL)flag;
- notifyWhenFlipped:(BOOL)flag;
- descendantFrameChanged:sender;
- descendantFlipped:sender;
- resizeSubviews:(const NXSize *)oldSize;
- superviewSizeChanged:(const NXSize *)oldSize;
- setAutoresizeSubviews:(BOOL)flag;
- setAutosizing:(unsigned int)mask;
- (unsigned int)autosizing;

/* The frame. */
- moveTo:(NXCoord)x :(NXCoord)y;
- sizeTo:(NXCoord)width :(NXCoord)height;
- setFrame:(const NXRect *)frameRect;
- rotateTo:(NXCoord)angle;
- moveBy:(NXCoord)deltaX :(NXCoord)deltaY;
- sizeBy:(NXCoord)deltaWidth :(NXCoord)deltaHeight;
- rotateBy:(NXCoord)deltaAngle;
- getFrame:(NXRect *)theRect;
- (float)frameAngle;

/* The bounds. */
- setDrawOrigin:(NXCoord)x :(NXCoord)y;
- setDrawSize:(NXCoord)width :(NXCoord)height;
- setDrawRotation:(NXCoord)angle;
- translate:(NXCoord)x :(NXCoord)y;
- scale:(NXCoord)x :(NXCoord)y;
- rotate:(NXCoord)angle;
- getBounds:(NXRect *)theRect;
- (float)boundsAngle;
- setFlipped:(BOOL)flag;
- (BOOL)isFlipped;
- (BOOL)isRotatedFromBase;
- (BOOL)isRotatedOrScaledFromBase;
- setOpaque:(BOOL)flag;
- (BOOL)isOpaque;

/* Coordinate conversion. A nil view is the window base. */
- convertPointFromSuperview:(NXPoint *)aPoint;
- convertPointToSuperview:(NXPoint *)aPoint;
- convertRectFromSuperview:(NXRect *)aRect;
- convertRectToSuperview:(NXRect *)aRect;
- convertPoint:(NXPoint *)aPoint fromView:aView;
- convertPoint:(NXPoint *)aPoint toView:aView;
- convertSize:(NXSize *)aSize fromView:aView;
- convertSize:(NXSize *)aSize toView:aView;
- convertRect:(NXRect *)aRect fromView:aView;
- convertRect:(NXRect *)aRect toView:aView;
- centerScanRect:(NXRect *)aRect;

/* Drawing. */
- (BOOL)canDraw;
- setAutodisplay:(BOOL)flag;
- (BOOL)isAutodisplay;
- setNeedsDisplay:(BOOL)flag;
- (BOOL)needsDisplay;
- update;
- drawInSuperview;
- (int)gState;
- allocateGState;
- freeGState;
- notifyToInitGState:(BOOL)flag;
- initGState;
- renewGState;
- clipToFrame:(const NXRect *)frameRect;
- (BOOL)lockFocus;
- unlockFocus;
- (BOOL)isFocusView;
- setClipping:(BOOL)flag;
- (BOOL)doesClip;
- (BOOL)getVisibleRect:(NXRect *)theRect;
- displayIfNeeded;
- display:(const NXRect *)rects :(int)rectCount :(BOOL)clipFlag;
- displayFromOpaqueAncestor:(const NXRect *)rects :(int)rectCount :(BOOL)clipFlag;
- display:(const NXRect *)rects :(int)rectCount;
- display;
- drawSelf:(const NXRect *)rects :(int)rectCount;
- (BOOL)shouldDrawColor;

/* Scrolling. */
- scrollPoint:(const NXPoint *)aPoint;
- scrollRectToVisible:(const NXRect *)aRect;
- autoscroll:(NXEvent *)theEvent;
- adjustScroll:(NXRect *)newVisible;
- (BOOL)calcUpdateRects:(NXRect *)rects :(int *)rectCount :(NXRect *)enclRect :(NXRect *)goodRect;
- invalidate:(const NXRect *)rects :(int)rectCount;
- scrollRect:(const NXRect *)aRect by:(const NXPoint *)delta;

/* Events. */
- hitTest:(NXPoint *)aPoint;
- (BOOL)mouse:(NXPoint *)aPoint inRect:(NXRect *)aRect;
- (BOOL)performKeyEquivalent:(NXEvent *)theEvent;
- (BOOL)acceptsFirstMouse;
- (BOOL)shouldDelayWindowOrderingForEvent:(NXEvent *)theEvent;

/* Cursor rectangles. */
- addCursorRect:(const NXRect *)aRect cursor:anObj;
- removeCursorRect:(const NXRect *)aRect cursor:anObj;
- discardCursorRects;
- resetCursorRects;

/* Archiving. */
- write:(NXTypedStream *)stream;
- read:(NXTypedStream *)stream;
@end

#endif /* VIEW_H */
