/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The outline of linked data. The NXDataLinkManager class comes in a
 * later release of this SDK. */
#ifndef NXDATALINKMANAGER_H
#define NXDATALINKMANAGER_H

#include <appkit/graphics.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Draw the link outline just outside aRect in the current graphics
 * state: a solid outline for a destination, a dashed one for a source. */
extern void NXFrameLinkRect(const NXRect *aRect, BOOL isDestination);
/* The width of the link outline (2.0). */
extern float NXLinkFrameThickness(void);

#ifdef __cplusplus
}
#endif

#endif /* NXDATALINKMANAGER_H */
