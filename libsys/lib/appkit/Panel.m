/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Panel: a window that helps the user. A panel is not freed when it
 * closes. Escape and Return click the Cancel and OK buttons (the views
 * with the tags NX_CANCELTAG and NX_OKTAG).
 */
#import "appkitpriv.h"
#import <appkit/Panel.h>

@implementation Panel

/* Make a panel. */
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

/* Make a panel with the default values. */
+ new { return [[self alloc] init]; }

/* Initialize a panel. It hides when the application is not active. */
- initContent:(const NXRect *)contentRect
         style:(int)aStyle
       backing:(int)bufferingType
    buttonMask:(int)mask
         defer:(BOOL)flag
{
    [super initContent:contentRect style:aStyle backing:bufferingType buttonMask:mask defer:flag];
    wFlags.isPanel = YES;
    wFlags.hideOnDeactivate = YES;
    wFlags.dontFreeWhenClosed = YES;
    return self;
}

/* Initialize a titled panel with a close button. */
- init
{
    NXRect r = {{100, 100}, {300, 200}};

    return [self initContent:&r
                       style:NX_TITLEDSTYLE
                     backing:NX_BUFFERED
                  buttonMask:NX_CLOSEBUTTONMASK
                       defer:NO];
}

/* Do a Command-key equivalent. Command-period clicks the Cancel button. */
- (BOOL)commandKey:(NXEvent *)theEvent
{
    if (theEvent && theEvent->data.key.charCode == '.' && [self _clickTag:NX_CANCELTAG])
        return YES;
    return [super commandKey:theEvent];
}

/* Send performClick: to the view with the tag. Return YES if there is
 * one that responds. */
- (BOOL)_clickTag:(int)aTag
{
    id v = [contentView findViewWithTag:aTag];

    if (!v || ![v respondsTo:@selector(performClick:)])
        return NO;
    [v perform:@selector(performClick:) with:self];
    return YES;
}

/* Escape clicks the Cancel button. Return clicks the OK button. The
 * other keys go to the next responder. */
- keyDown:(NXEvent *)theEvent
{
    if (theEvent) {
        unsigned c = theEvent->data.key.charCode;
        if (c == 0x1b && [self _clickTag:NX_CANCELTAG])
            return self;
        if ((c == '\r' || c == 3) && [self _clickTag:NX_OKTAG])
            return self;
    }
    return [super keyDown:theEvent];
}

/* Return YES if the panel floats above the other windows. */
- (BOOL)isFloatingPanel
{
    return wFlags2.floatingPanel;
}

/* Make the panel float above the other windows (flag YES). */
- setFloatingPanel:(BOOL)flag
{
    wFlags2.floatingPanel = flag;
    return self;
}

/* Return YES if the panel becomes key only when a view needs the keys. */
- (BOOL)doesBecomeKeyOnlyIfNeeded
{
    return wFlags2.becomeKeyOnlyIfNeeded;
}

/* Make the panel key only when a view needs the keys (flag YES). */
- setBecomeKeyOnlyIfNeeded:(BOOL)flag
{
    wFlags2.becomeKeyOnlyIfNeeded = flag;
    return self;
}

/* Return YES if the panel gets events while a modal window runs. */
- (BOOL)worksWhenModal
{
    return wFlags2.worksWhenModal;
}

/* Let the panel get events while a modal window runs (flag YES). */
- setWorksWhenModal:(BOOL)flag
{
    wFlags2.worksWhenModal = flag;
    return self;
}

@end
