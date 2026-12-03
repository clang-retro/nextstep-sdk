/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Strings. NSString is immutable and NSMutableString is mutable. The
 * characters are Unicode (unichar). The "CString" methods use the
 * default 8-bit encoding. @"..." makes an NXConstantString.
 */
#ifndef _FOUNDATION_NSSTRING_H_
#define _FOUNDATION_NSSTRING_H_

#import <foundation/NSObject.h>
#import <foundation/NSRange.h>
#import <limits.h>

typedef unsigned short unichar;

@class NSData;
@class NSArray;
@class NSCharacterSet;

#define NSMaximumStringLength (INT_MAX - 1)
#define NSHashStringLength 63

enum {
    NSCaseInsensitiveSearch = 1,
    NSLiteralSearch = 2,
    NSBackwardsSearch = 4,
    NSAnchoredSearch = 8
};

typedef enum _NSStringEncoding {
    NSUnicodeStringEncoding = 0,
    NSASCIIStringEncoding,
    NSNEXTSTEPStringEncoding,
    NSEUCStringEncoding,
    NSUTFStringEncoding,
    NSISOLatin1StringEncoding,
    NSSymbolStringEncoding,
    NSNonLossyASCIIStringEncoding
} NSStringEncoding;

@interface NSString : NSObject <NSCopying, NSMutableCopying>
- (unsigned int)length;
- (unichar)characterAtIndex:(unsigned)index;
@end

@interface NSString (NSStringExtensionMethods)
- (void)getCharacters:(unichar *)buffer;
- (void)getCharacters:(unichar *)buffer range:(NSRange)aRange;
- (NSString *)substringFromIndex:(unsigned)from;
- (NSString *)substringToIndex:(unsigned)to;
- (NSString *)substringFromRange:(NSRange)range;
- (BOOL)isEqualToString:(NSString *)aString;
- (NSComparisonResult)compare:(NSString *)obj;
- (NSComparisonResult)compare:(NSString *)obj options:(unsigned)mask;
- (NSComparisonResult)compare:(NSString *)obj options:(unsigned)mask range:(NSRange)compareRange;
- (BOOL)hasPrefix:(NSString *)aString;
- (BOOL)hasSuffix:(NSString *)aString;
- (NSRange)rangeOfString:(NSString *)aString;
- (NSRange)rangeOfString:(NSString *)aString options:(unsigned)mask;
- (NSRange)rangeOfString:(NSString *)aString options:(unsigned)mask range:(NSRange)searchRange;
- (NSRange)rangeOfCharacterFromSet:(NSCharacterSet *)aSet;
- (NSRange)rangeOfCharacterFromSet:(NSCharacterSet *)aSet options:(unsigned int)mask;
- (NSRange)rangeOfCharacterFromSet:(NSCharacterSet *)aSet
                           options:(unsigned int)mask
                             range:(NSRange)searchRange;
- (NSRange)rangeOfComposedCharacterSequenceAtIndex:(unsigned)index;
- (NSString *)stringByAppendingString:(NSString *)aString;
- (NSString *)stringByAppendingFormat:(NSString *)format, ...;
- (float)floatValue;
- (int)intValue;
- (NSArray *)componentsSeparatedByString:(NSString *)separator;
- (NSString *)commonPrefixWithString:(NSString *)aString options:(unsigned)mask;
- (NSString *)uppercaseString;
- (NSString *)lowercaseString;
- (NSString *)capitalizedString;
- (NSString *)description;
- copyWithZone:(NSZone *)zone;
- mutableCopyWithZone:(NSZone *)zone;
- (BOOL)isEqual:otherObj;
- (unsigned)hash;
- (NSStringEncoding)fastestEncoding;
- (NSStringEncoding)smallestEncoding;
- (NSData *)dataUsingEncoding:(NSStringEncoding)encoding allowLossyConversion:(BOOL)lossy;
- (NSData *)dataUsingEncoding:(NSStringEncoding)encoding;
- (BOOL)canBeConvertedToEncoding:(NSStringEncoding)encoding;
- (const char *)cString;
- (unsigned)cStringLength;
- (void)getCString:(char *)bytes;
- (void)getCString:(char *)bytes maxLength:(unsigned)maxLength;
- (void)getCString:(char *)bytes
         maxLength:(unsigned)maxLength
             range:(NSRange)aRange
    remainingRange:(NSRange *)leftoverRange;
+ (NSStringEncoding)defaultCStringEncoding;
+ (NSString *)stringWithCharacters:(const unichar *)characters length:(unsigned)length;
+ (NSString *)stringWithCString:(const char *)bytes length:(unsigned)length;
+ (NSString *)stringWithCString:(const char *)bytes;
+ (NSString *)stringWithFormat:(NSString *)format, ...;
- init;
- initWithCharactersNoCopy:(unichar *)characters
                    length:(unsigned)length
              freeWhenDone:(BOOL)freeBuffer;
- initWithCharacters:(const unichar *)characters length:(unsigned)length;
- initWithCStringNoCopy:(char *)bytes length:(unsigned)length freeWhenDone:(BOOL)freeBuffer;
- initWithCString:(const char *)bytes length:(unsigned)length;
- initWithCString:(const char *)bytes;
- initWithString:(NSString *)aString;
- initWithFormat:(NSString *)format, ...;
- initWithFormat:(NSString *)format arguments:(va_list)argList;
- initWithData:(NSData *)data encoding:(NSStringEncoding)encoding;
- initWithContentsOfFile:(NSString *)path;
@end

@interface NSMutableString : NSString
- (void)replaceCharactersInRange:(NSRange)range withString:(NSString *)aString;
@end

@interface NSMutableString (NSMutableStringExtensionMethods)
- (void)insertString:(NSString *)aString atIndex:(unsigned)loc;
- (void)deleteCharactersInRange:(NSRange)range;
- (void)appendString:(NSString *)aString;
- (void)appendFormat:(NSString *)format, ...;
- (void)setString:(NSString *)aString;
+ (NSMutableString *)stringWithCapacity:(unsigned)capacity;
+ (NSMutableString *)stringWithCharacters:(const unichar *)characters length:(unsigned)length;
+ (NSMutableString *)stringWithCString:(const char *)bytes length:(unsigned)length;
+ (NSMutableString *)stringWithCString:(const char *)zeroTerminatedBytes;
+ (NSMutableString *)stringWithFormat:(NSString *)format, ...;
- initWithCapacity:(unsigned)capacity;
@end

#define NS_UNICHAR_IS_EIGHT_BIT 0

/* A string of 8-bit characters in the default encoding. */
@interface NSSimpleCString : NSString {
  @protected
    char *bytes;
    unsigned int numBytes;
}
@end

/* The class of the @"..." strings. */
@interface NXConstantString : NSSimpleCString
@end

#endif /* _FOUNDATION_NSSTRING_H_ */
