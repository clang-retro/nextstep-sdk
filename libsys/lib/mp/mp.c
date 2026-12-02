/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The 4.3BSD multiple-precision integer library (libmp): arithmetic,
 * conversion and allocation. A MINT has |len| digits in val, the least
 * significant digit first. Each digit is from 0 to 2^15 - 1. The sign of
 * len is the sign of the number. A number that is 0 has len 0 and no
 * val.
 */
#include <mp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BASE 0x8000
#define MASK 0x7fff

/* Allocate an array of nint digits. If there is no memory, write s and
 * stop the program. */
short *
xalloc(int nint, char *s)
{
    short *p = malloc((nint > 0 ? nint : 1) * sizeof(short));
    if (!p) {
        fprintf(stderr, "mp: no memory in %s\n", s);
        abort();
    }
    return p;
}

/* Return the number of digits of a. */
static int
mlen(const MINT *a)
{
    return a->len < 0 ? -a->len : a->len;
}

/* Put the n digits at d, with the sign neg, into a. Remove the zero
 * digits at the top. Free the old digits of a, and take d (which must
 * come from xalloc). */
static void
mset(MINT *a, short *d, int n, int neg)
{
    while (n > 0 && d[n - 1] == 0)
        n--;
    if (a->len != 0)
        free(a->val);
    if (n == 0) {
        free(d);
        a->len = 0;
        a->val = NULL;
        return;
    }
    a->val = d;
    a->len = neg ? -n : n;
}

/* Compare the magnitudes of the na digits at a and the nb digits at b.
 * Return -1, 0 or 1. */
static int
ucmp(const short *a, int na, const short *b, int nb)
{
    while (na > 0 && a[na - 1] == 0)
        na--;
    while (nb > 0 && b[nb - 1] == 0)
        nb--;
    if (na != nb)
        return na < nb ? -1 : 1;
    while (na-- > 0)
        if (a[na] != b[na])
            return a[na] < b[na] ? -1 : 1;
    return 0;
}

/* Return a new array with the sum of the magnitudes a and b. Put its
 * length in *nr. */
static short *
uadd(const short *a, int na, const short *b, int nb, int *nr)
{
    int n = (na > nb ? na : nb) + 1, i, carry = 0;
    short *r = xalloc(n, "madd");
    for (i = 0; i < n; i++) {
        carry += (i < na ? a[i] : 0) + (i < nb ? b[i] : 0);
        r[i] = (short)(carry & MASK);
        carry >>= 15;
    }
    *nr = n;
    return r;
}

/* Return a new array with the magnitude a minus the magnitude b. The
 * magnitude a must not be less than b. Put its length in *nr. */
static short *
usub(const short *a, int na, const short *b, int nb, int *nr)
{
    int i, borrow = 0;
    short *r = xalloc(na, "msub");
    for (i = 0; i < na; i++) {
        int d = a[i] - (i < nb ? b[i] : 0) - borrow;
        borrow = d < 0;
        r[i] = (short)(d + (borrow ? BASE : 0));
    }
    *nr = na;
    return r;
}

/* Set c to a plus (b times sb), where sb is 1 or -1. */
static void
addsub(const MINT *a, const MINT *b, int sb, MINT *c)
{
    int na = mlen(a), nb = mlen(b), n;
    int nega = a->len < 0, negb = (b->len < 0) != (sb < 0);
    short *r;
    if (nega == negb) {
        r = uadd(a->val, na, b->val, nb, &n);
        mset(c, r, n, nega);
    } else if (ucmp(a->val, na, b->val, nb) >= 0) {
        r = usub(a->val, na, b->val, nb, &n);
        mset(c, r, n, nega);
    } else {
        r = usub(b->val, nb, a->val, na, &n);
        mset(c, r, n, negb);
    }
}

/* Set c to a + b. */
void
madd(MINT *a, MINT *b, MINT *c)
{
    addsub(a, b, 1, c);
}

/* Set c to a - b. */
void
msub(MINT *a, MINT *b, MINT *c)
{
    addsub(a, b, -1, c);
}

/* Set c to a * b. */
void
mult(MINT *a, MINT *b, MINT *c)
{
    int na = mlen(a), nb = mlen(b), i, j, n = na + nb;
    short *r;
    if (na == 0 || nb == 0) {
        mset(c, xalloc(1, "mult"), 0, 0);
        return;
    }
    r = xalloc(n, "mult");
    memset(r, 0, n * sizeof(short));
    for (i = 0; i < na; i++) {
        long carry = 0;
        for (j = 0; j < nb; j++) {
            carry += (long)a->val[i] * b->val[j] + r[i + j];
            r[i + j] = (short)(carry & MASK);
            carry >>= 15;
        }
        for (j = i + nb; carry; j++) {
            carry += r[j];
            r[j] = (short)(carry & MASK);
            carry >>= 15;
        }
    }
    mset(c, r, n, (a->len < 0) != (b->len < 0));
}

/* Divide the magnitude a (na digits) by the magnitude b (nb digits, not
 * 0). Put the quotient in a new array at *q and the remainder in a new
 * array at *r. Both arrays have na digits. */
static void
udivmod(const short *a, int na, const short *b, int nb, short **q, short **r)
{
    int bit, i;
    short *qq = xalloc(na, "mdiv"), *rr = xalloc(na + 1, "mdiv");
    memset(qq, 0, na * sizeof(short));
    memset(rr, 0, (na + 1) * sizeof(short));
    /* Long division, one bit at a time: shift the next bit of a into
     * the remainder, and subtract b if the remainder is not less. */
    for (bit = na * 15 - 1; bit >= 0; bit--) {
        int carry = (a[bit / 15] >> (bit % 15)) & 1;
        for (i = 0; i <= na; i++) {
            int v = (rr[i] << 1) | carry;
            carry = v >> 15;
            rr[i] = (short)(v & MASK);
        }
        if (ucmp(rr, na + 1, b, nb) >= 0) {
            int borrow = 0;
            for (i = 0; i <= na; i++) {
                int d = rr[i] - (i < nb ? b[i] : 0) - borrow;
                borrow = d < 0;
                rr[i] = (short)(d + (borrow ? BASE : 0));
            }
            qq[bit / 15] |= (short)(1 << (bit % 15));
        }
    }
    *q = qq;
    *r = rr;
}

/* Set q to a / b and r to a % b. The quotient goes to 0. The remainder
 * has the sign of a. If b is 0, write a message and stop the
 * program. */
void
mdiv(MINT *a, MINT *b, MINT *q, MINT *r)
{
    int na = mlen(a), nb = mlen(b), nega = a->len < 0;
    short *qq, *rr;
    if (nb == 0) {
        fprintf(stderr, "mp: division by zero\n");
        abort();
    }
    if (na == 0) {
        mset(q, xalloc(1, "mdiv"), 0, 0);
        mset(r, xalloc(1, "mdiv"), 0, 0);
        return;
    }
    udivmod(a->val, na, b->val, nb, &qq, &rr);
    mset(q, qq, na, nega != (b->len < 0));
    mset(r, rr, na + 1, nega);
}

/* Set q to a / n and *r to a % n, for a short n. The remainder has the
 * sign of a. */
void
sdiv(MINT *a, int n, MINT *q, short *r)
{
    MINT *b = itom(n), rm = {0, NULL};
    long v = 0;
    int i;
    mdiv(a, b, q, &rm);
    for (i = mlen(&rm) - 1; i >= 0; i--)
        v = v << 15 | rm.val[i];
    *r = (short)(rm.len < 0 ? -v : v);
    FREE(rm);
    mfree(b);
}

/* Return -1, 0 or 1 if a is less than, equal to or more than b. */
int
mcmp(MINT *a, MINT *b)
{
    int nega = a->len < 0, negb = b->len < 0, c;
    if (nega != negb)
        return nega ? -1 : 1;
    c = ucmp(a->val, mlen(a), b->val, mlen(b));
    return nega ? -c : c;
}

/* Copy a to b. */
void
move(MINT *a, MINT *b)
{
    int n = mlen(a);
    short *d = xalloc(n, "move");
    if (n)
        memcpy(d, a->val, n * sizeof(short));
    mset(b, d, n, a->len < 0);
}

/* Return a new MINT with the value n. */
MINT *
itom(int n)
{
    MINT *a = malloc(sizeof *a);
    unsigned long m = n < 0 ? 0ul - (unsigned long)n : (unsigned long)n;
    short d[3];
    int i = 0;
    if (!a) {
        fprintf(stderr, "mp: no memory in itom\n");
        abort();
    }
    a->len = 0;
    a->val = NULL;
    while (m) {
        d[i++] = (short)(m & MASK);
        m >>= 15;
    }
    if (i) {
        short *v = xalloc(i, "itom");
        memcpy(v, d, i * sizeof(short));
        mset(a, v, i, n < 0);
    }
    return a;
}

/* Free a, which itom or xtom made. */
void
mfree(MINT *a)
{
    if (!a)
        return;
    if (a->len != 0)
        free(a->val);
    free(a);
}

/* Set c to the greatest common divisor of a and b (not negative). */
void
gcd(MINT *a, MINT *b, MINT *c)
{
    MINT x = {0, NULL}, y = {0, NULL}, q = {0, NULL}, r = {0, NULL};
    move(a, &x);
    move(b, &y);
    x.len = mlen(&x);
    y.len = mlen(&y);
    while (y.len != 0) {
        mdiv(&x, &y, &q, &r);
        move(&y, &x);
        move(&r, &y);
    }
    move(&x, c);
    FREE(x);
    FREE(y);
    FREE(q);
    FREE(r);
}

/* Set c to the inverse of a modulo b: (a * c) % b is 1. If a and b
 * have a common divisor, c is 0. */
void
invert(MINT *a, MINT *b, MINT *c)
{
    MINT r0 = {0, NULL}, r1 = {0, NULL}, t0 = {0, NULL}, t1 = {0, NULL};
    MINT q = {0, NULL}, r = {0, NULL}, tmp = {0, NULL}, m = {0, NULL};
    MINT one = {0, NULL};
    short d1 = 1;
    one.len = 1;
    one.val = &d1;
    move(b, &m);
    m.len = mlen(&m);
    mdiv(a, &m, &q, &r1);
    if (r1.len < 0)
        madd(&r1, &m, &r1);
    move(&m, &r0);
    t1.len = 0;
    move(&one, &t1);
    /* The extended algorithm of Euclid: t1 * a is r1 modulo m. */
    while (r1.len != 0) {
        mdiv(&r0, &r1, &q, &r);
        move(&r1, &r0);
        move(&r, &r1);
        mult(&q, &t1, &tmp);
        msub(&t0, &tmp, &tmp);
        move(&t1, &t0);
        move(&tmp, &t1);
    }
    if (mcmp(&r0, &one) != 0) {
        mset(c, xalloc(1, "invert"), 0, 0);
    } else {
        mdiv(&t0, &m, &q, &r);
        if (r.len < 0)
            madd(&r, &m, &r);
        move(&r, c);
    }
    FREE(r0);
    FREE(r1);
    FREE(t0);
    FREE(t1);
    FREE(q);
    FREE(r);
    FREE(tmp);
    FREE(m);
}

/* Set b to a to the power n. */
void
rpow(MINT *a, int n, MINT *b)
{
    MINT base = {0, NULL}, res = {0, NULL};
    short d1 = 1;
    MINT one = {1, NULL};
    one.val = &d1;
    move(a, &base);
    move(&one, &res);
    while (n > 0) {
        if (n & 1)
            mult(&res, &base, &res);
        n >>= 1;
        if (n)
            mult(&base, &base, &base);
    }
    move(&res, b);
    FREE(base);
    FREE(res);
}

/* Set b to the integer square root of a, and r to a - b * b. Return the
 * length of r (0 if a is a square). */
int
msqrt(MINT *a, MINT *b, MINT *r)
{
    MINT x = {0, NULL}, y = {0, NULL}, q = {0, NULL}, rem = {0, NULL};
    short two = 2;
    MINT mtwo = {1, NULL};
    int n = mlen(a);
    mtwo.val = &two;
    if (a->len <= 0) {
        mset(b, xalloc(1, "msqrt"), 0, 0);
        move(a, r);
        return r->len;
    }
    /* Newton's method from a value that is not less than the root. */
    {
        int top = (n * 15 + 1) / 2 + 1, nd = top / 15 + 1;
        short *d = xalloc(nd, "msqrt");
        memset(d, 0, nd * sizeof(short));
        d[top / 15] = (short)(1 << (top % 15));
        mset(&x, d, nd, 0);
    }
    for (;;) {
        mdiv(a, &x, &q, &rem);
        madd(&x, &q, &y);
        mdiv(&y, &mtwo, &y, &rem);
        if (mcmp(&y, &x) >= 0)
            break;
        move(&y, &x);
    }
    mult(&x, &x, &y);
    msub(a, &y, r);
    move(&x, b);
    FREE(x);
    FREE(y);
    FREE(q);
    FREE(rem);
    return r->len;
}

/* Return a new MINT with the value of the hexadecimal string s. A '-'
 * at the start makes the value negative. */
MINT *
xtom(char *s)
{
    MINT *a = itom(0);
    int neg = 0, nd, i, bit = 0;
    size_t len;
    short *d;
    while (*s == ' ' || *s == '\t')
        s++;
    if (*s == '-') {
        neg = 1;
        s++;
    }
    len = strspn(s, "0123456789abcdefABCDEF");
    nd = (int)(len * 4 / 15) + 1;
    d = xalloc(nd, "xtom");
    memset(d, 0, nd * sizeof(short));
    for (i = (int)len - 1; i >= 0; i--, bit += 4) {
        int c = s[i], v = c <= '9' ? c - '0' : (c | 0x20) - 'a' + 10, k;
        for (k = 0; k < 4; k++)
            if (v >> k & 1)
                d[(bit + k) / 15] |= (short)(1 << ((bit + k) % 15));
    }
    mset(a, d, nd, neg);
    return a;
}

/* Return a new string (from malloc) with a in hexadecimal. */
char *
mtox(MINT *a)
{
    int n = mlen(a), nbits = n * 15, ndig = (nbits + 3) / 4, i, k = 0;
    char *s = malloc(ndig + 3);
    if (!s) {
        fprintf(stderr, "mp: no memory in mtox\n");
        abort();
    }
    if (n == 0) {
        strcpy(s, "0");
        return s;
    }
    if (a->len < 0)
        s[k++] = '-';
    for (i = ndig - 1; i >= 0; i--) {
        int v = 0, j;
        for (j = 3; j >= 0; j--) {
            int bit = i * 4 + j;
            v <<= 1;
            if (bit < nbits)
                v |= (a->val[bit / 15] >> (bit % 15)) & 1;
        }
        if (v || k > (a->len < 0) || i == 0)
            s[k++] = "0123456789abcdef"[v];
    }
    s[k] = 0;
    return s;
}
