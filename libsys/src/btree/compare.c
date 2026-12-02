/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Key comparison functions for B-trees. */
#include <btree/protocols.h>
#include <ctype.h>
#include <string.h>

/* Compare two strings of at most n1 and n2 bytes. A null byte ends a
 * string. If fold is nonzero, ignore the case of letters. */
static int
cmp_strings(const unsigned char *a, unsigned n1, const unsigned char *b, unsigned n2, int fold)
{
    unsigned i = 0;
    for (;; i++) {
        int ca = i < n1 ? a[i] : 0, cb = i < n2 ? b[i] : 0;
        if (fold) {
            ca = tolower(ca);
            cb = tolower(cb);
        }
        if (ca != cb)
            return ca - cb;
        if (!ca)
            return 0;
    }
}

/* Compare two strings. */
IX_COMPARATOR(IXCompareStrings)
{
    (void)context;
    return cmp_strings(data1, length1, data2, length2, 0);
}

/* Compare two strings, and ignore the case of letters. */
IX_COMPARATOR(IXCompareMonocaseStrings)
{
    (void)context;
    return cmp_strings(data1, length1, data2, length2, 1);
}

/* Make the functions for one element type T: NAME compares the first
 * elements, and NAMEs compares the arrays. */
#define SCALAR(NAME, T)                                                     \
    IX_COMPARATOR(NAME)                                                     \
    {                                                                       \
        T a, b;                                                             \
        (void)context;                                                      \
        if (length1 < sizeof(T) || length2 < sizeof(T))                     \
            return (int)length1 - (int)length2;                             \
        memcpy(&a, data1, sizeof a);                                        \
        memcpy(&b, data2, sizeof b);                                        \
        return a < b ? -1 : a > b ? 1 : 0;                                  \
    }
#define ARRAY(NAME, T)                                                      \
    IX_COMPARATOR(NAME)                                                     \
    {                                                                       \
        unsigned n1 = length1 / sizeof(T), n2 = length2 / sizeof(T);        \
        (void)context;                                                      \
        for (unsigned i = 0; i < n1 && i < n2; i++) {                       \
            T a, b;                                                         \
            memcpy(&a, (const char *)data1 + i * sizeof(T), sizeof a);      \
            memcpy(&b, (const char *)data2 + i * sizeof(T), sizeof b);      \
            if (a != b)                                                     \
                return a < b ? -1 : 1;                                      \
        }                                                                   \
        return n1 < n2 ? -1 : n1 > n2 ? 1 : 0;                              \
    }

/* The comparators for numbers: SCALAR compares one value, ARRAY compares
 * arrays of values. */
ARRAY(IXCompareBytes, signed char)
ARRAY(IXCompareUnsignedBytes, unsigned char)
SCALAR(IXCompareShort, short)
ARRAY(IXCompareShorts, short)
SCALAR(IXCompareUnsignedShort, unsigned short)
ARRAY(IXCompareUnsignedShorts, unsigned short)
SCALAR(IXCompareLong, long)
ARRAY(IXCompareLongs, long)
SCALAR(IXCompareUnsignedLong, unsigned long)
ARRAY(IXCompareUnsignedLongs, unsigned long)
SCALAR(IXCompareFloat, float)
ARRAY(IXCompareFloats, float)
SCALAR(IXCompareDouble, double)
ARRAY(IXCompareDoubles, double)
