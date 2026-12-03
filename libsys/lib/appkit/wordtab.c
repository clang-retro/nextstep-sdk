/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The word tables of the Text object for English and for C, and the
 * functions that read and write word tables.
 *
 * English categories: 0 space, 1 newline, 2 letter or digit, 3 hyphen
 * or dash, 4 other symbol, 5 apostrophe. C categories: 0 space, 1
 * newline, 2 identifier character, 3 other symbol.
 */
#include <appkit/Text.h>
#include <appkit/errors.h>
#include <objc/error.h>
#include <stdlib.h>
#include <string.h>

/* A final transition: put back d characters, give the token t. */
#define F(d, t) {NULL, (d), (t)}
/* A transition to state s of table x (each state has n entries). */
#define G(x, n, s) {&(x)[(n) * (s)], 0, 0}

/* The category of each character, in nxctypetab.c (made by
 * tools/gen-nxctype.py). */
extern const unsigned char _NXEnglishCharCats[256], _NXCCharCats[256];

/* English word wrap: state 0 is the start, 1 a run of spaces, 2 a word.
 * A word ends after a hyphen. */
static const NXFSM english_break[] = {
    G(english_break, 6, 1),
    F(0, -1),
    G(english_break, 6, 2),
    G(english_break, 6, 2),
    G(english_break, 6, 2),
    G(english_break, 6, 2),

    G(english_break, 6, 1),
    F(-1, 1),
    F(-1, 1),
    F(-1, 1),
    F(-1, 1),
    F(-1, 1),

    F(-1, 0),
    F(-1, 0),
    G(english_break, 6, 2),
    F(0, 0),
    G(english_break, 6, 2),
    G(english_break, 6, 2),
};

/* English word wrap with no break after a hyphen. */
static const NXFSM english_nobreak[] = {
    G(english_nobreak, 6, 1),
    F(0, -1),
    G(english_nobreak, 6, 2),
    G(english_nobreak, 6, 2),
    G(english_nobreak, 6, 2),
    G(english_nobreak, 6, 2),

    G(english_nobreak, 6, 1),
    F(-1, 1),
    F(-1, 1),
    F(-1, 1),
    F(-1, 1),
    F(-1, 1),

    F(-1, 0),
    F(-1, 0),
    G(english_nobreak, 6, 2),
    G(english_nobreak, 6, 2),
    G(english_nobreak, 6, 2),
    G(english_nobreak, 6, 2),
};

/* English double click: state 2 is a word of letters and digits, 3 is
 * an apostrophe in a word ("don't"). A symbol is a word of its own. */
static const NXFSM english_click[] = {
    G(english_click, 6, 1),
    F(0, -1),
    G(english_click, 6, 2),
    F(0, 0),
    F(0, 0),
    F(0, 0),

    G(english_click, 6, 1),
    F(-1, 1),
    F(-1, 1),
    F(-1, 1),
    F(-1, 1),
    F(-1, 1),

    F(-1, 0),
    F(-1, 0),
    G(english_click, 6, 2),
    F(-1, 0),
    F(-1, 0),
    G(english_click, 6, 3),

    F(-2, 0),
    F(-2, 0),
    G(english_click, 6, 2),
    F(-2, 0),
    F(-2, 0),
    F(-2, 0),
};

/* C word wrap: a word is all the characters up to a space. */
static const NXFSM c_break[] = {
    G(c_break, 4, 1), F(0, -1), G(c_break, 4, 2), G(c_break, 4, 2),
    G(c_break, 4, 1), F(-1, 1), F(-1, 1),         F(-1, 1),
    F(-1, 0),         F(-1, 0), G(c_break, 4, 2), G(c_break, 4, 2),
};

/* C double click: an identifier, a run of spaces or one symbol. */
static const NXFSM c_click[] = {
    G(c_click, 4, 1), F(0, -1), G(c_click, 4, 2), F(0, 0),  G(c_click, 4, 1), F(-1, 1),
    F(-1, 1),         F(-1, 1), F(-1, 0),         F(-1, 0), G(c_click, 4, 2), F(-1, 0),
};

const unsigned char *const NXEnglishSmartLeftChars = (const unsigned char *)" \t\n([{\"'`";
const unsigned char *const NXEnglishSmartRightChars = (const unsigned char *)" \t\n.,;:!?)]}\"'";
const unsigned char *const NXEnglishCharCatTable = _NXEnglishCharCats;
const NXFSM *const NXEnglishBreakTable = english_break;
const int NXEnglishBreakTableSize = sizeof(english_break) / sizeof(NXFSM);
const NXFSM *const NXEnglishNoBreakTable = english_nobreak;
const int NXEnglishNoBreakTableSize = sizeof(english_nobreak) / sizeof(NXFSM);
const NXFSM *const NXEnglishClickTable = english_click;
const int NXEnglishClickTableSize = sizeof(english_click) / sizeof(NXFSM);

const unsigned char *const NXCSmartLeftChars = (const unsigned char *)" \t\n([{";
const unsigned char *const NXCSmartRightChars = (const unsigned char *)" \t\n)]};,.";
const unsigned char *const NXCCharCatTable = _NXCCharCats;
const NXFSM *const NXCBreakTable = c_break;
const int NXCBreakTableSize = sizeof(c_break) / sizeof(NXFSM);
const NXFSM *const NXCClickTable = c_click;
const int NXCClickTableSize = sizeof(c_click) / sizeof(NXFSM);

/* The first bytes of a word table stream. */
static const char magic[4] = {'N', 'X', 'W', 'T'};

/* Write a 32-bit big-endian value. */
static void
put32(NXStream *st, long v)
{
    unsigned char b[4];

    b[0] = (unsigned char)(v >> 24);
    b[1] = (unsigned char)(v >> 16);
    b[2] = (unsigned char)(v >> 8);
    b[3] = (unsigned char)v;
    NXWrite(st, b, 4);
}

/* Write a string with its length. */
static void
put_chars(NXStream *st, const unsigned char *s)
{
    long n = s ? (long)strlen((const char *)s) : 0;

    put32(st, n);
    if (n)
        NXWrite(st, s, (int)n);
}

/* Write a state machine: the count, then for each entry the index of the
 * next entry (-1 for a final entry), the delta and the token. */
static void
put_fsm(NXStream *st, const NXFSM *t, int n)
{
    int i;

    put32(st, n);
    for (i = 0; i < n; i++) {
        put32(st, t[i].next ? (long)(t[i].next - t) : -1);
        put32(st, ((long)(unsigned short)t[i].delta << 16) | (unsigned short)t[i].token);
    }
}

/* Write the word tables. */
void
NXWriteWordTable(NXStream *st, const unsigned char *smartLeft, const unsigned char *smartRight,
                 const unsigned char *charClasses, const NXFSM *wrapBreaks, int wrapBreaksCount,
                 const NXFSM *clickBreaks, int clickBreaksCount, BOOL charWrap)
{
    unsigned char flags[4] = {1, 0, 0, 0};

    if (!st || !charClasses || !wrapBreaks || !clickBreaks)
        NX_RAISE(NX_wordTablesWrite, 0, 0);
    flags[1] = charWrap ? 1 : 0;
    NXWrite(st, magic, 4);
    NXWrite(st, flags, 4);
    put_chars(st, smartLeft);
    put_chars(st, smartRight);
    NXWrite(st, charClasses, 256);
    put_fsm(st, wrapBreaks, wrapBreaksCount);
    put_fsm(st, clickBreaks, clickBreaksCount);
}

/* Read n bytes, or raise NX_wordTablesRead. */
static void
get(NXStream *st, void *p, int n)
{
    if (NXRead(st, p, n) != n)
        NX_RAISE(NX_wordTablesRead, 0, 0);
}

/* Read a 32-bit big-endian value. */
static long
get32(NXStream *st)
{
    unsigned char b[4];

    get(st, b, 4);
    return (long)((unsigned long)b[0] << 24 | (unsigned long)b[1] << 16 | (unsigned long)b[2] << 8 |
                  b[3]);
}

/* Allocate n bytes in zone, or raise NX_wordTablesRead. */
static void *
alloc(NXZone *zone, long n)
{
    void *p = NXZoneMalloc(zone, n > 0 ? n : 1);

    if (!p)
        NX_RAISE(NX_wordTablesRead, 0, 0);
    return p;
}

/* Read a string with its length. */
static unsigned char *
get_chars(NXZone *zone, NXStream *st)
{
    long n = get32(st);
    unsigned char *s;

    if (n < 0 || n > 256)
        NX_RAISE(NX_wordTablesRead, 0, 0);
    s = alloc(zone, n + 1);
    get(st, s, (int)n);
    s[n] = '\0';
    return s;
}

/* Read a state machine. */
static NXFSM *
get_fsm(NXZone *zone, NXStream *st, int *count)
{
    long n = get32(st), i;
    NXFSM *t;

    if (n <= 0 || n > 65536)
        NX_RAISE(NX_wordTablesRead, 0, 0);
    t = alloc(zone, n * (long)sizeof(NXFSM));
    for (i = 0; i < n; i++) {
        long next = get32(st), dt = get32(st);
        if (next < -1 || next >= n)
            NX_RAISE(NX_wordTablesRead, 0, 0);
        t[i].next = next < 0 ? NULL : &t[next];
        t[i].delta = (short)(dt >> 16);
        t[i].token = (short)dt;
    }
    *count = (int)n;
    return t;
}

/* Read the word tables. */
void
NXReadWordTable(NXZone *zone, NXStream *st, unsigned char **smartLeft, unsigned char **smartRight,
                unsigned char **charClasses, NXFSM **wrapBreaks, int *wrapBreaksCount,
                NXFSM **clickBreaks, int *clickBreaksCount, BOOL *charWrap)
{
    char head[4];
    unsigned char flags[4];

    if (!st)
        NX_RAISE(NX_wordTablesRead, 0, 0);
    if (!zone)
        zone = NXDefaultMallocZone();
    get(st, head, 4);
    get(st, flags, 4);
    if (memcmp(head, magic, 4) != 0 || flags[0] != 1)
        NX_RAISE(NX_wordTablesRead, 0, 0);
    *smartLeft = get_chars(zone, st);
    *smartRight = get_chars(zone, st);
    *charClasses = alloc(zone, 256);
    get(st, *charClasses, 256);
    *wrapBreaks = get_fsm(zone, st, wrapBreaksCount);
    *clickBreaks = get_fsm(zone, st, clickBreaksCount);
    *charWrap = flags[1] != 0;
}
