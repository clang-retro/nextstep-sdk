/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Character sets: a bitmap of the 65536 Unicode characters (8192 bytes).
 * The predefined sets are complete for ASCII and Latin-1. For the other
 * characters they have the main ranges (Latin Extended-A, Greek,
 * Cyrillic, Hebrew, Arabic, the CJK ideographs, kana and Hangul), not
 * the full Unicode tables.
 */
#import "NSPrivate.h"
#include <stdlib.h>
#include <string.h>

#define BITMAP_BYTES 8192

@interface _NSBitmapCharSet : NSMutableCharacterSet {
  @public
    unsigned char *bits;
}
@end

/* Set or clear the characters from lo to hi in bits. */
static void
set_range(unsigned char *bits, unsigned lo, unsigned hi, int on)
{
    unsigned c;
    for (c = lo; c <= hi && c < 0x10000; c++) {
        if (on)
            bits[c >> 3] |= (unsigned char)(1 << (c & 7));
        else
            bits[c >> 3] &= (unsigned char)~(1 << (c & 7));
    }
}

/* The kinds of predefined sets. */
enum {
    CS_CONTROL,
    CS_WHITE,
    CS_WHITE_NL,
    CS_DIGIT,
    CS_LETTER,
    CS_LOWER,
    CS_UPPER,
    CS_NONBASE,
    CS_ALNUM,
    CS_DECOMPOSABLE,
    CS_ILLEGAL,
    CS_COUNT
};

/* Fill bits with the predefined set kind. */
static void
fill_set(unsigned char *bits, int kind)
{
    unsigned c;
    switch (kind) {
    case CS_CONTROL:
        set_range(bits, 0, 0x1f, 1);
        set_range(bits, 0x7f, 0x9f, 1);
        break;
    case CS_WHITE_NL:
        set_range(bits, 0x0a, 0x0d, 1);
        set_range(bits, 0x85, 0x85, 1);
        set_range(bits, 0x2028, 0x2029, 1);
        /* FALLTHROUGH */
    case CS_WHITE:
        set_range(bits, ' ', ' ', 1);
        set_range(bits, '\t', '\t', 1);
        set_range(bits, 0xa0, 0xa0, 1);
        set_range(bits, 0x2000, 0x200b, 1);
        set_range(bits, 0x3000, 0x3000, 1);
        break;
    case CS_DIGIT:
        set_range(bits, '0', '9', 1);
        set_range(bits, 0x660, 0x669, 1);
        set_range(bits, 0x6f0, 0x6f9, 1);
        set_range(bits, 0x966, 0x96f, 1);
        set_range(bits, 0xff10, 0xff19, 1);
        break;
    case CS_LOWER:
        set_range(bits, 'a', 'z', 1);
        set_range(bits, 0xdf, 0xf6, 1);
        set_range(bits, 0xf8, 0xff, 1);
        for (c = 0x101; c <= 0x17f; c += 2)
            set_range(bits, c, c, 1);
        set_range(bits, 0x3b1, 0x3c9, 1);
        set_range(bits, 0x430, 0x45f, 1);
        set_range(bits, 0xff41, 0xff5a, 1);
        break;
    case CS_UPPER:
        set_range(bits, 'A', 'Z', 1);
        set_range(bits, 0xc0, 0xd6, 1);
        set_range(bits, 0xd8, 0xde, 1);
        for (c = 0x100; c <= 0x17e; c += 2)
            set_range(bits, c, c, 1);
        set_range(bits, 0x391, 0x3a9, 1);
        set_range(bits, 0x400, 0x42f, 1);
        set_range(bits, 0xff21, 0xff3a, 1);
        break;
    case CS_NONBASE:
        set_range(bits, 0x300, 0x36f, 1);
        set_range(bits, 0x483, 0x489, 1);
        set_range(bits, 0x591, 0x5c7, 1);
        set_range(bits, 0x64b, 0x65e, 1);
        set_range(bits, 0x20d0, 0x20ff, 1);
        set_range(bits, 0x3099, 0x309a, 1);
        set_range(bits, 0xfe20, 0xfe2f, 1);
        break;
    case CS_ALNUM:
        fill_set(bits, CS_DIGIT);
        /* FALLTHROUGH */
    case CS_LETTER:
        fill_set(bits, CS_LOWER);
        fill_set(bits, CS_UPPER);
        fill_set(bits, CS_NONBASE);
        set_range(bits, 0xaa, 0xaa, 1);
        set_range(bits, 0xb5, 0xb5, 1);
        set_range(bits, 0xba, 0xba, 1);
        set_range(bits, 0x5d0, 0x5ea, 1);
        set_range(bits, 0x621, 0x64a, 1);
        set_range(bits, 0x3041, 0x30ff, 1);
        set_range(bits, 0x4e00, 0x9fff, 1);
        set_range(bits, 0xac00, 0xd7a3, 1);
        break;
    case CS_DECOMPOSABLE:
        set_range(bits, 0xc0, 0xff, 1);
        for (c = 0xc6; c <= 0xfe; c++)
            if (c == 0xc6 || c == 0xd0 || c == 0xd7 || c == 0xd8 || c == 0xde || c == 0xdf ||
                c == 0xe6 || c == 0xf0 || c == 0xf7 || c == 0xf8 || c == 0xfe)
                set_range(bits, c, c, 0);
        set_range(bits, 0x100, 0x130, 1);
        set_range(bits, 0x134, 0x137, 1);
        set_range(bits, 0x139, 0x13e, 1);
        set_range(bits, 0x143, 0x148, 1);
        set_range(bits, 0x14c, 0x151, 1);
        set_range(bits, 0x154, 0x165, 1);
        set_range(bits, 0x168, 0x17e, 1);
        break;
    case CS_ILLEGAL:
        set_range(bits, 0xfffe, 0xffff, 1);
        break;
    }
}

/* Return the predefined set kind (made once). */
static NSCharacterSet *
predefined(int kind)
{
    static _NSBitmapCharSet *sets[CS_COUNT];
    if (!sets[kind]) {
        sets[kind] = [[_NSBitmapCharSet alloc] init];
        fill_set(sets[kind]->bits, kind);
    }
    return sets[kind];
}

@implementation NSCharacterSet

/* Allocate a _NSBitmapCharSet for NSCharacterSet. */
+ allocWithZone:(NSZone *)zone
{
    if (self == [NSCharacterSet class] || self == [NSMutableCharacterSet class])
        return (id)NSAllocateObject([_NSBitmapCharSet class], 0, zone);
    return (id)NSAllocateObject(self, 0, zone);
}

/* Return the control characters. */
+ (NSCharacterSet *)controlCharacterSet
{
    return predefined(CS_CONTROL);
}

/* Return the space characters (not the new lines). */
+ (NSCharacterSet *)whitespaceCharacterSet
{
    return predefined(CS_WHITE);
}

/* Return the space and new line characters. */
+ (NSCharacterSet *)whitespaceAndNewlineCharacterSet
{
    return predefined(CS_WHITE_NL);
}

/* Return the decimal digits. */
+ (NSCharacterSet *)decimalDigitCharacterSet
{
    return predefined(CS_DIGIT);
}

/* Return the letters and the combining marks. */
+ (NSCharacterSet *)letterCharacterSet
{
    return predefined(CS_LETTER);
}

/* Return the lowercase letters. */
+ (NSCharacterSet *)lowercaseLetterCharacterSet
{
    return predefined(CS_LOWER);
}

/* Return the uppercase letters. */
+ (NSCharacterSet *)uppercaseLetterCharacterSet
{
    return predefined(CS_UPPER);
}

/* Return the combining marks. */
+ (NSCharacterSet *)nonBaseCharacterSet
{
    return predefined(CS_NONBASE);
}

/* Return the letters and the digits. */
+ (NSCharacterSet *)alphanumericCharacterSet
{
    return predefined(CS_ALNUM);
}

/* Return the characters that have a decomposition. */
+ (NSCharacterSet *)decomposableCharacterSet
{
    return predefined(CS_DECOMPOSABLE);
}

/* Return the characters that are not Unicode characters. */
+ (NSCharacterSet *)illegalCharacterSet
{
    return predefined(CS_ILLEGAL);
}

/* Return a new set with the characters in aRange. */
+ (NSCharacterSet *)characterSetWithRange:(NSRange)aRange
{
    _NSBitmapCharSet *s = [[[_NSBitmapCharSet alloc] init] autorelease];
    if (aRange.length)
        set_range(s->bits, aRange.location, NSMaxRange(aRange) - 1, 1);
    return s;
}

/* Return a new set with the characters of aString. */
+ (NSCharacterSet *)characterSetWithCharactersInString:(NSString *)aString
{
    NSMutableCharacterSet *s = [[[_NSBitmapCharSet alloc] init] autorelease];
    [s addCharactersInString:aString];
    return s;
}

/* Return a new set from a bitmap of 8192 bytes. */
+ (NSCharacterSet *)characterSetWithBitmapRepresentation:(NSData *)data
{
    _NSBitmapCharSet *s = [[[_NSBitmapCharSet alloc] init] autorelease];
    unsigned n = [data length];
    memcpy(s->bits, [data bytes], n < BITMAP_BYTES ? n : BITMAP_BYTES);
    return s;
}

/* Subclasses implement it. */
- (BOOL)characterIsMember:(unichar)aCharacter
{
    (void)aCharacter;
    _NSRaise(NSInvalidArgumentException, "%s must implement characterIsMember:", isa->name);
}

/* Return the set as a bitmap of 8192 bytes: character c is bit c % 8
 * of byte c / 8. */
- (NSData *)bitmapRepresentation
{
    unsigned char *b = calloc(BITMAP_BYTES, 1);
    unsigned c;
    for (c = 0; c < 0x10000; c++)
        if ([self characterIsMember:(unichar)c])
            b[c >> 3] |= (unsigned char)(1 << (c & 7));
    return [NSData dataWithBytesNoCopy:b length:BITMAP_BYTES];
}

/* Return a new set with the characters that are not in this set. */
- (NSCharacterSet *)invertedSet
{
    NSMutableCharacterSet *s = [[self mutableCopy] autorelease];
    [s invert];
    return s;
}

/* Return an immutable copy. */
- copyWithZone:(NSZone *)zone
{
    return [self mutableCopyWithZone:zone];
}

/* Return a mutable copy. */
- mutableCopyWithZone:(NSZone *)zone
{
    _NSBitmapCharSet *s = [[_NSBitmapCharSet allocWithZone:zone] init];
    NSData *d = [self bitmapRepresentation];
    memcpy(s->bits, [d bytes], BITMAP_BYTES);
    return s;
}

@end

@implementation NSMutableCharacterSet

/* Subclasses implement it. */
- (void)addCharactersInRange:(NSRange)aRange
{
    (void)aRange;
    _NSRaise(NSInvalidArgumentException, "%s must implement addCharactersInRange:", isa->name);
}

/* Subclasses implement it. */
- (void)removeCharactersInRange:(NSRange)aRange
{
    (void)aRange;
    _NSRaise(NSInvalidArgumentException, "%s must implement removeCharactersInRange:", isa->name);
}

/* Add the characters of aString. */
- (void)addCharactersInString:(NSString *)aString
{
    unsigned i, n = [aString length];
    for (i = 0; i < n; i++)
        [self addCharactersInRange:NSMakeRangeLocal([aString characterAtIndex:i], 1)];
}

/* Remove the characters of aString. */
- (void)removeCharactersInString:(NSString *)aString
{
    unsigned i, n = [aString length];
    for (i = 0; i < n; i++)
        [self removeCharactersInRange:NSMakeRangeLocal([aString characterAtIndex:i], 1)];
}

/* Add the characters of otherSet. */
- (void)formUnionWithCharacterSet:(NSCharacterSet *)otherSet
{
    unsigned c;
    for (c = 0; c < 0x10000; c++)
        if ([otherSet characterIsMember:(unichar)c])
            [self addCharactersInRange:NSMakeRangeLocal(c, 1)];
}

/* Keep only the characters that are also in otherSet. */
- (void)formIntersectionWithCharacterSet:(NSCharacterSet *)otherSet
{
    unsigned c;
    for (c = 0; c < 0x10000; c++)
        if (![otherSet characterIsMember:(unichar)c])
            [self removeCharactersInRange:NSMakeRangeLocal(c, 1)];
}

/* Subclasses implement it. */
- (void)invert
{
    _NSRaise(NSInvalidArgumentException, "%s must implement invert", isa->name);
}

@end

@implementation _NSBitmapCharSet

/* Initialize an empty set. */
- init
{
    bits = calloc(BITMAP_BYTES, 1);
    return self;
}

/* Free the bitmap. */
- (void)dealloc
{
    free(bits);
    [super dealloc];
}

/* Return YES if aCharacter is in the set. */
- (BOOL)characterIsMember:(unichar)aCharacter
{
    return (bits[aCharacter >> 3] >> (aCharacter & 7)) & 1;
}

/* Return a copy of the bitmap. */
- (NSData *)bitmapRepresentation
{
    return [NSData dataWithBytes:bits length:BITMAP_BYTES];
}

/* Add the characters in aRange. */
- (void)addCharactersInRange:(NSRange)aRange
{
    if (aRange.length)
        set_range(bits, aRange.location, NSMaxRange(aRange) - 1, 1);
}

/* Remove the characters in aRange. */
- (void)removeCharactersInRange:(NSRange)aRange
{
    if (aRange.length)
        set_range(bits, aRange.location, NSMaxRange(aRange) - 1, 0);
}

/* Add the characters of otherSet. */
- (void)formUnionWithCharacterSet:(NSCharacterSet *)otherSet
{
    NSData *d = [otherSet bitmapRepresentation];
    const unsigned char *o = [d bytes];
    unsigned i;
    for (i = 0; i < BITMAP_BYTES; i++)
        bits[i] |= o[i];
}

/* Keep only the characters that are also in otherSet. */
- (void)formIntersectionWithCharacterSet:(NSCharacterSet *)otherSet
{
    NSData *d = [otherSet bitmapRepresentation];
    const unsigned char *o = [d bytes];
    unsigned i;
    for (i = 0; i < BITMAP_BYTES; i++)
        bits[i] &= o[i];
}

/* Change the set to the characters that are not in it. */
- (void)invert
{
    unsigned i;
    for (i = 0; i < BITMAP_BYTES; i++)
        bits[i] = (unsigned char)~bits[i];
}

@end
