/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Panel: a window for a control panel or an attention panel. Also the
 * alert panels. With no window server, an alert panel writes its text to
 * the standard error. If the standard input is a terminal, the user
 * types the number of a button.
 */
#ifndef PANEL_H
#define PANEL_H

#import <appkit/Window.h>

/* The return values of an alert panel. */
#define NX_ALERTDEFAULT 1
#define NX_ALERTALTERNATE 0
#define NX_ALERTOTHER (-1)
#define NX_ALERTERROR (-2)

/* The tags of the OK and Cancel buttons. */
#define NX_OKTAG 1
#define NX_CANCELTAG 0

#ifdef __cplusplus
extern "C" {
#endif

/* Show an alert. msg is a printf format for the other arguments. A NULL
 * title gives "Alert". A NULL defaultButton gives "OK". A NULL
 * alternateButton or otherButton is not shown. */
extern int NXRunAlertPanel(const char *title, const char *msg, const char *defaultButton,
                           const char *alternateButton, const char *otherButton, ...);
/* The same, but each string is first looked up in the string table
 * "table.strings" of the main bundle. */
extern int NXRunLocalizedAlertPanel(const char *table, const char *title, const char *msg,
                                    const char *defaultButton, const char *alternateButton,
                                    const char *otherButton, ...);

#ifdef __cplusplus
}
#endif

@interface Panel : Window {
}

+ newContent:(const NXRect *)contentRect
         style:(int)aStyle
       backing:(int)bufferingType
    buttonMask:(int)mask
         defer:(BOOL)flag;
+ new;
- initContent:(const NXRect *)contentRect
         style:(int)aStyle
       backing:(int)bufferingType
    buttonMask:(int)mask
         defer:(BOOL)flag;
- init;
/* Command-key equivalents and Escape (Cancel) or Return (OK). */
- (BOOL)commandKey:(NXEvent *)theEvent;
- keyDown:(NXEvent *)theEvent;
/* A floating panel is above the other windows. */
- (BOOL)isFloatingPanel;
- setFloatingPanel:(BOOL)flag;
/* A panel that becomes key only if a view in it needs the keys. */
- (BOOL)doesBecomeKeyOnlyIfNeeded;
- setBecomeKeyOnlyIfNeeded:(BOOL)flag;
/* A panel that gets events while a modal window runs. */
- (BOOL)worksWhenModal;
- setWorksWhenModal:(BOOL)flag;
@end

#endif /* PANEL_H */
