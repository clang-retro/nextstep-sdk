/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * NSScanner: read numbers and strings from a string. Each scan method
 * first skips the characters in the skip set. When a scan fails, the
 * scan location does not change.
 */
#import "NSPrivate.h"

#include <limits.h>
#include <stdlib.h>

@interface _NSScanner : NSScanner {
    NSString *string;
    unichar *chars;
    unsigned len;
    unsigned pos;
    NSCharacterSet *skip;
    BOOL caseSensitive;
}
@end

@implementation NSScanner

/* Return a new instance of the concrete scanner class. */
+ allocWithZone:(NSZone *)zone
{
    if (self == [NSScanner class])
        return (id)NSAllocateObject([_NSScanner class], 0, zone);
    return (id)NSAllocateObject(self, 0, zone);
}

/* Return an autoreleased scanner for string. */
+ scannerWithString:(NSString *)aString
{
    return [[[self alloc] initWithString:aString] autorelease];
}

/* Return the string that the scanner reads. Subclasses override this. */
- (NSString *)string
{
    _NSRaise(NSInvalidArgumentException, "%s must implement string", isa->name);
}

/* Set the index of the next character to read. Subclasses override
 * this. */
- (void)setScanLocation:(unsigned)p
{
    _NSRaise(NSInvalidArgumentException, "%s must implement setScanLocation:", isa->name);
}

/* Return the index of the next character to read. Subclasses override
 * this. */
- (unsigned)scanLocation
{
    _NSRaise(NSInvalidArgumentException, "%s must implement scanLocation", isa->name);
}

/* Set the characters that the scan methods skip. Subclasses override
 * this. */
- (void)setCharactersToBeSkipped:(NSCharacterSet *)set
{
    _NSRaise(NSInvalidArgumentException, "%s must implement setCharactersToBeSkipped:", isa->name);
}

/* Set whether string scans compare case. Subclasses override this. */
- (void)setCaseSensitive:(BOOL)flag
{
    _NSRaise(NSInvalidArgumentException, "%s must implement setCaseSensitive:", isa->name);
}

/* Return the characters that the scan methods skip. Subclasses override
 * this. */
- (NSCharacterSet *)charactersToBeSkipped
{
    _NSRaise(NSInvalidArgumentException, "%s must implement charactersToBeSkipped", isa->name);
}

/* Return whether string scans compare case. Subclasses override this. */
- (BOOL)caseSensitive
{
    _NSRaise(NSInvalidArgumentException, "%s must implement caseSensitive", isa->name);
}

/* Return a copy of the scanner with the same string, location and
 * settings. */
- copyWithZone:(NSZone *)zone
{
    NSScanner *s = [[NSScanner allocWithZone:zone] initWithString:[self string]];
    [s setScanLocation:[self scanLocation]];
    [s setCharactersToBeSkipped:[self charactersToBeSkipped]];
    [s setCaseSensitive:[self caseSensitive]];
    return s;
}

/* Initialize the scanner. Subclasses override this. */
- initWithString:(NSString *)aString
{
    return [super init];
}

@end

@implementation _NSScanner

/* Initialize the scanner to read aString from index 0. By default the
 * scanner skips white space and new lines, and ignores case. */
- initWithString:(NSString *)aString
{
    self = [super initWithString:aString];
    string = [aString copyWithZone:NULL];
    len = [string length];
    chars = malloc((len ? len : 1) * sizeof(unichar));
    [string getCharacters:chars range:NSMakeRangeLocal(0, len)];
    skip = [[NSCharacterSet whitespaceAndNewlineCharacterSet] retain];
    caseSensitive = NO;
    return self;
}

/* Release the string, the characters and the skip set. */
- (void)dealloc
{
    [string release];
    [skip release];
    free(chars);
    [super dealloc];
}

/* Return the string that the scanner reads. */
- (NSString *)string
{
    return string;
}

/* Set the index of the next character to read. */
- (void)setScanLocation:(unsigned)p
{
    if (p > len)
        _NSRaise(NSRangeException, "-[NSScanner setScanLocation:]: index %u out of bounds", p);
    pos = p;
}

/* Return the index of the next character to read. */
- (unsigned)scanLocation
{
    return pos;
}

/* Set the characters that the scan methods skip (nil skips none). */
- (void)setCharactersToBeSkipped:(NSCharacterSet *)set
{
    [set retain];
    [skip release];
    skip = set;
}

/* Return the characters that the scan methods skip. */
- (NSCharacterSet *)charactersToBeSkipped
{
    return skip;
}

/* Set whether string scans compare case. */
- (void)setCaseSensitive:(BOOL)flag
{
    caseSensitive = flag;
}

/* Return whether string scans compare case. */
- (BOOL)caseSensitive
{
    return caseSensitive;
}

/* Return the index of the first character at or after pos that is not
 * in the skip set. */
static unsigned
skip_from(_NSScanner *s, unsigned p)
{
    if (s->skip)
        while (p < s->len && [s->skip characterIsMember:s->chars[p]])
            p++;
    return p;
}

/* Return YES if only skipped characters remain. */
- (BOOL)isAtEnd
{
    return skip_from(self, pos) >= len;
}

/* Read an optional sign and decimal digits into *value. On overflow,
 * *value is the largest or smallest value. */
- (BOOL)scanLongLong:(long long *)value
{
    unsigned p = skip_from(self, pos);
    int neg = 0, overflow = 0;
    unsigned long long v = 0, limit;
    if (p < len && (chars[p] == '-' || chars[p] == '+'))
        neg = chars[p++] == '-';
    if (p >= len || chars[p] < '0' || chars[p] > '9')
        return NO;
    limit = neg ? (unsigned long long)LLONG_MAX + 1 : (unsigned long long)LLONG_MAX;
    while (p < len && chars[p] >= '0' && chars[p] <= '9') {
        unsigned d = chars[p++] - '0';
        if (v > (limit - d) / 10)
            overflow = 1;
        else
            v = v * 10 + d;
    }
    if (value) {
        if (overflow)
            *value = neg ? LLONG_MIN : LLONG_MAX;
        else
            *value = neg ? (long long)(0 - v) : (long long)v;
    }
    pos = p;
    return YES;
}

/* Read an optional sign and decimal digits into *value. On overflow,
 * *value is INT_MAX or INT_MIN. */
- (BOOL)scanInt:(int *)value
{
    long long v;
    if (![self scanLongLong:&v])
        return NO;
    if (value)
        *value = v > INT_MAX ? INT_MAX : v < INT_MIN ? INT_MIN : (int)v;
    return YES;
}

/* Read a decimal floating point number with an optional exponent into
 * *value. */
- (BOOL)scanDouble:(double *)value
{
    unsigned p = skip_from(self, pos), start, digits = 0;
    char buf[128];
    unsigned i;
    start = p;
    if (p < len && (chars[p] == '-' || chars[p] == '+'))
        p++;
    while (p < len && chars[p] >= '0' && chars[p] <= '9')
        p++, digits++;
    if (p < len && chars[p] == '.') {
        p++;
        while (p < len && chars[p] >= '0' && chars[p] <= '9')
            p++, digits++;
    }
    if (digits == 0)
        return NO;
    if (p < len && (chars[p] == 'e' || chars[p] == 'E')) {
        unsigned q = p + 1;
        if (q < len && (chars[q] == '-' || chars[q] == '+'))
            q++;
        if (q < len && chars[q] >= '0' && chars[q] <= '9') {
            while (q < len && chars[q] >= '0' && chars[q] <= '9')
                q++;
            p = q;
        }
    }
    if (value) {
        for (i = 0; i < p - start && i < sizeof(buf) - 1; i++)
            buf[i] = (char)chars[start + i];
        buf[i] = 0;
        *value = strtod(buf, NULL);
    }
    pos = p;
    return YES;
}

/* Read a decimal floating point number into *value. */
- (BOOL)scanFloat:(float *)value
{
    double d;
    if (![self scanDouble:&d])
        return NO;
    if (value)
        *value = (float)d;
    return YES;
}

/* Return YES if the characters at p match aString. */
static BOOL
match_at(_NSScanner *s, unsigned p, NSString *aString)
{
    unsigned n = [aString length], i;
    if (n == 0 || p + n > s->len)
        return NO;
    for (i = 0; i < n; i++) {
        unichar a = s->chars[p + i], b = [aString characterAtIndex:i];
        if (a == b)
            continue;
        if (s->caseSensitive)
            return NO;
        if (a < 0x80 && b < 0x80 && a >= 'A' && a <= 'Z')
            a += 'a' - 'A';
        if (a < 0x80 && b < 0x80 && b >= 'A' && b <= 'Z')
            b += 'a' - 'A';
        if (a != b)
            return NO;
    }
    return YES;
}

/* Read aString if it is next. Put the characters read in *value. */
- (BOOL)scanString:(NSString *)aString intoString:(NSString **)value
{
    unsigned p = skip_from(self, pos), n = [aString length];
    if (!match_at(self, p, aString))
        return NO;
    if (value)
        *value = _NSStringWithChars(chars + p, n);
    pos = p + n;
    return YES;
}

/* Read the characters that are in set. Put them in *value. */
- (BOOL)scanCharactersFromSet:(NSCharacterSet *)set intoString:(NSString **)value
{
    unsigned p = skip_from(self, pos), start = p;
    while (p < len && [set characterIsMember:chars[p]])
        p++;
    if (p == start)
        return NO;
    if (value)
        *value = _NSStringWithChars(chars + start, p - start);
    pos = p;
    return YES;
}

/* Read the characters up to aString or to the end. Put them in
 * *value. */
- (BOOL)scanUpToString:(NSString *)aString intoString:(NSString **)value
{
    unsigned p = skip_from(self, pos), start = p;
    while (p < len && !match_at(self, p, aString))
        p++;
    if (p == start)
        return NO;
    if (value)
        *value = _NSStringWithChars(chars + start, p - start);
    pos = p;
    return YES;
}

/* Read the characters up to a character in set or to the end. Put them
 * in *value. */
- (BOOL)scanUpToCharactersFromSet:(NSCharacterSet *)set intoString:(NSString **)value
{
    unsigned p = skip_from(self, pos), start = p;
    while (p < len && ![set characterIsMember:chars[p]])
        p++;
    if (p == start)
        return NO;
    if (value)
        *value = _NSStringWithChars(chars + start, p - start);
    pos = p;
    return YES;
}

@end
