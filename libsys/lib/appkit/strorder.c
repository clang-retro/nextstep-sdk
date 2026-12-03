/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* String order with a table of character ranks. */
#include <appkit/Text.h>

/* The default table, in nxctypetab.c (made by tools/gen-nxctype.py). */
extern NXStringOrderTable _NXDefaultOrderTable;

/* The default string order table. */
NXStringOrderTable *
NXDefaultStringOrderTable(void)
{
    return &_NXDefaultOrderTable;
}

/* Compare two strings with one row of ranks. Return -1, 0 or 1. */
static int
compare(const unsigned char *a, const unsigned char *b, int length, const unsigned char *rank)
{
    int i;

    for (i = 0; length < 0 || i < length; i++) {
        unsigned ra, rb;
        if (a[i] == 0 || b[i] == 0) {
            if (a[i] == b[i])
                return 0;
            return a[i] == 0 ? -1 : 1;
        }
        ra = rank[a[i]];
        rb = rank[b[i]];
        if (ra != rb)
            return ra < rb ? -1 : 1;
    }
    return 0;
}

/* Compare at most length characters of s1 and s2: first the primary
 * ranks, then the secondary ranks. */
int
NXOrderStrings(const unsigned char *s1, const unsigned char *s2, BOOL caseSensitive, int length,
               NXStringOrderTable *table)
{
    int r;

    if (!table)
        table = &_NXDefaultOrderTable;
    if (!s1 || !s2)
        return s1 == s2 ? 0 : s1 ? 1 : -1;
    r = compare(s1, s2, length, caseSensitive ? table->primary : table->primaryCI);
    if (r == 0)
        r = compare(s1, s2, length, caseSensitive ? table->secondary : table->secondaryCI);
    return r;
}
