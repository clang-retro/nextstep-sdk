/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The 4.3BSD multiple-precision integer library. Link with -lmp.
 *
 * A MINT has |len| digits in val, the least significant digit first.
 * Each digit is from 0 to 2^15 - 1. The sign of len is the sign of the
 * number. Make each MINT with itom or xtom, or set len to 0. A function
 * frees the old digits of its result arguments.
 */
#ifndef _MP_H_
#define _MP_H_

#include <stdio.h>

#define MINT struct mint
MINT
{
    int len;
    short *val;
};

/* Free the digits of the MINT x (not a pointer), and set it to 0. */
#define FREE(x)                                                                                    \
    {                                                                                              \
        if ((x).len != 0) {                                                                        \
            free((char *)(x).val);                                                                 \
            (x).len = 0;                                                                           \
        }                                                                                          \
    }
#define shfree(u) free((char *)(u))

#ifdef __BIG_ENDIAN__
struct half {
    short high;
    short low;
};
#else
struct half {
    short low;
    short high;
};
#endif

#ifdef __cplusplus
extern "C" {
#endif
MINT *itom(int n);
MINT *xtom(char *s);
char *mtox(MINT *a);
short *xalloc(int nint, char *s);
void mfree(MINT *a);
void madd(MINT *a, MINT *b, MINT *c);
void msub(MINT *a, MINT *b, MINT *c);
void mult(MINT *a, MINT *b, MINT *c);
void mdiv(MINT *a, MINT *b, MINT *q, MINT *r);
void sdiv(MINT *a, int n, MINT *q, short *r);
int msqrt(MINT *a, MINT *b, MINT *r);
void gcd(MINT *a, MINT *b, MINT *c);
void invert(MINT *a, MINT *b, MINT *c);
void rpow(MINT *a, int n, MINT *b);
int mcmp(MINT *a, MINT *b);
void move(MINT *a, MINT *b);
int min(MINT *a);
int omin(MINT *a);
void mout(MINT *a);
void omout(MINT *a);
void fmout(MINT *a, FILE *f);
int m_in(MINT *a, int base, FILE *f);
void m_out(MINT *a, int base, FILE *f);
#ifdef __cplusplus
}
#endif

#define VOID

#endif /* _MP_H_ */
