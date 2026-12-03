/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Strings. NSString and NSMutableString are abstract. [NSString alloc]
 * makes a _NSUString and [NSMutableString alloc] makes a
 * _NSMutableUString: both keep an array of unichar. NSSimpleCString and
 * NXConstantString (@"...") keep 8-bit characters.
 *
 * The default C string encoding is ISO Latin-1: the characters 0 to 255
 * are the same as the Unicode characters 0 to 255.
 */
#import "NSPrivate.h"
#include <ctype.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/* ---- Character helpers ---- */

/* Return the lowercase form of c (ASCII and Latin-1). */
static unichar
uc_lower(unichar c)
{
    if ((c >= 'A' && c <= 'Z') || (c >= 0xc0 && c <= 0xde && c != 0xd7))
        return c + 0x20;
    return c;
}

/* Return the uppercase form of c (ASCII and Latin-1). */
static unichar
uc_upper(unichar c)
{
    if ((c >= 'a' && c <= 'z') || (c >= 0xe0 && c <= 0xfe && c != 0xf7))
        return c - 0x20;
    return c;
}

/* Return 1 if c is a letter or a digit (ASCII and Latin-1). */
static int
uc_isalnum(unichar c)
{
    return (c >= '0' && c <= '9') || uc_lower(c) != c || uc_upper(c) != c || c == 0xdf ||
           c == 0xaa || c == 0xba || c == 0xb5;
}

/* Return the characters of s in range r: a pointer into s if s keeps
 * unichars, or a new buffer. Set *tofree to the buffer to free (or
 * NULL). */
static const unichar *
chars_in(NSString *s, NSRange r, unichar **tofree)
{
    unichar *b;
    *tofree = NULL;
    if ([s isKindOfClass:[_NSUString class]])
        return ((_NSUString *)s)->chars + r.location;
    if ([s isKindOfClass:[_NSMutableUString class]])
        return ((_NSMutableUString *)s)->chars + r.location;
    b = malloc((r.length ? r.length : 1) * sizeof(unichar));
    [s getCharacters:b range:r];
    *tofree = b;
    return b;
}

/* Raise NSRangeException if range r is not in a string of n
 * characters. */
static void
check_range(NSRange r, unsigned n, const char *where)
{
    if (r.location > n || r.length > n - r.location)
        _NSRaise(NSRangeException, "%s: range {%u, %u} out of bounds; string length %u", where,
                 r.location, r.length, n);
}

/* Make a new _NSUString (retain count 1) with a copy of n characters. */
NSString *
_NSNewString(const unichar *s, unsigned n)
{
    return [[_NSUString alloc] initWithCharacters:s length:n];
}

/* Make an autoreleased string with a copy of n characters. */
NSString *
_NSStringWithChars(const unichar *s, unsigned n)
{
    return [_NSNewString(s, n) autorelease];
}

/* Convert the n bytes at b (Latin-1) to a new unichar buffer. */
static unichar *
latin1_to_chars(const char *b, unsigned n)
{
    unichar *c = malloc((n ? n : 1) * sizeof(unichar));
    unsigned i;
    for (i = 0; i < n; i++)
        c[i] = (unsigned char)b[i];
    return c;
}

/* Decode the n bytes of UTF-8 at b into a new buffer. Put the number of
 * characters in *out. Return NULL if the bytes are not valid. */
static unichar *
utf8_to_chars(const unsigned char *b, unsigned n, unsigned *out)
{
    unichar *c = malloc((n ? n : 1) * sizeof(unichar));
    unsigned i = 0, k = 0;
    while (i < n) {
        unsigned v = b[i], extra;
        if (v < 0x80)
            extra = 0;
        else if ((v & 0xe0) == 0xc0)
            extra = 1, v &= 0x1f;
        else if ((v & 0xf0) == 0xe0)
            extra = 2, v &= 0x0f;
        else {
            free(c);
            return NULL;
        }
        if (i + extra >= n + (extra ? 0 : 1) && extra) {
            free(c);
            return NULL;
        }
        i++;
        while (extra--) {
            if ((b[i] & 0xc0) != 0x80) {
                free(c);
                return NULL;
            }
            v = v << 6 | (b[i++] & 0x3f);
        }
        c[k++] = (unichar)v;
    }
    *out = k;
    return c;
}

/* ---- Formats ---- */

/* A growable buffer of unichars. */
struct ubuf {
    unichar *p;
    unsigned n, cap;
};

/* Add n characters to the buffer. */
static void
ubuf_add(struct ubuf *b, const unichar *s, unsigned n)
{
    if (b->n + n > b->cap) {
        b->cap = (b->n + n) * 2 + 16;
        b->p = realloc(b->p, b->cap * sizeof(unichar));
    }
    memcpy(b->p + b->n, s, n * sizeof(unichar));
    b->n += n;
}

/* Add the n bytes (Latin-1) to the buffer. */
static void
ubuf_addc(struct ubuf *b, const char *s, unsigned n)
{
    unsigned i;
    for (i = 0; i < n; i++) {
        unichar c = (unsigned char)s[i];
        ubuf_add(b, &c, 1);
    }
}

/* Add the characters of string s to the buffer. */
static void
ubuf_adds(struct ubuf *b, NSString *s)
{
    unsigned n = [s length];
    unichar *f;
    const unichar *c = chars_in(s, NSMakeRangeLocal(0, n), &f);
    ubuf_add(b, c, n);
    free(f);
}

/* Format one printf conversion spec with the next value of args, and
 * add the result to the buffer. */
#define FORMAT_ONE(type)                                                                           \
    do {                                                                                           \
        type v_ = va_arg(*args, type);                                                             \
        int len_;                                                                                  \
        if (nstar == 2)                                                                            \
            len_ = snprintf(NULL, 0, spec, star[0], star[1], v_);                                  \
        else if (nstar == 1)                                                                       \
            len_ = snprintf(NULL, 0, spec, star[0], v_);                                           \
        else                                                                                       \
            len_ = snprintf(NULL, 0, spec, v_);                                                    \
        if (len_ > 0) {                                                                            \
            char *t_ = malloc(len_ + 1);                                                           \
            if (nstar == 2)                                                                        \
                snprintf(t_, len_ + 1, spec, star[0], star[1], v_);                                \
            else if (nstar == 1)                                                                   \
                snprintf(t_, len_ + 1, spec, star[0], v_);                                         \
            else                                                                                   \
                snprintf(t_, len_ + 1, spec, v_);                                                  \
            ubuf_addc(out, t_, len_);                                                              \
            free(t_);                                                                              \
        }                                                                                          \
    } while (0)

/* Format the conversion that starts at f[i] (the '%'). Return the index
 * after it. */
static unsigned
format_conv(const unichar *f, unsigned n, unsigned i, va_list *args, struct ubuf *out)
{
    char spec[40];
    int k = 0, star[2] = {0, 0}, nstar = 0, lmod = 0;
    unichar c;
    spec[k++] = '%';
    i++;
    /* The flags, the width and the precision. */
    while (i < n && k < 30) {
        c = f[i];
        if (c == '*') {
            if (nstar < 2)
                star[nstar++] = va_arg(*args, int);
            spec[k++] = '*';
        } else if (c && c < 0x80 && strchr("-+ #0123456789.'", c)) {
            spec[k++] = (char)c;
        } else {
            break;
        }
        i++;
    }
    /* The length modifiers: h, hh, l, ll, q, L, z, t, j. */
    while (i < n && k < 36 && (c = f[i]) && c < 0x80 && strchr("hlqLztj", c)) {
        if (c == 'l' || c == 'q')
            lmod += (c == 'q') ? 2 : 1;
        else if (c == 'L')
            lmod = 3;
        else if (c == 'z' || c == 't' || c == 'j')
            lmod = c == 'j' ? 2 : 1;
        if (c != 'q')
            spec[k++] = (char)c;
        else {
            spec[k++] = 'l';
            spec[k++] = 'l';
        }
        i++;
    }
    if (i >= n)
        return i;
    c = f[i++];
    spec[k++] = (char)c;
    spec[k] = 0;
    switch (c) {
    case '@': {
        id obj = va_arg(*args, id);
        ubuf_adds(out, obj ? [obj description] : @"(null)");
        break;
    }
    case '%':
        ubuf_addc(out, "%", 1);
        break;
    case 'd':
    case 'i':
    case 'o':
    case 'u':
    case 'x':
    case 'X':
        if (lmod >= 2)
            FORMAT_ONE(long long);
        else if (lmod == 1)
            FORMAT_ONE(long);
        else
            FORMAT_ONE(int);
        break;
    case 'c':
        FORMAT_ONE(int);
        break;
    case 'e':
    case 'E':
    case 'f':
    case 'F':
    case 'g':
    case 'G':
    case 'a':
    case 'A':
        if (lmod == 3)
            FORMAT_ONE(long double);
        else
            FORMAT_ONE(double);
        break;
    case 's': {
        const char *s = va_arg(*args, const char *);
        char sspec[40];
        int len;
        char *t;
        if (!s)
            s = "(null)";
        /* Format the string with the width and precision. */
        memcpy(sspec, spec, sizeof sspec);
        if (nstar == 2)
            len = snprintf(NULL, 0, sspec, star[0], star[1], s);
        else if (nstar == 1)
            len = snprintf(NULL, 0, sspec, star[0], s);
        else
            len = snprintf(NULL, 0, sspec, s);
        if (len > 0) {
            t = malloc(len + 1);
            if (nstar == 2)
                snprintf(t, len + 1, sspec, star[0], star[1], s);
            else if (nstar == 1)
                snprintf(t, len + 1, sspec, star[0], s);
            else
                snprintf(t, len + 1, sspec, s);
            ubuf_addc(out, t, len);
            free(t);
        }
        break;
    }
    case 'p':
        FORMAT_ONE(void *);
        break;
    case 'n': {
        int *p = va_arg(*args, int *);
        if (p)
            *p = (int)out->n;
        break;
    }
    default:
        /* Not a conversion: copy it. */
        ubuf_add(out, f + (i - 1), 1);
        break;
    }
    return i;
}

/* Format format with args into a new buffer. */
unichar *
_NSFormat(NSString *format, va_list args, unsigned *n)
{
    struct ubuf out = {NULL, 0, 0};
    unsigned len = [format length], i = 0, start;
    unichar *tofree;
    const unichar *f = chars_in(format, NSMakeRangeLocal(0, len), &tofree);
    va_list ap;
    va_copy(ap, args);
    while (i < len) {
        start = i;
        while (i < len && f[i] != '%')
            i++;
        if (i > start)
            ubuf_add(&out, f + start, i - start);
        if (i < len)
            i = format_conv(f, len, i, &ap, &out);
    }
    va_end(ap);
    free(tofree);
    if (!out.p)
        out.p = malloc(sizeof(unichar));
    *n = out.n;
    return out.p;
}

/* ---- NSString ---- */

@implementation NSString

/* Allocate a _NSUString for NSString, or an instance of a subclass. */
+ allocWithZone:(NSZone *)zone
{
    if (self == [NSString class])
        return (id)NSAllocateObject([_NSUString class], 0, zone);
    return (id)NSAllocateObject(self, 0, zone);
}

/* Return the number of characters. Subclasses implement it. */
- (unsigned int)length
{
    _NSRaise(NSInvalidArgumentException, "%s must implement length", isa->name);
}

/* Return the character at index. Subclasses implement it. */
- (unichar)characterAtIndex:(unsigned)index
{
    (void)index;
    _NSRaise(NSInvalidArgumentException, "%s must implement characterAtIndex:", isa->name);
}

@end

@implementation NSString (NSStringExtensionMethods)

/* Copy all the characters to buffer. */
- (void)getCharacters:(unichar *)buffer
{
    [self getCharacters:buffer range:NSMakeRangeLocal(0, [self length])];
}

/* Copy the characters in aRange to buffer. */
- (void)getCharacters:(unichar *)buffer range:(NSRange)aRange
{
    unsigned i;
    check_range(aRange, [self length], "getCharacters:range:");
    for (i = 0; i < aRange.length; i++)
        buffer[i] = [self characterAtIndex:aRange.location + i];
}

/* Return the characters from index from to the end. */
- (NSString *)substringFromIndex:(unsigned)from
{
    unsigned n = [self length];
    if (from > n)
        _NSRaise(NSRangeException, "substringFromIndex: index %u out of bounds", from);
    return [self substringFromRange:NSMakeRangeLocal(from, n - from)];
}

/* Return the characters before index to. */
- (NSString *)substringToIndex:(unsigned)to
{
    if (to > [self length])
        _NSRaise(NSRangeException, "substringToIndex: index %u out of bounds", to);
    return [self substringFromRange:NSMakeRangeLocal(0, to)];
}

/* Return the characters in range. */
- (NSString *)substringFromRange:(NSRange)range
{
    unichar *f;
    const unichar *c;
    NSString *s;
    check_range(range, [self length], "substringFromRange:");
    c = chars_in(self, range, &f);
    s = _NSStringWithChars(c, range.length);
    free(f);
    return s;
}

/* Return YES if the string has the same characters as aString. */
- (BOOL)isEqualToString:(NSString *)aString
{
    if (self == aString)
        return YES;
    if (!aString)
        return NO;
    return [self compare:aString options:NSLiteralSearch] == NSOrderedSame;
}

/* Compare the string with obj. */
- (NSComparisonResult)compare:(NSString *)obj
{
    return [self compare:obj options:0];
}

/* Compare the string with obj with the options of mask. */
- (NSComparisonResult)compare:(NSString *)obj options:(unsigned)mask
{
    return [self compare:obj options:mask range:NSMakeRangeLocal(0, [self length])];
}

/* Compare the characters of the string in compareRange with obj. */
- (NSComparisonResult)compare:(NSString *)obj options:(unsigned)mask range:(NSRange)compareRange
{
    unsigned n2 = [obj length], i;
    unichar *f1, *f2;
    const unichar *a, *b;
    NSComparisonResult r = NSOrderedSame;
    check_range(compareRange, [self length], "compare:options:range:");
    a = chars_in(self, compareRange, &f1);
    b = chars_in(obj, NSMakeRangeLocal(0, n2), &f2);
    for (i = 0; i < compareRange.length && i < n2; i++) {
        unichar x = a[i], y = b[i];
        if (mask & NSCaseInsensitiveSearch) {
            x = uc_lower(x);
            y = uc_lower(y);
        }
        if (x != y) {
            r = x < y ? NSOrderedAscending : NSOrderedDescending;
            break;
        }
    }
    if (r == NSOrderedSame && compareRange.length != n2)
        r = compareRange.length < n2 ? NSOrderedAscending : NSOrderedDescending;
    free(f1);
    free(f2);
    return r;
}

/* Return YES if the string starts with aString. */
- (BOOL)hasPrefix:(NSString *)aString
{
    return
        [self rangeOfString:aString options:NSAnchoredSearch].length > 0 || [aString length] == 0;
}

/* Return YES if the string ends with aString. */
- (BOOL)hasSuffix:(NSString *)aString
{
    return [self rangeOfString:aString options:NSAnchoredSearch | NSBackwardsSearch].length > 0 ||
           [aString length] == 0;
}

/* Find aString in the string. */
- (NSRange)rangeOfString:(NSString *)aString
{
    return [self rangeOfString:aString options:0];
}

/* Find aString in the string with the options of mask. */
- (NSRange)rangeOfString:(NSString *)aString options:(unsigned)mask
{
    return [self rangeOfString:aString options:mask range:NSMakeRangeLocal(0, [self length])];
}

/* Find aString in searchRange of the string. Return {NSNotFound, 0} if
 * it is not found. */
- (NSRange)rangeOfString:(NSString *)aString options:(unsigned)mask range:(NSRange)searchRange
{
    unsigned m = [aString length], i, j, last;
    unichar *f1, *f2;
    const unichar *s, *p;
    NSRange r = {NSNotFound, 0};
    check_range(searchRange, [self length], "rangeOfString:options:range:");
    if (m == 0 || m > searchRange.length)
        return r;
    s = chars_in(self, searchRange, &f1);
    p = chars_in(aString, NSMakeRangeLocal(0, m), &f2);
    last = searchRange.length - m;
    for (j = 0; j <= last; j++) {
        unsigned at = (mask & NSBackwardsSearch) ? last - j : j;
        for (i = 0; i < m; i++) {
            unichar x = s[at + i], y = p[i];
            if (mask & NSCaseInsensitiveSearch) {
                x = uc_lower(x);
                y = uc_lower(y);
            }
            if (x != y)
                break;
        }
        if (i == m) {
            r.location = searchRange.location + at;
            r.length = m;
            break;
        }
        if (mask & NSAnchoredSearch)
            break;
    }
    free(f1);
    free(f2);
    return r;
}

/* Find the first character of aSet in the string. */
- (NSRange)rangeOfCharacterFromSet:(NSCharacterSet *)aSet
{
    return [self rangeOfCharacterFromSet:aSet options:0];
}

/* Find a character of aSet in the string with the options of mask. */
- (NSRange)rangeOfCharacterFromSet:(NSCharacterSet *)aSet options:(unsigned int)mask
{
    return [self rangeOfCharacterFromSet:aSet
                                 options:mask
                                   range:NSMakeRangeLocal(0, [self length])];
}

/* Find a character of aSet in searchRange. Return {NSNotFound, 0} if
 * there is none. */
- (NSRange)rangeOfCharacterFromSet:(NSCharacterSet *)aSet
                           options:(unsigned int)mask
                             range:(NSRange)searchRange
{
    unsigned j;
    NSRange r = {NSNotFound, 0};
    check_range(searchRange, [self length], "rangeOfCharacterFromSet:options:range:");
    for (j = 0; j < searchRange.length; j++) {
        unsigned at = (mask & NSBackwardsSearch) ? searchRange.length - 1 - j : j;
        unichar c = [self characterAtIndex:searchRange.location + at];
        if ([aSet characterIsMember:c] ||
            ((mask & NSCaseInsensitiveSearch) &&
             ([aSet characterIsMember:uc_lower(c)] || [aSet characterIsMember:uc_upper(c)]))) {
            r.location = searchRange.location + at;
            r.length = 1;
            break;
        }
        if (mask & NSAnchoredSearch)
            break;
    }
    return r;
}

/* Return the range of the character at index: each character is one
 * sequence. At the end, the length is 0. */
- (NSRange)rangeOfComposedCharacterSequenceAtIndex:(unsigned)index
{
    unsigned n = [self length];
    return NSMakeRangeLocal(index < n ? index : n, index < n ? 1 : 0);
}

/* Return a new string with aString after the string. */
- (NSString *)stringByAppendingString:(NSString *)aString
{
    unsigned n1 = [self length], n2 = [aString length];
    unichar *c = malloc((n1 + n2 + 1) * sizeof(unichar));
    [self getCharacters:c];
    [aString getCharacters:c + n1];
    return [[[_NSUString alloc] initWithCharactersNoCopy:c length:n1 + n2
                                            freeWhenDone:YES] autorelease];
}

/* Return a new string with the formatted text after the string. */
- (NSString *)stringByAppendingFormat:(NSString *)format, ...
{
    va_list ap;
    NSString *s;
    va_start(ap, format);
    s = [[NSString alloc] initWithFormat:format arguments:ap];
    va_end(ap);
    return [self stringByAppendingString:[s autorelease]];
}

/* Return the float value of the start of the string. */
- (float)floatValue
{
    return (float)strtod([self cString], NULL);
}

/* Return the int value of the start of the string. */
- (int)intValue
{
    return (int)strtol([self cString], NULL, 10);
}

/* Return the parts of the string between the separators. */
- (NSArray *)componentsSeparatedByString:(NSString *)separator
{
    NSMutableArray *a = [NSMutableArray array];
    unsigned n = [self length], start = 0;
    for (;;) {
        NSRange r = [self rangeOfString:separator
                                options:0
                                  range:NSMakeRangeLocal(start, n - start)];
        if (r.length == 0) {
            [a addObject:[self substringFromRange:NSMakeRangeLocal(start, n - start)]];
            break;
        }
        [a addObject:[self substringFromRange:NSMakeRangeLocal(start, r.location - start)]];
        start = r.location + r.length;
    }
    return a;
}

/* Return the characters at the start that are the same in the string
 * and aString. */
- (NSString *)commonPrefixWithString:(NSString *)aString options:(unsigned)mask
{
    unsigned n1 = [self length], n2 = [aString length], i;
    for (i = 0; i < n1 && i < n2; i++) {
        unichar x = [self characterAtIndex:i], y = [aString characterAtIndex:i];
        if (mask & NSCaseInsensitiveSearch) {
            x = uc_lower(x);
            y = uc_lower(y);
        }
        if (x != y)
            break;
    }
    return [self substringToIndex:i];
}

/* Return the string with the conversion f (0 lower, 1 upper, 2
 * capitalized). */
static NSString *
change_case(NSString *s, int f)
{
    unsigned n = [s length], i;
    unichar *c = malloc((n + 1) * sizeof(unichar));
    int start = 1;
    [s getCharacters:c];
    for (i = 0; i < n; i++) {
        if (f == 0)
            c[i] = uc_lower(c[i]);
        else if (f == 1)
            c[i] = uc_upper(c[i]);
        else {
            c[i] = start ? uc_upper(c[i]) : uc_lower(c[i]);
            start = !uc_isalnum(c[i]);
        }
    }
    return [[[_NSUString alloc] initWithCharactersNoCopy:c length:n freeWhenDone:YES] autorelease];
}

/* Return the string in uppercase. */
- (NSString *)uppercaseString
{
    return change_case(self, 1);
}

/* Return the string in lowercase. */
- (NSString *)lowercaseString
{
    return change_case(self, 0);
}

/* Return the string with the first letter of each word in uppercase
 * and the others in lowercase. */
- (NSString *)capitalizedString
{
    return change_case(self, 2);
}

/* Return self. */
- (NSString *)description
{
    return self;
}

/* Return an immutable copy. */
- copyWithZone:(NSZone *)zone
{
    unsigned n = [self length];
    unichar *f;
    const unichar *c = chars_in(self, NSMakeRangeLocal(0, n), &f);
    id s = [[_NSUString allocWithZone:zone] initWithCharacters:c length:n];
    free(f);
    return s;
}

/* Return a mutable copy. */
- mutableCopyWithZone:(NSZone *)zone
{
    unsigned n = [self length];
    unichar *f;
    const unichar *c = chars_in(self, NSMakeRangeLocal(0, n), &f);
    id s = [[_NSMutableUString allocWithZone:zone] initWithCharacters:c length:n];
    free(f);
    return s;
}

/* Return YES if otherObj is a string with the same characters. */
- (BOOL)isEqual:otherObj
{
    if (otherObj == self)
        return YES;
    if (!otherObj || ![otherObj isKindOfClass:[NSString class]])
        return NO;
    return [self isEqualToString:otherObj];
}

/* Return a hash of the first NSHashStringLength characters and the
 * length. Equal strings have equal hashes. */
- (unsigned)hash
{
    unsigned n = [self length], i, h = n;
    for (i = 0; i < n && i < NSHashStringLength; i++)
        h = h * 33 + [self characterAtIndex:i];
    return h;
}

/* Return the encoding that does not lose characters and is the
 * fastest: ASCII or Latin-1 if possible, else Unicode. */
- (NSStringEncoding)fastestEncoding
{
    return [self smallestEncoding];
}

/* Return the smallest encoding that does not lose characters. */
- (NSStringEncoding)smallestEncoding
{
    unsigned n = [self length], i;
    unichar max = 0;
    for (i = 0; i < n; i++) {
        unichar c = [self characterAtIndex:i];
        if (c > max)
            max = c;
    }
    if (max < 0x80)
        return NSASCIIStringEncoding;
    if (max <= NS_MAX_CSTRING_CHAR)
        return NSISOLatin1StringEncoding;
    return NSUnicodeStringEncoding;
}

/* Return the string in encoding (ASCII, Latin-1, NEXTSTEP, Unicode,
 * UTF-8 or non-lossy ASCII). If a character is not in the encoding,
 * return nil, or put '?' if lossy is YES. */
- (NSData *)dataUsingEncoding:(NSStringEncoding)encoding allowLossyConversion:(BOOL)lossy
{
    unsigned n = [self length], i, k = 0;
    unichar *f;
    const unichar *c = chars_in(self, NSMakeRangeLocal(0, n), &f);
    unsigned char *b;
    NSData *d = nil;
    switch (encoding) {
    case NSASCIIStringEncoding:
    case NSISOLatin1StringEncoding:
    case NSNEXTSTEPStringEncoding: {
        unichar max = encoding == NSASCIIStringEncoding ? 0x7f : NS_MAX_CSTRING_CHAR;
        b = malloc(n + 1);
        for (i = 0; i < n; i++) {
            if (c[i] > max) {
                if (!lossy) {
                    free(b);
                    goto done;
                }
                b[i] = '?';
            } else {
                b[i] = (unsigned char)c[i];
            }
        }
        d = [NSData dataWithBytesNoCopy:b length:n];
        break;
    }
    case NSUnicodeStringEncoding:
        /* A byte order mark, then big-endian characters. */
        b = malloc(2 * n + 2);
        b[k++] = 0xfe;
        b[k++] = 0xff;
        for (i = 0; i < n; i++) {
            b[k++] = (unsigned char)(c[i] >> 8);
            b[k++] = (unsigned char)c[i];
        }
        d = [NSData dataWithBytesNoCopy:b length:k];
        break;
    case NSUTFStringEncoding:
        b = malloc(3 * n + 1);
        for (i = 0; i < n; i++) {
            unichar u = c[i];
            if (u < 0x80)
                b[k++] = (unsigned char)u;
            else if (u < 0x800) {
                b[k++] = (unsigned char)(0xc0 | u >> 6);
                b[k++] = (unsigned char)(0x80 | (u & 0x3f));
            } else {
                b[k++] = (unsigned char)(0xe0 | u >> 12);
                b[k++] = (unsigned char)(0x80 | ((u >> 6) & 0x3f));
                b[k++] = (unsigned char)(0x80 | (u & 0x3f));
            }
        }
        d = [NSData dataWithBytesNoCopy:b length:k];
        break;
    case NSNonLossyASCIIStringEncoding:
        /* ASCII, with \uXXXX for the other characters and \\ for \. */
        b = malloc(6 * n + 1);
        for (i = 0; i < n; i++) {
            if (c[i] == '\\') {
                b[k++] = '\\';
                b[k++] = '\\';
            } else if (c[i] < 0x80) {
                b[k++] = (unsigned char)c[i];
            } else {
                snprintf((char *)b + k, 7, "\\u%04x", c[i]);
                k += 6;
            }
        }
        d = [NSData dataWithBytesNoCopy:b length:k];
        break;
    default:
        break;
    }
done:
    free(f);
    return d;
}

/* Return the string in encoding, without loss. */
- (NSData *)dataUsingEncoding:(NSStringEncoding)encoding
{
    return [self dataUsingEncoding:encoding allowLossyConversion:NO];
}

/* Return YES if the string can be in encoding without loss. */
- (BOOL)canBeConvertedToEncoding:(NSStringEncoding)encoding
{
    return [self dataUsingEncoding:encoding allowLossyConversion:NO] != nil;
}

/* Return the string as an autoreleased C string. Raise if a character
 * is not in the C string encoding. */
- (const char *)cString
{
    unsigned n = [self length];
    char *b = _NSAutoreleasedBuffer(n + 1);
    [self getCString:b maxLength:n range:NSMakeRangeLocal(0, n) remainingRange:NULL];
    return b;
}

/* Return the number of bytes of the C string. */
- (unsigned)cStringLength
{
    return [self length];
}

/* Copy the C string to bytes, with a 0 at the end. */
- (void)getCString:(char *)bytes
{
    unsigned n = [self length];
    [self getCString:bytes maxLength:n range:NSMakeRangeLocal(0, n) remainingRange:NULL];
}

/* Copy at most maxLength bytes of the C string to bytes, with a 0 at the
 * end. */
- (void)getCString:(char *)bytes maxLength:(unsigned)maxLength
{
    [self getCString:bytes
             maxLength:maxLength
                 range:NSMakeRangeLocal(0, [self length])
        remainingRange:NULL];
}

/* Copy the characters of aRange to bytes (at most maxLength bytes and a
 * 0). Put the range of the characters that were not copied in
 * *leftoverRange. */
- (void)getCString:(char *)bytes
         maxLength:(unsigned)maxLength
             range:(NSRange)aRange
    remainingRange:(NSRange *)leftoverRange
{
    unsigned i, n;
    unichar *f;
    const unichar *c;
    check_range(aRange, [self length], "getCString:maxLength:range:remainingRange:");
    n = aRange.length < maxLength ? aRange.length : maxLength;
    c = chars_in(self, NSMakeRangeLocal(aRange.location, n), &f);
    for (i = 0; i < n; i++) {
        if (c[i] > NS_MAX_CSTRING_CHAR) {
            free(f);
            _NSRaise(NSGenericException, "character 0x%04x is not in the C string encoding", c[i]);
        }
        bytes[i] = (char)c[i];
    }
    bytes[n] = 0;
    free(f);
    if (leftoverRange) {
        leftoverRange->location = aRange.location + n;
        leftoverRange->length = aRange.length - n;
    }
}

/* Return the encoding of the C string methods. */
+ (NSStringEncoding)defaultCStringEncoding
{
    return NSISOLatin1StringEncoding;
}

/* Return a new string with a copy of the characters. */
+ (NSString *)stringWithCharacters:(const unichar *)characters length:(unsigned)length
{
    return [[[self alloc] initWithCharacters:characters length:length] autorelease];
}

/* Return a new string with a copy of length bytes of C string. */
+ (NSString *)stringWithCString:(const char *)bytes length:(unsigned)length
{
    return [[[self alloc] initWithCString:bytes length:length] autorelease];
}

/* Return a new string with a copy of the C string. */
+ (NSString *)stringWithCString:(const char *)bytes
{
    return [[[self alloc] initWithCString:bytes] autorelease];
}

/* Return a new string with the formatted text. */
+ (NSString *)stringWithFormat:(NSString *)format, ...
{
    va_list ap;
    id s;
    va_start(ap, format);
    s = [[self alloc] initWithFormat:format arguments:ap];
    va_end(ap);
    return [s autorelease];
}

/* Initialize an empty string. */
- init
{
    return [self initWithCharactersNoCopy:NULL length:0 freeWhenDone:NO];
}

/* The concrete classes implement this initializer. */
- initWithCharactersNoCopy:(unichar *)characters length:(unsigned)length freeWhenDone:(BOOL)flag
{
    (void)characters;
    (void)length;
    (void)flag;
    _NSRaise(NSInvalidArgumentException, "%s must implement initWithCharactersNoCopy:", isa->name);
}

/* Initialize with a copy of the characters. */
- initWithCharacters:(const unichar *)characters length:(unsigned)length
{
    unichar *c = malloc((length ? length : 1) * sizeof(unichar));
    if (length)
        memcpy(c, characters, length * sizeof(unichar));
    return [self initWithCharactersNoCopy:c length:length freeWhenDone:YES];
}

/* Initialize with the bytes (the string frees them if freeBuffer). */
- initWithCStringNoCopy:(char *)bytes length:(unsigned)length freeWhenDone:(BOOL)freeBuffer
{
    unichar *c = latin1_to_chars(bytes, length);
    if (freeBuffer)
        free(bytes);
    return [self initWithCharactersNoCopy:c length:length freeWhenDone:YES];
}

/* Initialize with a copy of length bytes. */
- initWithCString:(const char *)bytes length:(unsigned)length
{
    return [self initWithCharactersNoCopy:latin1_to_chars(bytes, length)
                                   length:length
                             freeWhenDone:YES];
}

/* Initialize with a copy of the C string. */
- initWithCString:(const char *)bytes
{
    return [self initWithCString:bytes length:bytes ? (unsigned)strlen(bytes) : 0];
}

/* Initialize with a copy of the characters of aString. */
- initWithString:(NSString *)aString
{
    unsigned n = [aString length];
    unichar *c = malloc((n ? n : 1) * sizeof(unichar));
    [aString getCharacters:c];
    return [self initWithCharactersNoCopy:c length:n freeWhenDone:YES];
}

/* Initialize with the formatted text. */
- initWithFormat:(NSString *)format, ...
{
    va_list ap;
    id s;
    va_start(ap, format);
    s = [self initWithFormat:format arguments:ap];
    va_end(ap);
    return s;
}

/* Initialize with the formatted text of format and argList. */
- initWithFormat:(NSString *)format arguments:(va_list)argList
{
    unsigned n;
    unichar *c = _NSFormat(format, argList, &n);
    return [self initWithCharactersNoCopy:c length:n freeWhenDone:YES];
}

/* Initialize with the bytes of data in encoding. Return nil if the bytes
 * are not valid. */
- initWithData:(NSData *)data encoding:(NSStringEncoding)encoding
{
    const unsigned char *b = [data bytes];
    unsigned n = [data length], i, k = 0;
    unichar *c = NULL;
    switch (encoding) {
    case NSASCIIStringEncoding:
    case NSISOLatin1StringEncoding:
    case NSNEXTSTEPStringEncoding:
        c = latin1_to_chars((const char *)b, n);
        k = n;
        break;
    case NSUnicodeStringEncoding: {
        int little = 0;
        i = 0;
        if (n >= 2 && b[0] == 0xff && b[1] == 0xfe)
            little = 1, i = 2;
        else if (n >= 2 && b[0] == 0xfe && b[1] == 0xff)
            i = 2;
        c = malloc((n / 2 + 1) * sizeof(unichar));
        for (; i + 1 < n; i += 2)
            c[k++] = little ? (unichar)(b[i] | b[i + 1] << 8) : (unichar)(b[i] << 8 | b[i + 1]);
        break;
    }
    case NSUTFStringEncoding:
        c = utf8_to_chars(b, n, &k);
        break;
    case NSNonLossyASCIIStringEncoding:
        c = malloc((n + 1) * sizeof(unichar));
        for (i = 0; i < n; i++) {
            if (b[i] == '\\' && i + 1 < n && b[i + 1] == '\\') {
                c[k++] = '\\';
                i++;
            } else if (b[i] == '\\' && i + 5 < n && b[i + 1] == 'u') {
                char hex[5];
                memcpy(hex, b + i + 2, 4);
                hex[4] = 0;
                c[k++] = (unichar)strtoul(hex, NULL, 16);
                i += 5;
            } else {
                c[k++] = b[i];
            }
        }
        break;
    default:
        break;
    }
    if (!c) {
        [self release];
        return nil;
    }
    return [self initWithCharactersNoCopy:c length:k freeWhenDone:YES];
}

/* Initialize with the contents of the file at path: Unicode if it starts
 * with a byte order mark, else C string bytes. Return nil on an error. */
- initWithContentsOfFile:(NSString *)path
{
    NSData *d = [NSData dataWithContentsOfFile:path];
    const unsigned char *b = [d bytes];
    if (!d) {
        [self release];
        return nil;
    }
    if ([d length] >= 2 && ((b[0] == 0xfe && b[1] == 0xff) || (b[0] == 0xff && b[1] == 0xfe)))
        return [self initWithData:d encoding:NSUnicodeStringEncoding];
    return [self initWithData:d encoding:NSISOLatin1StringEncoding];
}

@end

/* ---- _NSUString ---- */

@implementation _NSUString

/* Initialize with the characters (the string owns them if flag). */
- initWithCharactersNoCopy:(unichar *)characters length:(unsigned)length freeWhenDone:(BOOL)flag
{
    chars = characters;
    len = length;
    freeWhenDone = flag;
    return self;
}

/* Free the characters if the string owns them. */
- (void)dealloc
{
    if (freeWhenDone)
        free(chars);
    [super dealloc];
}

/* Return the number of characters. */
- (unsigned int)length
{
    return len;
}

/* Return the character at index. */
- (unichar)characterAtIndex:(unsigned)index
{
    if (index >= len)
        _NSRaise(NSRangeException, "characterAtIndex: index %u out of bounds", index);
    return chars[index];
}

/* Copy the characters in aRange to buffer. */
- (void)getCharacters:(unichar *)buffer range:(NSRange)aRange
{
    check_range(aRange, len, "getCharacters:range:");
    memcpy(buffer, chars + aRange.location, aRange.length * sizeof(unichar));
}

/* Return the string (retained) if zone allows it, else a copy. */
- copyWithZone:(NSZone *)zone
{
    if (NSShouldRetainWithZone(self, zone))
        return [self retain];
    return [[_NSUString allocWithZone:zone] initWithCharacters:chars length:len];
}

@end

/* ---- NSMutableString ---- */

@implementation NSMutableString

/* Allocate a _NSMutableUString for NSMutableString. */
+ allocWithZone:(NSZone *)zone
{
    if (self == [NSMutableString class])
        return (id)NSAllocateObject([_NSMutableUString class], 0, zone);
    return (id)NSAllocateObject(self, 0, zone);
}

/* Subclasses implement it. */
- (void)replaceCharactersInRange:(NSRange)range withString:(NSString *)aString
{
    (void)range;
    (void)aString;
    _NSRaise(NSInvalidArgumentException,
             "%s must implement replaceCharactersInRange:withString:", isa->name);
}

@end

@implementation NSMutableString (NSMutableStringExtensionMethods)

/* Insert aString at index loc. */
- (void)insertString:(NSString *)aString atIndex:(unsigned)loc
{
    [self replaceCharactersInRange:NSMakeRangeLocal(loc, 0) withString:aString];
}

/* Remove the characters in range. */
- (void)deleteCharactersInRange:(NSRange)range
{
    [self replaceCharactersInRange:range withString:@""];
}

/* Add aString at the end. */
- (void)appendString:(NSString *)aString
{
    [self replaceCharactersInRange:NSMakeRangeLocal([self length], 0) withString:aString];
}

/* Add the formatted text at the end. */
- (void)appendFormat:(NSString *)format, ...
{
    va_list ap;
    NSString *s;
    va_start(ap, format);
    s = [[NSString alloc] initWithFormat:format arguments:ap];
    va_end(ap);
    [self appendString:s];
    [s release];
}

/* Replace all the characters with those of aString. */
- (void)setString:(NSString *)aString
{
    [self replaceCharactersInRange:NSMakeRangeLocal(0, [self length]) withString:aString];
}

/* Return a new empty mutable string. */
+ (NSMutableString *)stringWithCapacity:(unsigned)capacity
{
    return [[[self alloc] initWithCapacity:capacity] autorelease];
}

/* Return a new mutable string with a copy of the characters. */
+ (NSMutableString *)stringWithCharacters:(const unichar *)characters length:(unsigned)length
{
    return [[[self alloc] initWithCharacters:characters length:length] autorelease];
}

/* Return a new mutable string with a copy of length bytes. */
+ (NSMutableString *)stringWithCString:(const char *)bytes length:(unsigned)length
{
    return [[[self alloc] initWithCString:bytes length:length] autorelease];
}

/* Return a new mutable string with a copy of the C string. */
+ (NSMutableString *)stringWithCString:(const char *)zeroTerminatedBytes
{
    return [[[self alloc] initWithCString:zeroTerminatedBytes] autorelease];
}

/* Return a new mutable string with the formatted text. */
+ (NSMutableString *)stringWithFormat:(NSString *)format, ...
{
    va_list ap;
    id s;
    va_start(ap, format);
    s = [[self alloc] initWithFormat:format arguments:ap];
    va_end(ap);
    return [s autorelease];
}

/* Initialize an empty string. */
- initWithCapacity:(unsigned)capacity
{
    unichar *c = malloc((capacity ? capacity : 1) * sizeof(unichar));
    return [self initWithCharactersNoCopy:c length:0 freeWhenDone:YES];
}

@end

/* ---- _NSMutableUString ---- */

@implementation _NSMutableUString

/* Initialize with the characters. The string always keeps its own
 * buffer. */
- initWithCharactersNoCopy:(unichar *)characters length:(unsigned)length freeWhenDone:(BOOL)flag
{
    if (flag && characters) {
        chars = characters;
        cap = length;
    } else {
        cap = length + 16;
        chars = malloc(cap * sizeof(unichar));
        if (length)
            memcpy(chars, characters, length * sizeof(unichar));
    }
    len = length;
    return self;
}

/* Free the characters. */
- (void)dealloc
{
    free(chars);
    [super dealloc];
}

/* Return the number of characters. */
- (unsigned int)length
{
    return len;
}

/* Return the character at index. */
- (unichar)characterAtIndex:(unsigned)index
{
    if (index >= len)
        _NSRaise(NSRangeException, "characterAtIndex: index %u out of bounds", index);
    return chars[index];
}

/* Copy the characters in aRange to buffer. */
- (void)getCharacters:(unichar *)buffer range:(NSRange)aRange
{
    check_range(aRange, len, "getCharacters:range:");
    memcpy(buffer, chars + aRange.location, aRange.length * sizeof(unichar));
}

/* Replace the characters in range with those of aString. */
- (void)replaceCharactersInRange:(NSRange)range withString:(NSString *)aString
{
    unsigned m = [aString length], newlen;
    unichar *ins;
    check_range(range, len, "replaceCharactersInRange:withString:");
    /* Copy aString first: it can be self. */
    ins = malloc((m ? m : 1) * sizeof(unichar));
    [aString getCharacters:ins];
    newlen = len - range.length + m;
    if (newlen > cap) {
        cap = newlen * 2 + 16;
        chars = realloc(chars, cap * sizeof(unichar));
    }
    memmove(chars + range.location + m, chars + range.location + range.length,
            (len - range.location - range.length) * sizeof(unichar));
    memcpy(chars + range.location, ins, m * sizeof(unichar));
    len = newlen;
    free(ins);
}

@end

/* ---- NSSimpleCString and NXConstantString ---- */

@implementation NSSimpleCString

/* Initialize with the bytes; the string owns them. */
- initWithCStringNoCopy:(char *)b length:(unsigned)n freeWhenDone:(BOOL)flag
{
    (void)flag;
    bytes = b;
    numBytes = n;
    return self;
}

/* Initialize with a copy of n bytes. */
- initWithCString:(const char *)b length:(unsigned)n
{
    char *c = malloc(n + 1);
    memcpy(c, b, n);
    c[n] = 0;
    return [self initWithCStringNoCopy:c length:n freeWhenDone:YES];
}

/* Initialize with the characters (each must be at most 255). */
- initWithCharactersNoCopy:(unichar *)characters length:(unsigned)length freeWhenDone:(BOOL)flag
{
    char *c = malloc(length + 1);
    unsigned i;
    for (i = 0; i < length; i++)
        c[i] = (char)characters[i];
    c[length] = 0;
    if (flag)
        free(characters);
    return [self initWithCStringNoCopy:c length:length freeWhenDone:YES];
}

/* Free the bytes. */
- (void)dealloc
{
    free(bytes);
    [super dealloc];
}

/* Return the number of characters. */
- (unsigned int)length
{
    return numBytes;
}

/* Return the character at index. */
- (unichar)characterAtIndex:(unsigned)index
{
    if (index >= numBytes)
        _NSRaise(NSRangeException, "characterAtIndex: index %u out of bounds", index);
    return (unsigned char)bytes[index];
}

/* Copy the characters in aRange to buffer. */
- (void)getCharacters:(unichar *)buffer range:(NSRange)aRange
{
    unsigned i;
    check_range(aRange, numBytes, "getCharacters:range:");
    for (i = 0; i < aRange.length; i++)
        buffer[i] = (unsigned char)bytes[aRange.location + i];
}

/* Return the number of bytes. */
- (unsigned)cStringLength
{
    return numBytes;
}

@end

@implementation NXConstantString

/* A constant string is not freed. */
- retain
{
    return self;
}

/* A constant string is not freed. */
- (oneway void)release
{
}

/* A constant string is not freed. */
- autorelease
{
    return self;
}

/* A constant string is not freed. */
- (unsigned)retainCount
{
    return UINT_MAX;
}

/* A constant string is not freed. */
- (void)dealloc
{
}

/* Return self: the string does not change. */
- copyWithZone:(NSZone *)zone
{
    (void)zone;
    return self;
}

/* Return the bytes: they end with a 0. */
- (const char *)cString
{
    return bytes;
}

@end
