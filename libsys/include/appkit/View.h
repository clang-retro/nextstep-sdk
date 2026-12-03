/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The drawing state of the views. The View class comes in a later
 * release of this SDK. */
#ifndef VIEW_H
#define VIEW_H

#include <objc/objc.h>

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

#endif /* VIEW_H */
