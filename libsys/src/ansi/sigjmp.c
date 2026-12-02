/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The function form of siglongjmp. */
#include <setjmp.h>
#include <stddef.h>

#undef siglongjmp

_Static_assert(offsetof(__typeof__(((sigjmp_buf){ 0 })[0]), jmpb) == 8,
               "sigsetjmp.S expects the jmp_buf at offset 8");

/* Restore the signal mask that sigsetjmp saved (if it saved one) and jump
 * back to sigsetjmp, which then returns val. */
void
siglongjmp(sigjmp_buf env, int val)
{
    __sigjmp_setsigs(env);
    longjmp(env[0].jmpb, val);
}
