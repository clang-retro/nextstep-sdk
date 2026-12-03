/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * NSLog, the range functions and the ASCII property lists. A property
 * list is a string, a data object, an array or a dictionary:
 *
 *   word   "quoted string"   <0fbd 7769>   (a, b)   {key = value; }
 *
 * A word has only letters, digits and the characters _$+/:.- in it.
 * The parser also ignores comments in C and C++ style.
 */
#import "NSPrivate.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

extern char **NXArgv;

/* Write the formatted message to the standard error with the date, the
 * program name and the process ID before it. */
void
NSLogv(NSString *format, va_list args)
{
    NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];
    unsigned n, i;
    unichar *s = _NSFormat(format, args, &n);
    char *b = malloc(n + 2);
    char date[32];
    time_t now = time(NULL);
    const char *prog = "?", *slash;

    for (i = 0; i < n; i++)
        b[i] = s[i] <= NS_MAX_CSTRING_CHAR ? (char)s[i] : '?';
    if (n == 0 || b[n - 1] != '\n')
        b[n++] = '\n';
    b[n] = 0;
    if (NXArgv && NXArgv[0]) {
        prog = NXArgv[0];
        slash = strrchr(prog, '/');
        if (slash)
            prog = slash + 1;
    }
    strftime(date, sizeof(date), "%b %d %H:%M:%S", localtime(&now));
    fprintf(stderr, "%s %s[%d] %s", date, prog, (int)getpid(), b);
    fflush(stderr);
    free(b);
    free(s);
    [pool release];
}

/* Write the formatted message to the standard error. See NSLogv. */
void
NSLog(NSString *format, ...)
{
    va_list ap;
    va_start(ap, format);
    NSLogv(format, ap);
    va_end(ap);
}

/* Return the smallest range that holds range1 and range2. */
NSRange
NSUnionRange(NSRange range1, NSRange range2)
{
    unsigned lo = range1.location < range2.location ? range1.location : range2.location;
    unsigned hi1 = NSMaxRange(range1), hi2 = NSMaxRange(range2);
    return NSMakeRangeLocal(lo, (hi1 > hi2 ? hi1 : hi2) - lo);
}

/* Return the range that is in both range1 and range2. If there is no
 * such range, return {0, 0}. */
NSRange
NSIntersectionRange(NSRange range1, NSRange range2)
{
    unsigned lo = range1.location > range2.location ? range1.location : range2.location;
    unsigned hi1 = NSMaxRange(range1), hi2 = NSMaxRange(range2);
    unsigned hi = hi1 < hi2 ? hi1 : hi2;
    if (hi <= lo)
        return NSMakeRangeLocal(0, 0);
    return NSMakeRangeLocal(lo, hi - lo);
}

/* Return the string "{location = L; length = N}" for range. */
NSString *
NSStringFromRange(NSRange range)
{
    return
        [NSString stringWithFormat:@"{location = %u; length = %u}", range.location, range.length];
}

/* The state of the property list parser. */
struct plist {
    const unichar *s;
    unsigned n;
    unsigned p;
    unsigned line;
};

/* Return YES if c can be in a word without quotes. */
static BOOL
word_char(unichar c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
           (c != 0 && strchr("_$+/:.-", (int)c) != NULL && c < 0x80);
}

/* Raise NSParseErrorException with the line number. */
static void __attribute__((noreturn))
pl_error(struct plist *pl, const char *what)
{
    _NSRaise(NSParseErrorException, "property list parse error on line %u: %s", pl->line, what);
}

/* Skip white space and comments. */
static void
pl_skip(struct plist *pl)
{
    while (pl->p < pl->n) {
        unichar c = pl->s[pl->p];
        if (c == '\n') {
            pl->line++;
            pl->p++;
        } else if (c == ' ' || c == '\t' || c == '\r' || c == '\f' || c == '\v') {
            pl->p++;
        } else if (c == '/' && pl->p + 1 < pl->n && pl->s[pl->p + 1] == '/') {
            while (pl->p < pl->n && pl->s[pl->p] != '\n')
                pl->p++;
        } else if (c == '/' && pl->p + 1 < pl->n && pl->s[pl->p + 1] == '*') {
            pl->p += 2;
            while (pl->p + 1 < pl->n && !(pl->s[pl->p] == '*' && pl->s[pl->p + 1] == '/')) {
                if (pl->s[pl->p] == '\n')
                    pl->line++;
                pl->p++;
            }
            if (pl->p + 1 >= pl->n)
                pl_error(pl, "comment does not end");
            pl->p += 2;
        } else {
            break;
        }
    }
}

/* Return the value of the hexadecimal digit c, or -1. */
static int
hex_value(unichar c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'a' && c <= 'f')
        return c - 'a' + 10;
    if (c >= 'A' && c <= 'F')
        return c - 'A' + 10;
    return -1;
}

/* Read a quoted string. pl->p is at the first quote. */
static NSString *
pl_quoted(struct plist *pl)
{
    unichar *b = malloc((pl->n - pl->p + 1) * sizeof(unichar));
    unsigned k = 0;
    NSString *r;
    pl->p++;
    for (;;) {
        unichar c;
        if (pl->p >= pl->n) {
            free(b);
            pl_error(pl, "quoted string does not end");
        }
        c = pl->s[pl->p++];
        if (c == '"')
            break;
        if (c == '\n')
            pl->line++;
        if (c == '\\' && pl->p < pl->n) {
            c = pl->s[pl->p++];
            switch (c) {
            case 'a':
                c = '\a';
                break;
            case 'b':
                c = '\b';
                break;
            case 'f':
                c = '\f';
                break;
            case 'n':
                c = '\n';
                break;
            case 'r':
                c = '\r';
                break;
            case 't':
                c = '\t';
                break;
            case 'v':
                c = '\v';
                break;
            case 'U': {
                unsigned v = 0, i;
                for (i = 0; i < 4 && pl->p < pl->n && hex_value(pl->s[pl->p]) >= 0; i++)
                    v = v * 16 + hex_value(pl->s[pl->p++]);
                c = (unichar)v;
                break;
            }
            default:
                if (c >= '0' && c <= '7') {
                    unsigned v = c - '0', i;
                    for (i = 1;
                         i < 3 && pl->p < pl->n && pl->s[pl->p] >= '0' && pl->s[pl->p] <= '7'; i++)
                        v = v * 8 + (pl->s[pl->p++] - '0');
                    c = (unichar)v;
                }
                break;
            }
        }
        b[k++] = c;
    }
    r = _NSStringWithChars(b, k);
    free(b);
    return r;
}

/* Read a string: a word or a quoted string. */
static NSString *
pl_string(struct plist *pl)
{
    unsigned start;
    pl_skip(pl);
    if (pl->p >= pl->n)
        pl_error(pl, "unexpected end of input");
    if (pl->s[pl->p] == '"')
        return pl_quoted(pl);
    start = pl->p;
    while (pl->p < pl->n && word_char(pl->s[pl->p]))
        pl->p++;
    if (pl->p == start)
        pl_error(pl, "a string is necessary");
    return _NSStringWithChars(pl->s + start, pl->p - start);
}

/* Read the character c after white space, or raise an exception. */
static void
pl_expect(struct plist *pl, unichar c, const char *what)
{
    pl_skip(pl);
    if (pl->p >= pl->n || pl->s[pl->p] != c)
        pl_error(pl, what);
    pl->p++;
}

static id pl_object(struct plist *pl);

/* Read "key = value;" pairs into d until the character end (0 for the
 * end of the input). "key;" sets the value to the key. */
static void
pl_pairs(struct plist *pl, NSMutableDictionary *d, unichar end)
{
    for (;;) {
        NSString *key;
        id value;
        pl_skip(pl);
        if (end == 0 ? pl->p >= pl->n : (pl->p < pl->n && pl->s[pl->p] == end))
            break;
        key = pl_string(pl);
        pl_skip(pl);
        if (pl->p < pl->n && pl->s[pl->p] == ';') {
            value = key;
        } else {
            pl_expect(pl, '=', "'=' is necessary after a key");
            value = pl_object(pl);
        }
        pl_expect(pl, ';', "';' is necessary after a value");
        [d setObject:value forKey:key];
    }
}

/* Read one property list object. */
static id
pl_object(struct plist *pl)
{
    unichar c;
    pl_skip(pl);
    if (pl->p >= pl->n)
        pl_error(pl, "unexpected end of input");
    c = pl->s[pl->p];
    if (c == '{') {
        NSMutableDictionary *d = [NSMutableDictionary dictionary];
        pl->p++;
        pl_pairs(pl, d, '}');
        pl->p++;
        return d;
    }
    if (c == '(') {
        NSMutableArray *a = [NSMutableArray array];
        pl->p++;
        pl_skip(pl);
        if (pl->p < pl->n && pl->s[pl->p] == ')') {
            pl->p++;
            return a;
        }
        for (;;) {
            [a addObject:pl_object(pl)];
            pl_skip(pl);
            if (pl->p < pl->n && pl->s[pl->p] == ',') {
                pl->p++;
                pl_skip(pl);
                if (pl->p < pl->n && pl->s[pl->p] == ')') {
                    pl->p++;
                    break;
                }
                continue;
            }
            pl_expect(pl, ')', "',' or ')' is necessary in an array");
            break;
        }
        return a;
    }
    if (c == '<') {
        NSMutableData *d = [NSMutableData dataWithCapacity:0];
        pl->p++;
        for (;;) {
            int hi, lo;
            unsigned char byte;
            pl_skip(pl);
            if (pl->p >= pl->n)
                pl_error(pl, "data does not end");
            if (pl->s[pl->p] == '>') {
                pl->p++;
                break;
            }
            hi = hex_value(pl->s[pl->p]);
            lo = pl->p + 1 < pl->n ? hex_value(pl->s[pl->p + 1]) : -1;
            if (hi < 0 || lo < 0)
                pl_error(pl, "data has a character that is not hexadecimal");
            byte = (unsigned char)(hi * 16 + lo);
            [d appendBytes:&byte length:1];
            pl->p += 2;
        }
        return d;
    }
    return pl_string(pl);
}

@implementation NSString (NSExtendedStringPListParsing)

/* Parse the string as a property list. Raise NSParseErrorException if
 * the string is not a property list. */
- propertyList
{
    struct plist pl;
    unichar *tofree = NULL;
    id r;
    pl.n = [self length];
    tofree = malloc((pl.n ? pl.n : 1) * sizeof(unichar));
    [self getCharacters:tofree range:NSMakeRangeLocal(0, pl.n)];
    pl.s = tofree;
    pl.p = 0;
    pl.line = 1;
    NS_DURING
    r = pl_object(&pl);
    pl_skip(&pl);
    if (pl.p < pl.n)
        pl_error(&pl, "unexpected text after the property list");
    NS_HANDLER
    free(tofree);
    [exception raise];
    NS_ENDHANDLER
    free(tofree);
    return r;
}

/* Parse the string as "key = value;" pairs (the format of .strings
 * files) and return the dictionary. */
- (NSDictionary *)propertyListFromStringsFileFormat
{
    struct plist pl;
    unichar *tofree;
    NSMutableDictionary *d = [NSMutableDictionary dictionary];
    pl.n = [self length];
    tofree = malloc((pl.n ? pl.n : 1) * sizeof(unichar));
    [self getCharacters:tofree range:NSMakeRangeLocal(0, pl.n)];
    pl.s = tofree;
    pl.p = 0;
    pl.line = 1;
    NS_DURING
    pl_pairs(&pl, d, 0);
    NS_HANDLER
    free(tofree);
    [exception raise];
    NS_ENDHANDLER
    free(tofree);
    return d;
}

@end

/* A buffer of characters that grows. */
struct dbuf {
    unichar *s;
    unsigned n;
    unsigned cap;
};

/* Add n characters to the buffer. */
static void
db_add(struct dbuf *b, const unichar *s, unsigned n)
{
    if (b->n + n > b->cap) {
        b->cap = (b->n + n) * 2 + 16;
        b->s = realloc(b->s, b->cap * sizeof(unichar));
    }
    memcpy(b->s + b->n, s, n * sizeof(unichar));
    b->n += n;
}

/* Add a C string to the buffer. */
static void
db_addc(struct dbuf *b, const char *s)
{
    while (*s) {
        unichar c = (unsigned char)*s++;
        db_add(b, &c, 1);
    }
}

/* Add the characters of the string to the buffer. */
static void
db_adds(struct dbuf *b, NSString *s)
{
    unsigned n = [s length];
    unichar *t = malloc((n ? n : 1) * sizeof(unichar));
    [s getCharacters:t range:NSMakeRangeLocal(0, n)];
    db_add(b, t, n);
    free(t);
}

/* Add 4 spaces for each indent level. */
static void
db_indent(struct dbuf *b, unsigned level)
{
    while (level--)
        db_addc(b, "    ");
}

/* Add the string as a word, or with quotes and escapes when it is not a
 * word. */
static void
db_string(struct dbuf *b, NSString *str)
{
    unsigned n = [str length], i;
    unichar *t = malloc((n ? n : 1) * sizeof(unichar));
    BOOL word = n > 0;
    [str getCharacters:t range:NSMakeRangeLocal(0, n)];
    for (i = 0; i < n && word; i++)
        if (!word_char(t[i]))
            word = NO;
    if (word) {
        db_add(b, t, n);
        free(t);
        return;
    }
    db_addc(b, "\"");
    for (i = 0; i < n; i++) {
        unichar c = t[i];
        char esc[8];
        if (c == '"' || c == '\\') {
            esc[0] = '\\';
            esc[1] = (char)c;
            esc[2] = 0;
            db_addc(b, esc);
        } else if (c == '\n') {
            db_addc(b, "\\n");
        } else if (c == '\t') {
            db_addc(b, "\\t");
        } else if (c < 0x20 || c == 0x7f) {
            snprintf(esc, sizeof(esc), "\\%03o", c);
            db_addc(b, esc);
        } else if (c > 0xff) {
            snprintf(esc, sizeof(esc), "\\U%04x", c);
            db_addc(b, esc);
        } else {
            db_add(b, &c, 1);
        }
    }
    db_addc(b, "\"");
    free(t);
}

/* Add the property list text of obj, indented at level. */
static void
db_object(struct dbuf *b, id obj, unsigned level)
{
    if ([obj isKindOfClass:[NSString class]]) {
        db_string(b, obj);
    } else if ([obj isKindOfClass:[NSArray class]]) {
        unsigned i, n = [obj count];
        db_addc(b, "(");
        for (i = 0; i < n; i++) {
            if (i)
                db_addc(b, ", ");
            db_object(b, [obj objectAtIndex:i], level);
        }
        db_addc(b, ")");
    } else if ([obj isKindOfClass:[NSDictionary class]]) {
        NSEnumerator *e = [obj keyEnumerator];
        id key;
        db_addc(b, "{\n");
        while ((key = [e nextObject]) != nil) {
            db_indent(b, level + 1);
            db_object(b, key, level + 1);
            db_addc(b, " = ");
            db_object(b, [obj objectForKey:key], level + 1);
            db_addc(b, ";\n");
        }
        db_indent(b, level);
        db_addc(b, "}");
    } else if (obj == nil) {
        db_addc(b, "\"\"");
    } else {
        db_adds(b, [obj description]);
    }
}

/* Return the autoreleased property list text of obj, indented at
 * level. */
NSString *
_NSDescription(id obj, unsigned level)
{
    struct dbuf b = {NULL, 0, 0};
    NSString *r;
    db_object(&b, obj, level);
    r = _NSStringWithChars(b.s, b.n);
    free(b.s);
    return r;
}

@implementation NSDictionary (NSExtendedPListASCII)

/* Return the dictionary as "key = value;" lines (the format of .strings
 * files). */
- (NSString *)descriptionInStringsFileFormat
{
    struct dbuf b = {NULL, 0, 0};
    NSEnumerator *e = [self keyEnumerator];
    NSString *r;
    id key;
    while ((key = [e nextObject]) != nil) {
        db_object(&b, key, 0);
        db_addc(&b, " = ");
        db_object(&b, [self objectForKey:key], 0);
        db_addc(&b, ";\n");
    }
    r = _NSStringWithChars(b.s, b.n);
    free(b.s);
    return r;
}

@end
