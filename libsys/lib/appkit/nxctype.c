/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Character types of the NeXTSTEP character set. The tables are in nxctypetab.c. */
#include <appkit/NXCType.h>

extern const char *const _NXAsciiTable[256];

/* Returns the type bits of c, or 0 if c is not a character. */
static int
type_of(unsigned c)
{
    return c < 256 ? _NX_CTypeTable_[c] : 0;
}

/* Returns not 0 if c is a letter or a digit. */
int
NXIsAlNum(unsigned c)
{
    return type_of(c) & (_U | _L | _N);
}

/* Returns not 0 if c is a letter. */
int
NXIsAlpha(unsigned c)
{
    return type_of(c) & (_U | _L);
}

/* Returns not 0 if c is a control character. */
int
NXIsCntrl(unsigned c)
{
    return type_of(c) & _C;
}

/* Returns not 0 if c is a decimal digit. */
int
NXIsDigit(unsigned c)
{
    return type_of(c) & _N;
}

/* Returns not 0 if c is printable and not a space. */
int
NXIsGraph(unsigned c)
{
    return type_of(c) & (_P | _U | _L | _N);
}

/* Returns not 0 if c is a lower case letter. */
int
NXIsLower(unsigned c)
{
    return type_of(c) & _L;
}

/* Returns not 0 if c is printable (a space is printable). */
int
NXIsPrint(unsigned c)
{
    return type_of(c) & (_P | _U | _L | _N | _B);
}

/* Returns not 0 if c is a punctuation character or a symbol. */
int
NXIsPunct(unsigned c)
{
    return type_of(c) & _P;
}

/* Returns not 0 if c is a space character. */
int
NXIsSpace(unsigned c)
{
    return type_of(c) & _S;
}

/* Returns not 0 if c is an upper case letter. */
int
NXIsUpper(unsigned c)
{
    return type_of(c) & _U;
}

/* Returns not 0 if c is a hexadecimal digit. */
int
NXIsXDigit(unsigned c)
{
    return type_of(c) & _X;
}

/* Returns not 0 if c is an ASCII character. */
int
NXIsAscii(unsigned c)
{
    return c < 128;
}

/* Returns the other case of c, without a check. */
int
_NXToLower(unsigned c)
{
    return c < 256 ? _NX_ULTable_[c] : (int)c;
}

/* Returns the other case of c, without a check. */
int
_NXToUpper(unsigned c)
{
    return c < 256 ? _NX_ULTable_[c] : (int)c;
}

/* Returns the lower case of c, or c. */
int
NXToLower(unsigned c)
{
    return NXIsUpper(c) ? _NXToLower(c) : (int)c;
}

/* Returns the upper case of c, or c. */
int
NXToUpper(unsigned c)
{
    return NXIsLower(c) ? _NXToUpper(c) : (int)c;
}

/* Returns the ASCII text of c, for example "AE" for the AE ligature. */
unsigned char *
NXToAscii(unsigned c)
{
    return (unsigned char *)(c < 256 ? _NXAsciiTable[c] : "");
}
