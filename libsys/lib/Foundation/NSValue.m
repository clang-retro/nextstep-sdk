/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * NSValue holds a copy of one C value with its Objective-C type
 * encoding. NSNumber holds one number of a C type.
 */
#import "NSPrivate.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

@interface _NSValue : NSValue {
    char *type;
    void *data;
    unsigned size;
}
- initWithBytes:(const void *)value objCType:(const char *)t size:(unsigned)n;
@end

/* The type of an NSNumber: the encoding character and the value. */
@interface _NSNumber : NSNumber {
  @public
    char type;
    union {
        long long ll;
        unsigned long long ull;
        double d;
    } v;
}
@end

/* The largest alignment of a member of a structure. */
#if defined(__m68k__)
#define MAX_ALIGN 2
#else
#define MAX_ALIGN 4
#endif

/* Find the size and the alignment of the type at *t, and move *t after
 * it. Return 0 for a type that is not known. */
unsigned
_NSTypeSize(const char **t, unsigned *align)
{
    const char *p = *t;
    unsigned size = 0, a = 1;
    /* Skip the qualifiers (const, in, out, bycopy, oneway). */
    while (*p && strchr("rnNoORV", *p))
        p++;
    switch (*p) {
    case 'c':
    case 'C':
        size = a = 1;
        p++;
        break;
    case 's':
    case 'S':
        size = a = 2;
        p++;
        break;
    case 'i':
    case 'I':
    case 'l':
    case 'L':
    case 'f':
    case '@':
    case '#':
    case ':':
    case '*':
        size = a = 4;
        p++;
        break;
    case 'q':
    case 'Q':
    case 'd':
        size = 8;
        a = 4;
        p++;
        break;
    case '^':
        p++;
        {
            unsigned ia;
            _NSTypeSize(&p, &ia);
        }
        size = a = 4;
        break;
    case '[': {
        unsigned n = (unsigned)strtoul(p + 1, (char **)&p, 10), es;
        es = _NSTypeSize(&p, &a);
        size = n * es;
        if (*p == ']')
            p++;
        break;
    }
    case '{':
    case '(': {
        char close = *p == '{' ? '}' : ')';
        int is_union = *p == '(';
        p++;
        while (*p && *p != '=' && *p != close)
            p++;
        if (*p == '=')
            p++;
        while (*p && *p != close) {
            unsigned ma, ms = _NSTypeSize(&p, &ma);
            if (!ms)
                return 0;
            if (ma > MAX_ALIGN)
                ma = MAX_ALIGN;
            if (ma > a)
                a = ma;
            if (is_union) {
                if (ms > size)
                    size = ms;
            } else {
                size = (size + ma - 1) / ma * ma + ms;
            }
        }
        if (*p == close)
            p++;
        size = (size + a - 1) / a * a;
        break;
    }
    default:
        return 0;
    }
    *t = p;
    *align = a;
    return size;
}

@implementation NSValue

/* Return a new value with a copy of the value of the C type. */
+ (NSValue *)value:(const void *)value withObjCType:(const char *)type
{
    const char *t = type;
    unsigned a, n = _NSTypeSize(&t, &a);
    if (!n)
        _NSRaise(NSInvalidArgumentException, "value:withObjCType: type %s is not known",
                 type ? type : "(null)");
    return [[[_NSValue alloc] initWithBytes:value objCType:type size:n] autorelease];
}

/* Subclasses implement it. */
- (void)getValue:(void *)value
{
    (void)value;
    _NSRaise(NSInvalidArgumentException, "%s must implement getValue:", isa->name);
}

/* Subclasses implement it. */
- (const char *)objCType
{
    _NSRaise(NSInvalidArgumentException, "%s must implement objCType", isa->name);
}

/* Return self: a value does not change. */
- copyWithZone:(NSZone *)zone
{
    (void)zone;
    return [self retain];
}

@end

@implementation NSValue (NSValueOtherTypes)

/* Return a new value with anObject (not retained). */
+ (NSValue *)valueWithNonretainedObject:anObject
{
    return [self value:&anObject withObjCType:"@"];
}

/* Return the object of the value. */
- nonretainedObjectValue
{
    id o = nil;
    [self getValue:&o];
    return o;
}

/* Return a new value with pointer. */
+ (NSValue *)valueWithPointer:(void *)pointer
{
    return [self value:&pointer withObjCType:"^v"];
}

/* Return the pointer of the value. */
- (void *)pointerValue
{
    void *p = NULL;
    [self getValue:&p];
    return p;
}

@end

@implementation _NSValue

/* Initialize with a copy of n bytes of value and the type t. */
- initWithBytes:(const void *)value objCType:(const char *)t size:(unsigned)n
{
    type = malloc(strlen(t) + 1);
    strcpy(type, t);
    data = malloc(n ? n : 1);
    memcpy(data, value, n);
    size = n;
    return self;
}

/* Free the copy. */
- (void)dealloc
{
    free(type);
    free(data);
    [super dealloc];
}

/* Copy the value to value. */
- (void)getValue:(void *)value
{
    memcpy(value, data, size);
}

/* Return the type encoding. */
- (const char *)objCType
{
    return type;
}

/* Return YES if anObject is a value with the same type and bytes. */
- (BOOL)isEqual:anObject
{
    if (anObject == self)
        return YES;
    if (![anObject isKindOfClass:[_NSValue class]])
        return NO;
    return !strcmp(type, ((_NSValue *)anObject)->type) && size == ((_NSValue *)anObject)->size &&
           !memcmp(data, ((_NSValue *)anObject)->data, size);
}

/* Return a hash of the bytes. */
- (unsigned)hash
{
    unsigned h = size, i;
    for (i = 0; i < size; i++)
        h = h * 33 + ((unsigned char *)data)[i];
    return h;
}

/* Return the bytes in hexadecimal. */
- (NSString *)description
{
    return [[NSData dataWithBytes:data length:size] description];
}

@end

/* Make a new autoreleased number of type t. */
static _NSNumber *
new_number(char t)
{
    _NSNumber *n = [[[_NSNumber alloc] init] autorelease];
    n->type = t;
    return n;
}

/* Return YES if t is a floating point type. */
static BOOL
is_float(char t)
{
    return t == 'f' || t == 'd';
}

/* Return YES if t is an unsigned type. */
static BOOL
is_unsigned(char t)
{
    return t == 'C' || t == 'S' || t == 'I' || t == 'L' || t == 'Q';
}

@implementation NSNumber

/* Return a number with a char. */
+ (NSNumber *)numberWithChar:(char)value
{
    _NSNumber *n = new_number('c');
    n->v.ll = value;
    return n;
}

/* Return a number with an unsigned char. */
+ (NSNumber *)numberWithUnsignedChar:(unsigned char)value
{
    _NSNumber *n = new_number('C');
    n->v.ull = value;
    return n;
}

/* Return a number with a short. */
+ (NSNumber *)numberWithShort:(short)value
{
    _NSNumber *n = new_number('s');
    n->v.ll = value;
    return n;
}

/* Return a number with an unsigned short. */
+ (NSNumber *)numberWithUnsignedShort:(unsigned short)value
{
    _NSNumber *n = new_number('S');
    n->v.ull = value;
    return n;
}

/* Return a number with an int. */
+ (NSNumber *)numberWithInt:(int)value
{
    _NSNumber *n = new_number('i');
    n->v.ll = value;
    return n;
}

/* Return a number with an unsigned int. */
+ (NSNumber *)numberWithUnsignedInt:(unsigned int)value
{
    _NSNumber *n = new_number('I');
    n->v.ull = value;
    return n;
}

/* Return a number with a long. */
+ (NSNumber *)numberWithLong:(long)value
{
    _NSNumber *n = new_number('l');
    n->v.ll = value;
    return n;
}

/* Return a number with an unsigned long. */
+ (NSNumber *)numberWithUnsignedLong:(unsigned long)value
{
    _NSNumber *n = new_number('L');
    n->v.ull = value;
    return n;
}

/* Return a number with a long long. */
+ (NSNumber *)numberWithLongLong:(long long)value
{
    _NSNumber *n = new_number('q');
    n->v.ll = value;
    return n;
}

/* Return a number with an unsigned long long. */
+ (NSNumber *)numberWithUnsignedLongLong:(unsigned long long)value
{
    _NSNumber *n = new_number('Q');
    n->v.ull = value;
    return n;
}

/* Return a number with a float. */
+ (NSNumber *)numberWithFloat:(float)value
{
    _NSNumber *n = new_number('f');
    n->v.d = value;
    return n;
}

/* Return a number with a double. */
+ (NSNumber *)numberWithDouble:(double)value
{
    _NSNumber *n = new_number('d');
    n->v.d = value;
    return n;
}

/* Return a number with a BOOL (a char). */
+ (NSNumber *)numberWithBool:(BOOL)value
{
    _NSNumber *n = new_number('c');
    n->v.ll = value ? 1 : 0;
    return n;
}

/* Return the value as a long long. */
- (long long)longLongValue
{
    _NSNumber *n = (_NSNumber *)self;
    return is_float(n->type) ? (long long)n->v.d : n->v.ll;
}

/* Return the value as an unsigned long long. */
- (unsigned long long)unsignedLongLongValue
{
    _NSNumber *n = (_NSNumber *)self;
    return is_float(n->type) ? (unsigned long long)n->v.d : n->v.ull;
}

/* Return the value as a double. */
- (double)doubleValue
{
    _NSNumber *n = (_NSNumber *)self;
    if (is_float(n->type))
        return n->v.d;
    return is_unsigned(n->type) ? (double)n->v.ull : (double)n->v.ll;
}

/* Return the value as a char. */
- (char)charValue
{
    return (char)[self longLongValue];
}

/* Return the value as an unsigned char. */
- (unsigned char)unsignedCharValue
{
    return (unsigned char)[self unsignedLongLongValue];
}

/* Return the value as a short. */
- (short)shortValue
{
    return (short)[self longLongValue];
}

/* Return the value as an unsigned short. */
- (unsigned short)unsignedShortValue
{
    return (unsigned short)[self unsignedLongLongValue];
}

/* Return the value as an int. */
- (int)intValue
{
    return (int)[self longLongValue];
}

/* Return the value as an unsigned int. */
- (unsigned int)unsignedIntValue
{
    return (unsigned int)[self unsignedLongLongValue];
}

/* Return the value as a long. */
- (long)longValue
{
    return (long)[self longLongValue];
}

/* Return the value as an unsigned long. */
- (unsigned long)unsignedLongValue
{
    return (unsigned long)[self unsignedLongLongValue];
}

/* Return the value as a float. */
- (float)floatValue
{
    return (float)[self doubleValue];
}

/* Return YES if the value is not 0. */
- (BOOL)boolValue
{
    return [self doubleValue] != 0.0;
}

/* Return the value as a string. */
- (NSString *)stringValue
{
    _NSNumber *n = (_NSNumber *)self;
    if (n->type == 'f')
        return [NSString stringWithFormat:@"%0.7g", n->v.d];
    if (n->type == 'd')
        return [NSString stringWithFormat:@"%0.16g", n->v.d];
    if (is_unsigned(n->type))
        return [NSString stringWithFormat:@"%llu", n->v.ull];
    return [NSString stringWithFormat:@"%lld", n->v.ll];
}

/* Return the value as a string. */
- (NSString *)description
{
    return [self stringValue];
}

/* Compare the values of the number and otherNumber. */
- (NSComparisonResult)compare:(NSNumber *)otherNumber
{
    _NSNumber *a = (_NSNumber *)self, *b = (_NSNumber *)otherNumber;
    if (is_float(a->type) || is_float(b->type)) {
        double x = [self doubleValue], y = [otherNumber doubleValue];
        return x < y ? NSOrderedAscending : x > y ? NSOrderedDescending : NSOrderedSame;
    }
    if (is_unsigned(a->type) && is_unsigned(b->type)) {
        unsigned long long x = a->v.ull, y = b->v.ull;
        return x < y ? NSOrderedAscending : x > y ? NSOrderedDescending : NSOrderedSame;
    }
    if (is_unsigned(a->type) && a->v.ull > 0x7fffffffffffffffULL)
        return NSOrderedDescending;
    if (is_unsigned(b->type) && b->v.ull > 0x7fffffffffffffffULL)
        return NSOrderedAscending;
    return a->v.ll < b->v.ll   ? NSOrderedAscending
           : a->v.ll > b->v.ll ? NSOrderedDescending
                               : NSOrderedSame;
}

/* Return YES if anObject is a number with the same value. */
- (BOOL)isEqual:anObject
{
    if (anObject == self)
        return YES;
    return [anObject isKindOfClass:[NSNumber class]] && [self compare:anObject] == NSOrderedSame;
}

/* Return a hash of the value (equal numbers have equal hashes). */
- (unsigned)hash
{
    double d = [self doubleValue];
    return (unsigned)(long long)d;
}

/* Return the type encoding. */
- (const char *)objCType
{
    static const char *types[] = {"c", "C", "s", "S", "i", "I", "l", "L", "q", "Q", "f", "d"};
    static const char codes[] = "cCsSiIlLqQfd";
    const char *p = strchr(codes, ((_NSNumber *)self)->type);
    return p ? types[p - codes] : "i";
}

/* Copy the value, in its C type, to value. */
- (void)getValue:(void *)value
{
    _NSNumber *n = (_NSNumber *)self;
    switch (n->type) {
    case 'c':
    case 'C':
        *(char *)value = (char)n->v.ll;
        break;
    case 's':
    case 'S':
        *(short *)value = (short)n->v.ll;
        break;
    case 'i':
    case 'I':
    case 'l':
    case 'L':
        *(int *)value = (int)n->v.ll;
        break;
    case 'f':
        *(float *)value = (float)n->v.d;
        break;
    case 'd':
        *(double *)value = n->v.d;
        break;
    default:
        *(long long *)value = n->v.ll;
        break;
    }
}

@end

@implementation _NSNumber
@end
