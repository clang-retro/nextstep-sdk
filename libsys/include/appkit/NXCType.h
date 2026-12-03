/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Character types and case conversion for the NeXTSTEP character set.
 * The characters 128 to 253 are the NeXTSTEP accented letters and
 * symbols.
 */
#ifndef _NXCTYPE_H
#define _NXCTYPE_H

/* The type bits of _NX_CTypeTable_. */
#define _U 01   /* upper case */
#define _L 02   /* lower case */
#define _N 04   /* digit */
#define _S 010  /* space */
#define _P 020  /* punctuation */
#define _C 040  /* control */
#define _X 0100 /* hexadecimal digit */
#define _B 0200 /* blank */

#ifdef __cplusplus
extern "C" {
#endif

extern int NXIsAlNum(unsigned c);
extern int NXIsAlpha(unsigned c);
extern int NXIsCntrl(unsigned c);
extern int NXIsDigit(unsigned c);
extern int NXIsGraph(unsigned c);
extern int NXIsLower(unsigned c);
extern int NXIsPrint(unsigned c);
extern int NXIsPunct(unsigned c);
extern int NXIsSpace(unsigned c);
extern int NXIsUpper(unsigned c);
extern int NXIsXDigit(unsigned c);
extern int NXIsAscii(unsigned c);

/* Change the case. The functions without an underscore examine the case first. */
extern int _NXToLower(unsigned c);
extern int _NXToUpper(unsigned c);
extern int NXToLower(unsigned c);
extern int NXToUpper(unsigned c);

/* Return the ASCII text of a character, for example "e" for e-acute. */
extern unsigned char *NXToAscii(unsigned c);

extern unsigned char _NX_CTypeTable_[];
extern unsigned char _NX_ULTable_[];

#ifdef __cplusplus
}
#endif

#endif /* _NXCTYPE_H */
