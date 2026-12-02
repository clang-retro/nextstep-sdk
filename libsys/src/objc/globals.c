/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The constants NO, YES and nil as variables. objc.h gives them as
 * macros; old object files can refer to the variables.
 */
#include <objc/objc.h>

#undef NO
#undef YES
#undef nil

const BOOL NO = 0;
const BOOL YES = 1;
const id nil = 0;
