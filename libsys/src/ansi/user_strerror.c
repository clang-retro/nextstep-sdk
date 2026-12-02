/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * picolibc's strerror refers to _user_strerror as a weak symbol, so that
 * a program can add its own messages. ld_classic does not accept an
 * undefined weak symbol in a static program, so strerror (and perror)
 * did not link. This definition gives no messages of its own.
 */
#include <stddef.h>

char *_user_strerror(int errnum, int internal, int *errptr);

/* Return null: there are no messages other than picolibc's. */
char *
_user_strerror(int errnum, int internal, int *errptr)
{
    (void)errnum;
    (void)internal;
    (void)errptr;
    return NULL;
}
