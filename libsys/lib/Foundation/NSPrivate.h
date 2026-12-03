/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Private declarations that the Foundation sources share. Programs do not
 * use this file.
 */
#ifndef _FOUNDATION_NSPRIVATE_H_
#define _FOUNDATION_NSPRIVATE_H_

#import <foundation/NSArray.h>
#import <foundation/NSAutoreleasePool.h>
#import <foundation/NSCharacterSet.h>
#import <foundation/NSCoder.h>
#import <foundation/NSData.h>
#import <foundation/NSDate.h>
#import <foundation/NSDictionary.h>
#import <foundation/NSException.h>
#import <foundation/NSObjCRuntime.h>
#import <foundation/NSObject.h>
#import <foundation/NSPathUtilities.h>
#import <foundation/NSRange.h>
#import <foundation/NSScanner.h>
#import <foundation/NSString.h>
#import <foundation/NSUtilities.h>
#import <foundation/NSValue.h>
#import <objc/objc-runtime.h>

/* Return the range {location, length}. NEXTSTEP 3.3 has no
 * NSMakeRange. */
static inline NSRange
NSMakeRangeLocal(unsigned location, unsigned length)
{
    NSRange r;
    r.location = location;
    r.length = length;
    return r;
}

/* The concrete string classes (NSString.m). */
@interface _NSUString : NSString {
  @public
    unichar *chars;
    unsigned len;
    BOOL freeWhenDone;
}
@end

@interface _NSMutableUString : NSMutableString {
  @public
    unichar *chars;
    unsigned len;
    unsigned cap;
}
@end

@interface NSArray (NSPrivateCreation)
/* Return a new immutable array with the objects of m. */
+ arrayWithArrayLocal:(NSArray *)m;
@end

/* Make a new string (retain count 1) with a copy of the n characters at
 * s. */
NSString *_NSNewString(const unichar *s, unsigned n);

/* Make an autoreleased string with a copy of the n characters at s. */
NSString *_NSStringWithChars(const unichar *s, unsigned n);

/* Put the characters of the formatted string in a new buffer (from
 * malloc) and its length in *n. %@ writes the description of an
 * object. */
unichar *_NSFormat(NSString *format, va_list args, unsigned *n);

/* Return the autoreleased string for the description of obj, indented
 * at level (for property lists). */
NSString *_NSDescription(id obj, unsigned level);

/* Raise exception name with a reason made from the printf format. */
void _NSRaise(NSString *name, const char *format, ...) __attribute__((noreturn));

/* Return a buffer of size bytes that is freed when the current
 * autorelease pool is released. */
void *_NSAutoreleasedBuffer(unsigned size);

/* Find the size and the alignment of the Objective-C type encoding at
 * *t, and move *t after it. Return 0 for a type that is not known. */
unsigned _NSTypeSize(const char **t, unsigned *align);

/* The map from Latin-1 / the default C string encoding to Unicode is
 * the identity for 0 to 255. */
#define NS_MAX_CSTRING_CHAR 0xff

#endif /* _FOUNDATION_NSPRIVATE_H_ */
