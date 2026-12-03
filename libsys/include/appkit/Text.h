/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The word tables, the character filters and the string order of the
 * Text object. The Text class comes in a later release of this SDK.
 */
#ifndef TEXT_H
#define TEXT_H

#include <appkit/graphics.h>
#include <objc/objc.h>
#include <objc/zone.h>
#include <streams/streams.h>

/*
 * One transition of a word state machine. A state is an array of
 * transitions, one for each character category. If next is NULL, the
 * state is final: delta (0 or negative) gives the characters to put
 * back, and token tells what the word is (< 0 a newline, 0 dark text,
 * > 0 white space).
 */
typedef struct _NXFSM {
    const struct _NXFSM *next;
    short delta;
    short token;
} NXFSM;

/* The characters that move the selection between text fields. */
#define NX_BACKSPACE 8
#define NX_CR 13
#define NX_DELETE ((unsigned short)0x7F)
#define NX_BTAB 25

#define NX_ILLEGAL 0
#define NX_RETURN ((unsigned short)0x10)
#define NX_TAB ((unsigned short)0x11)
#define NX_BACKTAB ((unsigned short)0x12)
#define NX_LEFT ((unsigned short)0x13)
#define NX_RIGHT ((unsigned short)0x14)
#define NX_UP ((unsigned short)0x15)
#define NX_DOWN ((unsigned short)0x16)

/* The paragraph alignments. */
#define NX_LEFTALIGNED 0
#define NX_RIGHTALIGNED 1
#define NX_CENTERED 2
#define NX_JUSTIFIED 3

/*
 * The word tables for English and for C. The smart tables are strings of
 * the characters that are equal to a space for smart cut and paste. The
 * category tables give the category (0 to n-1) of each of the 256
 * characters. The break tables find the words for line wrap. The click
 * tables find the word for a double click.
 */
extern const unsigned char *const NXEnglishSmartLeftChars;
extern const unsigned char *const NXEnglishSmartRightChars;
extern const unsigned char *const NXEnglishCharCatTable;
extern const NXFSM *const NXEnglishBreakTable;
extern const int NXEnglishBreakTableSize;
extern const NXFSM *const NXEnglishNoBreakTable;
extern const int NXEnglishNoBreakTableSize;
extern const NXFSM *const NXEnglishClickTable;
extern const int NXEnglishClickTableSize;

extern const unsigned char *const NXCSmartLeftChars;
extern const unsigned char *const NXCSmartRightChars;
extern const unsigned char *const NXCCharCatTable;
extern const NXFSM *const NXCBreakTable;
extern const int NXCBreakTableSize;
extern const NXFSM *const NXCClickTable;
extern const int NXCClickTableSize;

/* A character filter of a Text object. */
typedef unsigned short (*NXCharFilterFunc)(unsigned short charCode, int flags,
                                           unsigned short charSet);

/* The order of the 256 characters: the primary rank (the letter) and the
 * secondary rank (the accent and the case), with case (primary and
 * secondary) and with no case (primaryCI and secondaryCI). */
typedef struct {
    unsigned char primary[256];
    unsigned char secondary[256];
    unsigned char primaryCI[256];
    unsigned char secondaryCI[256];
} NXStringOrderTable;

#ifdef __cplusplus
extern "C" {
#endif

/* The filter of a text field: Return, Tab, Shift-Tab and the arrow keys
 * give the movement codes (NX_RETURN to NX_DOWN). Other control
 * characters and Command keys give 0. */
extern unsigned short NXFieldFilter(unsigned short theChar, int flags, unsigned short charSet);
/* The same as NXFieldFilter, but Return, Tab and Shift-Tab are text. */
extern unsigned short NXEditorFilter(unsigned short theChar, int flags, unsigned short charSet);

/* Write the word tables to a stream. Raises NX_wordTablesWrite if a
 * table is NULL. */
extern void NXWriteWordTable(NXStream *st, const unsigned char *smartLeft,
                             const unsigned char *smartRight, const unsigned char *charClasses,
                             const NXFSM *wrapBreaks, int wrapBreaksCount, const NXFSM *clickBreaks,
                             int clickBreaksCount, BOOL charWrap);
/* Read word tables that NXWriteWordTable wrote. The tables are in new
 * memory from zone. Raises NX_wordTablesRead if the data is not correct. */
extern void NXReadWordTable(NXZone *zone, NXStream *st, unsigned char **smartLeft,
                            unsigned char **smartRight, unsigned char **charClasses,
                            NXFSM **wrapBreaks, int *wrapBreaksCount, NXFSM **clickBreaks,
                            int *clickBreaksCount, BOOL *charWrap);

/* Compare at most length characters (-1: all) of two strings in the
 * order of table (NULL: the default table). Return -1, 0 or 1. */
extern int NXOrderStrings(const unsigned char *s1, const unsigned char *s2, BOOL caseSensitive,
                          int length, NXStringOrderTable *table);
/* The default order for the NeXTSTEP character set: an accented letter
 * comes just after its letter. */
extern NXStringOrderTable *NXDefaultStringOrderTable(void);

#ifdef __cplusplus
}
#endif

#endif /* TEXT_H */
