/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The small part of the BSD terminal library that the NeXTSTEP system
 * library exports: the default terminal names and tputs. The curses
 * library comes from consoleui (PDCurses).
 */
#include <ctype.h>
#include <stddef.h>

/* The terminal name that curses uses when TERM is not set. */
char *Def_term = "unknown";

/* Not 0 if the program set the terminal name, so that curses must not
 * read TERM. */
char My_term = 0;

/* Write the capability string str with outc, one character at a time.
 * Skip the padding at the start of str (digits, a point and a star),
 * because a terminal emulator does not need padding. affcnt is the
 * number of lines that the operation changes, and is not used. Return
 * 0. */
int
tputs(const char *str, int affcnt, int (*outc)(int))
{
    (void)affcnt;
    if (!str || !outc)
        return 0;
    while (isdigit((unsigned char)*str) || *str == '.')
        str++;
    if (*str == '*')
        str++;
    while (*str)
        (*outc)((unsigned char)*str++);
    return 0;
}
