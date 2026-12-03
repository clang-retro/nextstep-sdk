/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The screens. With no window server, there is one screen of 1120 by 832
 * points with the depth NX_TwoBitGrayDepth. */
#ifndef SCREENS_H
#define SCREENS_H

#include <appkit/graphics.h>

/* A screen. You can read the fields. */
typedef struct _NXScreen {
    int screenNumber;
    NXRect screenBounds;
    short _reservedShort[6];
    NXWindowDepth depth;
    int _reserved[3];
} NXScreen;

#endif /* SCREENS_H */
