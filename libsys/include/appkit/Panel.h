/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Alert panels. With no window server, an alert panel writes its text to
 * the standard error. If the standard input is a terminal, the user
 * types the number of a button. The Panel class comes in a later release
 * of this SDK.
 */
#ifndef PANEL_H
#define PANEL_H

#include <objc/objc.h>

/* The return values of an alert panel. */
#define NX_ALERTDEFAULT 1
#define NX_ALERTALTERNATE 0
#define NX_ALERTOTHER (-1)
#define NX_ALERTERROR (-2)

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

#endif /* PANEL_H */
