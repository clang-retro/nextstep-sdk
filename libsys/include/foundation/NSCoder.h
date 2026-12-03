/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * NSCoder: the abstract class that writes objects and C values to an
 * archive and reads them again. NSArchiver and NSUnarchiver are the
 * subclasses.
 */
#ifndef _FOUNDATION_NSCODER_H_
#define _FOUNDATION_NSCODER_H_

#import <foundation/NSString.h>

@class NSData;

@interface NSCoder : NSObject
- (void)encodeValueOfObjCType:(const char *)type at:(const void *)addr;
- (void)encodeDataObject:(NSData *)data;
- (void)decodeValueOfObjCType:(const char *)type at:(void *)data;
- (NSData *)decodeDataObject;
- (unsigned)versionForClassName:(NSString *)className;
@end

@interface NSCoder (NSExtendedCoder)
- (void)encodeObject:object;
- (void)encodePropertyList:plist;
- (void)encodeRootObject:rootObject;
- (void)encodeBycopyObject:anObject;
- (void)encodeConditionalObject:object;
- (void)encodeValuesOfObjCTypes:(const char *)types, ...;
- (void)encodeArrayOfObjCType:(const char *)type count:(unsigned)count at:(const void *)array;
- decodeObject;
- decodePropertyList;
- (void)decodeValuesOfObjCTypes:(const char *)types, ...;
- (void)decodeArrayOfObjCType:(const char *)itemType count:(unsigned)count at:(void *)array;
- (void)setObjectZone:(NSZone *)zone;
- (NSZone *)objectZone;
- (unsigned)systemVersion;
@end

#endif /* _FOUNDATION_NSCODER_H_ */
