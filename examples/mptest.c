/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Checks libmp, the 4.3BSD multiple-precision integer library: the
 * arithmetic, the conversions and the input and output. Prints one line
 * per failure and a summary.
 */
#include <mp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int failures, checks;
#define CHECK(c)                                                                                   \
    do {                                                                                           \
        ++checks;                                                                                  \
        if (!(c)) {                                                                                \
            ++failures;                                                                            \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                            \
        }                                                                                          \
    } while (0)

/* Return 1 if a in hexadecimal is the string s. */
static int
hexis(MINT *a, const char *s)
{
    char *t = mtox(a);
    int ok = !strcmp(t, s);
    if (!ok)
        printf("  got %s, not %s\n", t, s);
    free(t);
    return ok;
}

/* Return 1 if m_out writes a in the base as the line s. */
static int
outis(MINT *a, int base, const char *s)
{
    char buf[200];
    FILE *f = tmpfile();
    int ok;
    if (!f)
        return 0;
    m_out(a, base, f);
    rewind(f);
    ok = fgets(buf, sizeof buf, f) && !strncmp(buf, s, strlen(s)) && buf[strlen(s)] == '\n';
    fclose(f);
    if (!ok)
        printf("  got %s, not %s\n", buf, s);
    return ok;
}

/* Run the checks. Return the number of failures. */
int
main(void)
{
    MINT *a = xtom("123456789abcdef0123456789abcdef"), *b = xtom("-fedcba987654321");
    MINT *c = itom(0), *q = itom(0), *r = itom(0), *x, *y;
    short sr;
    FILE *f;

    mult(a, b, c);
    CHECK(hexis(c, "-121fa00ad77d7422358d29092d964322236d88fe5618cf"));
    madd(a, b, c);
    CHECK(hexis(c, "123456789abcdeef13579be02468ace"));
    msub(b, a, c);
    CHECK(hexis(c, "-123456789abcdef1111111111111110"));
    mdiv(a, b, q, r);
    CHECK(hexis(q, "-1249249249249237") && hexis(r, "fd8fd8fd8fd8fd8"));
    CHECK(outis(a, 10, "1512366075204170929049582354406559215"));
    CHECK(outis(b, 8, "-77556272460731241441"));
    x = itom(240);
    y = itom(46);
    gcd(x, y, c);
    CHECK(outis(c, 10, "2"));
    mfree(x);
    mfree(y);
    x = itom(17);
    y = itom(3120);
    invert(x, y, c);
    CHECK(outis(c, 10, "2753"));
    mfree(x);
    mfree(y);
    x = itom(3);
    rpow(x, 100, c);
    CHECK(outis(c, 10, "515377520732011331036461129765621272702107522001"));
    mfree(x);
    CHECK(msqrt(a, q, r) != 0);
    CHECK(outis(q, 10, "1229782938247303433") && outis(r, 10, "163971058432973726"));
    sdiv(a, -1000, q, &sr);
    CHECK(outis(q, 10, "-1512366075204170929049582354406559") && sr == 215);
    CHECK(mcmp(a, b) == 1 && mcmp(b, a) == -1 && mcmp(a, a) == 0);
    move(b, c);
    CHECK(mcmp(b, c) == 0 && c->val != b->val);
    x = itom(-2147483647 - 1);
    CHECK(hexis(x, "-80000000"));
    mfree(x);
    x = itom(0);
    CHECK(x->len == 0 && hexis(x, "0"));
    f = tmpfile();
    CHECK(f != NULL);
    if (f) {
        fputs("  -98765432109876543210 777 z", f);
        rewind(f);
        CHECK(m_in(c, 10, f) == 0 && outis(c, 10, "-98765432109876543210"));
        CHECK(m_in(c, 8, f) == 0 && outis(c, 10, "511"));
        CHECK(m_in(c, 10, f) == EOF);
        fclose(f);
    }
    mfree(x);
    mfree(a);
    mfree(b);
    mfree(c);
    mfree(q);
    mfree(r);
    printf("mptest: %d checks, %d failures\n", checks, failures);
    return failures;
}
