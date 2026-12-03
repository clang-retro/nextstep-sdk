/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The NSCoding methods of the Foundation classes. A class cluster
 * writes its public class (classForCoder), so that the reader makes an
 * object of the private class of the program that reads it.
 */
#import "NSPrivate.h"
#import <foundation/NSArchiver.h>

#include <stdlib.h>
#include <string.h>

/* NSObject.m refers to this symbol, so that the linker links this
 * file. */
char _NSCodingLink;

@implementation NSString (NSCoding)

/* Write the public class NSString. */
- (Class)classForCoder
{
    return [NSString class];
}

/* Write the length and the characters. */
- (void)encodeWithCoder:(NSCoder *)aCoder
{
    unsigned n = [self length];
    unichar *b = malloc((n ? n : 1) * sizeof(unichar));
    [self getCharacters:b range:NSMakeRangeLocal(0, n)];
    [aCoder encodeValueOfObjCType:@encode(unsigned) at:&n];
    [aCoder encodeArrayOfObjCType:@encode(unichar) count:n at:b];
    free(b);
}

/* Read the length and the characters. */
- initWithCoder:(NSCoder *)aDecoder
{
    unsigned n;
    unichar *b;
    [aDecoder decodeValueOfObjCType:@encode(unsigned) at:&n];
    b = malloc((n ? n : 1) * sizeof(unichar));
    [aDecoder decodeArrayOfObjCType:@encode(unichar) count:n at:b];
    return [self initWithCharactersNoCopy:b length:n freeWhenDone:YES];
}

@end

@implementation NSMutableString (NSCoding)

/* Write the public class NSMutableString. */
- (Class)classForCoder
{
    return [NSMutableString class];
}

@end

@implementation NSArray (NSCoding)

/* Write the public class NSArray. */
- (Class)classForCoder
{
    return [NSArray class];
}

/* Write the count and the objects. */
- (void)encodeWithCoder:(NSCoder *)aCoder
{
    unsigned n = [self count], i;
    [aCoder encodeValueOfObjCType:@encode(unsigned) at:&n];
    for (i = 0; i < n; i++)
        [aCoder encodeObject:[self objectAtIndex:i]];
}

/* Read the count and the objects. */
- initWithCoder:(NSCoder *)aDecoder
{
    unsigned n, i;
    id *objs;
    [aDecoder decodeValueOfObjCType:@encode(unsigned) at:&n];
    objs = malloc((n ? n : 1) * sizeof(id));
    for (i = 0; i < n; i++)
        [aDecoder decodeValueOfObjCType:@encode(id) at:&objs[i]];
    self = [self initWithObjects:objs count:n];
    for (i = 0; i < n; i++)
        [objs[i] release];
    free(objs);
    return self;
}

@end

@implementation NSMutableArray (NSCoding)

/* Write the public class NSMutableArray. */
- (Class)classForCoder
{
    return [NSMutableArray class];
}

@end

@implementation NSDictionary (NSCoding)

/* Write the public class NSDictionary. */
- (Class)classForCoder
{
    return [NSDictionary class];
}

/* Write the count, then each key and its value. */
- (void)encodeWithCoder:(NSCoder *)aCoder
{
    unsigned n = [self count];
    NSEnumerator *e = [self keyEnumerator];
    id key;
    [aCoder encodeValueOfObjCType:@encode(unsigned) at:&n];
    while ((key = [e nextObject]) != nil) {
        [aCoder encodeObject:key];
        [aCoder encodeObject:[self objectForKey:key]];
    }
}

/* Read the count, then each key and its value. */
- initWithCoder:(NSCoder *)aDecoder
{
    unsigned n, i;
    id *keys, *objs;
    [aDecoder decodeValueOfObjCType:@encode(unsigned) at:&n];
    keys = malloc((n ? n : 1) * sizeof(id));
    objs = malloc((n ? n : 1) * sizeof(id));
    for (i = 0; i < n; i++) {
        [aDecoder decodeValueOfObjCType:@encode(id) at:&keys[i]];
        [aDecoder decodeValueOfObjCType:@encode(id) at:&objs[i]];
    }
    self = [self initWithObjects:objs forKeys:keys count:n];
    for (i = 0; i < n; i++) {
        [keys[i] release];
        [objs[i] release];
    }
    free(keys);
    free(objs);
    return self;
}

@end

@implementation NSMutableDictionary (NSCoding)

/* Write the public class NSMutableDictionary. */
- (Class)classForCoder
{
    return [NSMutableDictionary class];
}

@end

@implementation NSData (NSCoding)

/* Write the public class NSData. */
- (Class)classForCoder
{
    return [NSData class];
}

/* Write the bytes as a data object. */
- (void)encodeWithCoder:(NSCoder *)aCoder
{
    [aCoder encodeDataObject:self];
}

/* Read the bytes. */
- initWithCoder:(NSCoder *)aDecoder
{
    NSData *d = [aDecoder decodeDataObject];
    return [self initWithBytes:[d bytes] length:[d length]];
}

@end

@implementation NSMutableData (NSCoding)

/* Write the public class NSMutableData. */
- (Class)classForCoder
{
    return [NSMutableData class];
}

@end

@implementation NSValue (NSCoding)

/* Write the public class NSValue. */
- (Class)classForCoder
{
    return [NSValue class];
}

/* Write the type and the value. */
- (void)encodeWithCoder:(NSCoder *)aCoder
{
    const char *type = [self objCType], *t = type;
    unsigned a, size = _NSTypeSize(&t, &a);
    void *b = malloc(size ? size : 1);
    [self getValue:b];
    [aCoder encodeValueOfObjCType:@encode(char *) at:&type];
    [aCoder encodeValueOfObjCType:type at:b];
    free(b);
}

/* Read the type and the value. */
- initWithCoder:(NSCoder *)aDecoder
{
    char *type = NULL;
    const char *t;
    unsigned a, size;
    void *b;
    NSValue *v;
    [aDecoder decodeValueOfObjCType:@encode(char *) at:&type];
    if (!type)
        _NSRaise(NSArchiverArchiveInconsistency, "NSValue: the archive has no type");
    t = type;
    size = _NSTypeSize(&t, &a);
    b = malloc(size ? size : 1);
    [aDecoder decodeValueOfObjCType:type at:b];
    v = [[NSValue value:b withObjCType:type] retain];
    free(b);
    free(type);
    [self release];
    return v;
}

@end

@implementation NSNumber (NSCoding)

/* Write the public class NSNumber. */
- (Class)classForCoder
{
    return [NSNumber class];
}

/* Read the type and the value, and return a number. */
- initWithCoder:(NSCoder *)aDecoder
{
    char *type = NULL;
    union {
        char c;
        short s;
        int i;
        long l;
        long long q;
        float f;
        double d;
    } u;
    NSNumber *n;
    [aDecoder decodeValueOfObjCType:@encode(char *) at:&type];
    if (!type)
        _NSRaise(NSArchiverArchiveInconsistency, "NSNumber: the archive has no type");
    [aDecoder decodeValueOfObjCType:type at:&u];
    switch (type[0]) {
    case 'c':
        n = [NSNumber numberWithChar:u.c];
        break;
    case 'C':
        n = [NSNumber numberWithUnsignedChar:(unsigned char)u.c];
        break;
    case 's':
        n = [NSNumber numberWithShort:u.s];
        break;
    case 'S':
        n = [NSNumber numberWithUnsignedShort:(unsigned short)u.s];
        break;
    case 'i':
        n = [NSNumber numberWithInt:u.i];
        break;
    case 'I':
        n = [NSNumber numberWithUnsignedInt:(unsigned)u.i];
        break;
    case 'l':
        n = [NSNumber numberWithLong:u.l];
        break;
    case 'L':
        n = [NSNumber numberWithUnsignedLong:(unsigned long)u.l];
        break;
    case 'q':
        n = [NSNumber numberWithLongLong:u.q];
        break;
    case 'Q':
        n = [NSNumber numberWithUnsignedLongLong:(unsigned long long)u.q];
        break;
    case 'f':
        n = [NSNumber numberWithFloat:u.f];
        break;
    case 'd':
        n = [NSNumber numberWithDouble:u.d];
        break;
    default:
        free(type);
        _NSRaise(NSArchiverArchiveInconsistency, "NSNumber: the archive has a bad type");
    }
    free(type);
    [self release];
    return [n retain];
}

@end

@implementation NSCharacterSet (NSCoding)

/* Write the public class NSCharacterSet. */
- (Class)classForCoder
{
    return [NSCharacterSet class];
}

/* Write the bitmap of the set. */
- (void)encodeWithCoder:(NSCoder *)aCoder
{
    [aCoder encodeDataObject:[self bitmapRepresentation]];
}

/* Read the bitmap of the set. */
- initWithCoder:(NSCoder *)aDecoder
{
    NSData *d = [aDecoder decodeDataObject];
    BOOL mutable = [self isKindOfClass:[NSMutableCharacterSet class]];
    NSCharacterSet *s = [NSCharacterSet characterSetWithBitmapRepresentation:d];
    [self release];
    return mutable ? [s mutableCopyWithZone:NULL] : [s retain];
}

@end

@implementation NSMutableCharacterSet (NSCoding)

/* Write the public class NSMutableCharacterSet. */
- (Class)classForCoder
{
    return [NSMutableCharacterSet class];
}

@end

@implementation NSException (NSCoding)

/* Write the name, the reason and the user information. */
- (void)encodeWithCoder:(NSCoder *)aCoder
{
    [aCoder encodeObject:[self exceptionName]];
    [aCoder encodeObject:[self exceptionReason]];
    [aCoder encodeObject:[self exceptionUserInfo]];
}

/* Read the name, the reason and the user information. */
- initWithCoder:(NSCoder *)aDecoder
{
    NSString *n = [aDecoder decodeObject];
    NSString *r = [aDecoder decodeObject];
    NSDictionary *u = [aDecoder decodeObject];
    return [self initWithName:n reason:r userInfo:u];
}

@end

@implementation NSDate (NSCoding)

/* Write the public class NSDate. */
- (Class)classForCoder
{
    return [NSDate class];
}

/* Write the time. */
- (void)encodeWithCoder:(NSCoder *)aCoder
{
    NSTimeInterval t = [self timeIntervalSinceReferenceDate];
    [aCoder encodeValueOfObjCType:@encode(double) at:&t];
}

/* Read the time. */
- initWithCoder:(NSCoder *)aDecoder
{
    NSTimeInterval t;
    [aDecoder decodeValueOfObjCType:@encode(double) at:&t];
    return [self initWithTimeIntervalSinceReferenceDate:t];
}

@end

@implementation NSCalendarDate (NSCoding)

/* Write the public class NSCalendarDate. */
- (Class)classForCoder
{
    return [NSCalendarDate class];
}

/* Write the time, the time zone and the format. */
- (void)encodeWithCoder:(NSCoder *)aCoder
{
    [aCoder encodeValueOfObjCType:@encode(double) at:&_timeIntervalSinceReferenceDate];
    [aCoder encodeObject:_timeZone];
    [aCoder encodeObject:_formatString];
}

/* Read the time, the time zone and the format. */
- initWithCoder:(NSCoder *)aDecoder
{
    NSTimeInterval t;
    [aDecoder decodeValueOfObjCType:@encode(double) at:&t];
    self = [self initWithTimeIntervalSinceReferenceDate:t];
    [self setTimeZone:[aDecoder decodeObject]];
    [self setCalendarFormat:[aDecoder decodeObject]];
    return self;
}

@end

@implementation NSTimeZone (NSCoding)

/* Write the public class NSTimeZone. */
- (Class)classForCoder
{
    return [NSTimeZone class];
}

/* Write the kind of the time zone and its values: 0 for the local time
 * zone, 1 for a named zone, 2 for a detail. */
- (void)encodeWithCoder:(NSCoder *)aCoder
{
    int kind;
    if (self == [NSTimeZone localTimeZone]) {
        kind = 0;
        [aCoder encodeValueOfObjCType:@encode(int) at:&kind];
    } else if ([self isKindOfClass:[NSTimeZoneDetail class]]) {
        NSTimeZoneDetail *d = (NSTimeZoneDetail *)self;
        int off = [d timeZoneSecondsFromGMT];
        char dst = [d isDaylightSavingTimeZone];
        kind = 2;
        [aCoder encodeValueOfObjCType:@encode(int) at:&kind];
        [aCoder encodeObject:[d timeZoneAbbreviation]];
        [aCoder encodeValueOfObjCType:@encode(int) at:&off];
        [aCoder encodeValueOfObjCType:@encode(char) at:&dst];
    } else {
        kind = 1;
        [aCoder encodeValueOfObjCType:@encode(int) at:&kind];
        [aCoder encodeObject:[self timeZoneName]];
    }
}

/* Read a time zone that encodeWithCoder: wrote. A named zone that the
 * system does not have becomes the default time zone. */
- initWithCoder:(NSCoder *)aDecoder
{
    int kind;
    NSTimeZone *z = nil;
    [aDecoder decodeValueOfObjCType:@encode(int) at:&kind];
    if (kind == 0) {
        z = [NSTimeZone localTimeZone];
    } else if (kind == 2) {
        NSString *abbr = [aDecoder decodeObject];
        int off;
        char dst;
        [aDecoder decodeValueOfObjCType:@encode(int) at:&off];
        [aDecoder decodeValueOfObjCType:@encode(char) at:&dst];
        z = [NSTimeZone timeZoneWithAbbreviation:abbr];
        if (!z || [(NSTimeZoneDetail *)z timeZoneSecondsFromGMT] != off)
            z = [NSTimeZone timeZoneForSecondsFromGMT:off];
    } else {
        z = [NSTimeZone timeZoneWithName:[aDecoder decodeObject]];
        if (!z)
            z = (NSTimeZone *)[NSTimeZone defaultTimeZone];
    }
    [self release];
    return [z retain];
}

@end
