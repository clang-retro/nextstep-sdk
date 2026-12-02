/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The input and output functions of the 4.3BSD multiple-precision
 * integer library.
 */
#include <ctype.h>
#include <mp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Read a number in the base (2 to 16) from f into a. Skip the white
 * space before it. Return 0, or EOF if there is no number. */
int
m_in(MINT *a, int base, FILE *f)
{
    MINT *mb = itom(base), *digit, acc = {0, NULL};
    int c, neg = 0, any = 0;
    do
        c = getc(f);
    while (c != EOF && isspace(c));
    if (c == '-') {
        neg = 1;
        c = getc(f);
    }
    for (;; c = getc(f)) {
        int v;
        if (c == EOF)
            break;
        if (isdigit(c))
            v = c - '0';
        else if (isalpha(c))
            v = tolower(c) - 'a' + 10;
        else
            v = base;
        if (v >= base) {
            ungetc(c, f);
            break;
        }
        any = 1;
        mult(&acc, mb, &acc);
        digit = itom(v);
        madd(&acc, digit, &acc);
        mfree(digit);
    }
    mfree(mb);
    if (!any) {
        FREE(acc);
        return EOF;
    }
    if (neg)
        acc.len = -acc.len;
    move(&acc, a);
    FREE(acc);
    return 0;
}

/* Write a in the base (2 to 16) to f, with a new line. */
void
m_out(MINT *a, int base, FILE *f)
{
    MINT x = {0, NULL};
    char *buf;
    int n = (a->len < 0 ? -a->len : a->len) * 15 + 2, k = n;
    short r;
    buf = malloc(n + 1);
    if (!buf) {
        fprintf(stderr, "mp: no memory in m_out\n");
        abort();
    }
    buf[k] = 0;
    move(a, &x);
    if (x.len < 0)
        x.len = -x.len;
    do {
        sdiv(&x, base, &x, &r);
        buf[--k] = "0123456789abcdef"[r];
    } while (x.len != 0);
    if (a->len < 0)
        buf[--k] = '-';
    fprintf(f, "%s\n", buf + k);
    free(buf);
    FREE(x);
}

/* Read a decimal number from the standard input into a. Return 0, or EOF
 * if there is no number. */
int
min(MINT *a)
{
    return m_in(a, 10, stdin);
}

/* Read an octal number from the standard input into a. Return 0, or EOF
 * if there is no number. */
int
omin(MINT *a)
{
    return m_in(a, 8, stdin);
}

/* Write a in decimal to the standard output, with a new line. */
void
mout(MINT *a)
{
    m_out(a, 10, stdout);
}

/* Write a in octal to the standard output, with a new line. */
void
omout(MINT *a)
{
    m_out(a, 8, stdout);
}

/* Write a in decimal to f, with a new line. */
void
fmout(MINT *a, FILE *f)
{
    m_out(a, 10, f);
}
