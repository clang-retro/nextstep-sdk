/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * NXArgc and NXArgv: the arguments of main for all functions. The start
 * code sets environ before the constructors run. The kernel puts argc,
 * the argv pointers, a null pointer and the environment pointers next to
 * each other on the stack. Thus a constructor finds argc and argv from
 * environ.
 */
#include <stddef.h>

extern char **environ;

int NXArgc;
char **NXArgv;

/* Find argc and argv below environ and set NXArgc and NXArgv. */
__attribute__((constructor)) static void
find_arguments(void)
{
    long *p;
    long i;

    if (environ == NULL || environ[-1] != NULL)
        return;
    p = (long *)(environ - 1);
    for (i = 0; i < 65536; i++) {
        /* p[-1 - i] is argc if argv has i entries. */
        if (p[-1 - i] == i) {
            NXArgc = (int)i;
            NXArgv = (char **)(p - i);
            return;
        }
        if (p[-1 - i] == 0)
            return;
    }
}
