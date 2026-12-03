/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Objects that hold one C value (NSValue) or one number (NSNumber). */
#ifndef _FOUNDATION_NSVALUE_H_
#define _FOUNDATION_NSVALUE_H_

#import <foundation/NSObject.h>

@class NSString;

@interface NSValue : NSObject <NSCopying>
+ (NSValue *)value:(const void *)value withObjCType:(const char *)type;
- (void)getValue:(void *)value;
- (const char *)objCType;
@end

@interface NSValue (NSValueOtherTypes)
+ (NSValue *)valueWithNonretainedObject:anObject;
- nonretainedObjectValue;
+ (NSValue *)valueWithPointer:(void *)pointer;
- (void *)pointerValue;
@end

@interface NSNumber : NSValue
+ (NSNumber *)numberWithChar:(char)value;
+ (NSNumber *)numberWithUnsignedChar:(unsigned char)value;
+ (NSNumber *)numberWithShort:(short)value;
+ (NSNumber *)numberWithUnsignedShort:(unsigned short)value;
+ (NSNumber *)numberWithInt:(int)value;
+ (NSNumber *)numberWithUnsignedInt:(unsigned int)value;
+ (NSNumber *)numberWithLong:(long)value;
+ (NSNumber *)numberWithUnsignedLong:(unsigned long)value;
+ (NSNumber *)numberWithLongLong:(long long)value;
+ (NSNumber *)numberWithUnsignedLongLong:(unsigned long long)value;
+ (NSNumber *)numberWithFloat:(float)value;
+ (NSNumber *)numberWithDouble:(double)value;
+ (NSNumber *)numberWithBool:(BOOL)value;
- (char)charValue;
- (unsigned char)unsignedCharValue;
- (short)shortValue;
- (unsigned short)unsignedShortValue;
- (int)intValue;
- (unsigned int)unsignedIntValue;
- (long)longValue;
- (unsigned long)unsignedLongValue;
- (long long)longLongValue;
- (unsigned long long)unsignedLongLongValue;
- (float)floatValue;
- (double)doubleValue;
- (BOOL)boolValue;
- (NSString *)stringValue;
- (NSComparisonResult)compare:(NSNumber *)otherNumber;
@end

#endif /* _FOUNDATION_NSVALUE_H_ */
