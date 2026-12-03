/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Window server functions of the Application Kit. */
#ifndef PUBLICWRAPS_H
#define PUBLICWRAPS_H

#ifdef __cplusplus
extern "C" {
#endif

/* Change a window number of the context to a global window number, and back. */
extern void NXConvertWinNumToGlobal(int winNum, unsigned int *globalNum);
extern void NXConvertGlobalToWinNum(int globalNum, unsigned int *winNum);

/* Get the number of windows of the context, and their numbers. */
extern void NXCountWindows(int *count);
extern void NXWindowList(int size, int list[]);

/* Copy the current graphics state to the user object gs, and set it from gs. */
extern void NXCopyCurrentGState(int gs);
extern void NXSetGState(int gs);

/* Make a beep. */
extern void NXBeep(void);

#ifdef __cplusplus
}
#endif

#endif /* PUBLICWRAPS_H */
