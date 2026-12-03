/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Window: a window with a content view. With no window server, a window
 * keeps its state in memory and draws to the current Display PostScript
 * context. The base coordinates of the window are those of its content
 * rectangle.
 */
#ifndef WINDOW_H
#define WINDOW_H

#import <appkit/Responder.h>
#import <appkit/color.h>
#import <appkit/graphics.h>
#import <appkit/screens.h>
#import <objc/hashtable.h>

/* The window styles. */
#define NX_PLAINSTYLE 0
#define NX_TITLEDSTYLE 1
#define NX_MENUSTYLE 2
#define NX_MINIWINDOWSTYLE 3
#define NX_MINIWORLDSTYLE 4
#define NX_TOKENSTYLE 5
#define NX_RESIZEBARSTYLE 6
#define NX_SIZEBARSTYLE NX_RESIZEBARSTYLE
#define NX_FIRSTWINSTYLE NX_PLAINSTYLE
#define NX_LASTWINSTYLE NX_RESIZEBARSTYLE
#define NX_NUMWINSTYLES (NX_LASTWINSTYLE - NX_FIRSTWINSTYLE + 1)

/* The title bar buttons. */
#define NX_CLOSEBUTTONMASK 1
#define NX_MINIATURIZEBUTTONMASK 4

#define NX_ICONWIDTH 48.0
#define NX_ICONHEIGHT 48.0
#define NX_TOKENWIDTH 64.0
#define NX_TOKENHEIGHT 64.0

/* The window levels. */
#define NX_NORMALLEVEL 0
#define NX_FLOATINGLEVEL 3
#define NX_DOCKLEVEL 5
#define NX_SUBMENULEVEL 10
#define NX_MAINMENULEVEL 20

/* The largest string of saveFrameToString:. */
#define NX_MAXFRAMESTRINGLENGTH 300

@interface Window : Responder {
    NXRect frame;
    id contentView;
    id delegate;
    id firstResponder;
    id lastLeftHit;
    id lastRightHit;
    id counterpart;
    id fieldEditor;
    int winEventMask;
    int windowNum;
    float backgroundGray;
    struct _wFlags {
        unsigned int style : 4;
        unsigned int backing : 2;
        unsigned int buttonMask : 3;
        unsigned int visible : 1;
        unsigned int isMainWindow : 1;
        unsigned int isKeyWindow : 1;
        unsigned int isPanel : 1;
        unsigned int hideOnDeactivate : 1;
        unsigned int dontFreeWhenClosed : 1;
        unsigned int oneShot : 1;
    } wFlags;
    struct _wFlags2 {
        unsigned int deferred : 1;
        unsigned int docEdited : 1;
        unsigned int dynamicDepthLimit : 1;
        unsigned int worksWhenModal : 1;
        unsigned int becomeKeyOnlyIfNeeded : 1;
        unsigned int floatingPanel : 1;
        unsigned int excludedFromWindowsMenu : 1;
        unsigned int avoidsActivation : 1;
        unsigned int needsDisplay : 1;
        unsigned int cursorRectsDisabled : 1;
        unsigned int _RESERVED : 6;
    } wFlags2;
    id _borderView;
    short _displayDisabled;
    short _flushDisabled;
    void *_cursorRects;
    NXHashTable *_trectTable;
    id _invalidCursorView;
    id _miniIcon;
    void *_private;
}

/* The frame for a content rectangle, and the reverse. */
+ getFrameRect:(NXRect *)fRect forContentRect:(const NXRect *)cRect style:(int)aStyle;
+ getContentRect:(NXRect *)cRect forFrameRect:(const NXRect *)fRect style:(int)aStyle;
+ (NXCoord)minFrameWidth:(const char *)aTitle forStyle:(int)aStyle buttonMask:(int)aMask;
+ (NXWindowDepth)defaultDepthLimit;
+ (void)removeFrameUsingName:(const char *)name;

/* Make and free a window. */
+ newContent:(const NXRect *)contentRect
         style:(int)aStyle
       backing:(int)bufferingType
    buttonMask:(int)mask
         defer:(BOOL)flag;
+ newContent:(const NXRect *)contentRect
         style:(int)aStyle
       backing:(int)bufferingType
    buttonMask:(int)mask
         defer:(BOOL)flag
        screen:(const NXScreen *)screen;
+ new;
- init;
- initContent:(const NXRect *)contentRect
         style:(int)aStyle
       backing:(int)bufferingType
    buttonMask:(int)mask
         defer:(BOOL)flag;
- initContent:(const NXRect *)contentRect
         style:(int)aStyle
       backing:(int)bufferingType
    buttonMask:(int)mask
         defer:(BOOL)flag
        screen:(const NXScreen *)screen;
- free;
- awake;

/* The title, the content view and the delegate. */
- setTitle:(const char *)aString;
- setTitleAsFilename:(const char *)aString;
- (const char *)title;
- setExcludedFromWindowsMenu:(BOOL)flag;
- (BOOL)isExcludedFromWindowsMenu;
- setContentView:aView;
- contentView;
- setDelegate:anObject;
- delegate;
- (int)buttonMask;
- (int)windowNum;
- (int)style;
- getFieldEditor:(BOOL)createFlag for:anObject;
- endEditingFor:anObject;

/* The place and the size. */
- placeWindowAndDisplay:(const NXRect *)frameRect;
- placeWindow:(const NXRect *)frameRect;
- placeWindow:(const NXRect *)frameRect screen:(const NXScreen *)screen;
- (BOOL)constrainFrameRect:(NXRect *)frameRect toScreen:(const NXScreen *)screen;
- sizeWindow:(NXCoord)width :(NXCoord)height;
- moveTo:(NXCoord)x :(NXCoord)y;
- moveTopLeftTo:(NXCoord)x :(NXCoord)y;
- moveTo:(NXCoord)x :(NXCoord)y screen:(const NXScreen *)screen;
- moveTopLeftTo:(NXCoord)x :(NXCoord)y screen:(const NXScreen *)screen;
- getFrame:(NXRect *)theRect;
- getFrame:(NXRect *)rect andScreen:(const NXScreen **)screen;
- getMouseLocation:(NXPoint *)thePoint;
- center;
- getMinSize:(NXSize *)size;
- getMaxSize:(NXSize *)size;
- setMinSize:(const NXSize *)size;
- setMaxSize:(const NXSize *)size;
- (int)resizeFlags;
- convertBaseToScreen:(NXPoint *)aPoint;
- convertScreenToBase:(NXPoint *)aPoint;
- (const NXScreen *)screen;
- (const NXScreen *)bestScreen;

/* Drawing. */
- useOptimizedDrawing:(BOOL)flag;
- disableFlushWindow;
- reenableFlushWindow;
- (BOOL)isFlushWindowDisabled;
- flushWindow;
- flushWindowIfNeeded;
- disableDisplay;
- reenableDisplay;
- (BOOL)isDisplayEnabled;
- displayIfNeeded;
- display;
- displayBorder;
- update;
- setBackgroundGray:(float)value;
- (float)backgroundGray;
- setBackgroundColor:(NXColor)color;
- (NXColor)backgroundColor;
- (int)gState;
- setBackingType:(int)bufferingType;
- (int)backingType;
- setOneShot:(BOOL)flag;
- (BOOL)isOneShot;
- setDepthLimit:(NXWindowDepth)limit;
- (NXWindowDepth)depthLimit;
- setDynamicDepthLimit:(BOOL)flag;
- (BOOL)hasDynamicDepthLimit;
- (BOOL)canStoreColor;

/* Events. */
- (int)setEventMask:(int)newMask;
- (int)addToEventMask:(int)newEvents;
- (int)removeFromEventMask:(int)oldEvents;
- (int)eventMask;
- setTrackingRect:(const NXRect *)aRect
           inside:(BOOL)insideFlag
            owner:anObject
              tag:(int)trackNum
             left:(BOOL)leftDown
            right:(BOOL)rightDown;
- discardTrackingRect:(int)trackNum;
- makeFirstResponder:aResponder;
- firstResponder;
- sendEvent:(NXEvent *)theEvent;
- windowExposed:(NXEvent *)theEvent;
- windowMoved:(NXEvent *)theEvent;
- screenChanged:(NXEvent *)theEvent;
- rightMouseDown:(NXEvent *)theEvent;
- (BOOL)commandKey:(NXEvent *)theEvent;
- (BOOL)tryToPerform:(SEL)anAction with:anObject;
- validRequestorForSendType:(NXAtom)sendType andReturnType:(NXAtom)returnType;

/* Key and main window, order and close. */
- makeKeyWindow;
- becomeKeyWindow;
- resignKeyWindow;
- becomeMainWindow;
- resignMainWindow;
- (BOOL)isKeyWindow;
- (BOOL)isMainWindow;
- (BOOL)canBecomeKeyWindow;
- (BOOL)canBecomeMainWindow;
- (BOOL)worksWhenModal;
- makeKeyAndOrderFront:sender;
- orderFront:sender;
- orderBack:sender;
- orderOut:sender;
- orderWindow:(int)place relativeTo:(int)otherWin;
- orderFrontRegardless;
- (BOOL)isVisible;
- close;
- performClose:sender;
- setFreeWhenClosed:(BOOL)flag;
- miniaturize:sender;
- deminiaturize:sender;
- performMiniaturize:sender;
- setHideOnDeactivate:(BOOL)flag;
- (BOOL)doesHideOnDeactivate;
- setAvoidsActivation:(BOOL)flag;
- (BOOL)avoidsActivation;
- setDocEdited:(BOOL)flag;
- (BOOL)isDocEdited;
- dragFrom:(float)x :(float)y eventNum:(int)num;
- counterpart;

/* The miniwindow. */
- setMiniwindowIcon:(const char *)anIcon;
- setMiniwindowImage:image;
- setMiniwindowTitle:(const char *)title;
- (const char *)miniwindowIcon;
- miniwindowImage;
- (const char *)miniwindowTitle;

/* Cursor rectangles. */
- addCursorRect:(const NXRect *)aRect cursor:anObj forView:aView;
- removeCursorRect:(const NXRect *)aRect cursor:anObj forView:aView;
- disableCursorRects;
- enableCursorRects;
- discardCursorRects;
- invalidateCursorRectsForView:aView;
- resetCursorRects;

/* Saved frames. */
- (void)saveFrameToString:(char *)string;
- (void)setFrameFromString:(const char *)string;
- (void)saveFrameUsingName:(const char *)name;
- (BOOL)setFrameUsingName:(const char *)name;
- (BOOL)setFrameAutosaveName:(const char *)name;
- (const char *)frameAutosaveName;

/* Archiving. */
- write:(NXTypedStream *)stream;
- read:(NXTypedStream *)stream;
@end

/* The messages that a window sends to its delegate. */
@interface Object (WindowDelegate)
- windowWillClose:sender;
- windowWillReturnFieldEditor:sender toObject:client;
- windowWillResize:sender toSize:(NXSize *)frameSize;
- windowDidResize:sender;
- windowDidExpose:sender;
- windowWillMove:sender;
- windowDidMove:sender;
- windowDidBecomeKey:sender;
- windowDidResignKey:sender;
- windowDidBecomeMain:sender;
- windowDidResignMain:sender;
- windowWillMiniaturize:sender toMiniwindow:miniwindow;
- windowDidMiniaturize:sender;
- windowDidDeminiaturize:sender;
- windowDidUpdate:sender;
- windowDidChangeScreen:sender;
@end

#endif /* WINDOW_H */
