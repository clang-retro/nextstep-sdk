/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * NSLog, the property list conversions, NSEnumerator and the Foundation
 * methods of the class Object.
 */
#ifndef _FOUNDATION_NSUTILITIES_H_
#define _FOUNDATION_NSUTILITIES_H_

#import <foundation/NSDictionary.h>
#import <foundation/NSString.h>
#import <objc/Object.h>

#ifdef __cplusplus
extern "C" {
#endif
void NSLog(NSString *format, ...);
void NSLogv(NSString *format, va_list args);
#ifdef __cplusplus
}
#endif

@interface NSString (NSExtendedStringPListParsing)
- propertyList;
- (NSDictionary *)propertyListFromStringsFileFormat;
@end

@interface NSDictionary (NSExtendedPListASCII)
- (NSString *)descriptionInStringsFileFormat;
@end

@interface NSEnumerator : NSObject
- nextObject;
@end

@interface Object (NSCompatibility)
- (BOOL)respondsToSelector:(SEL)sel;
- (BOOL)conformsToProtocol:protocol;
- (BOOL)isKindOfClass:(Class)cls;
- (BOOL)isMemberOfClass:(Class)cls;
- perform:(SEL)sel withObject:object;
- perform:(SEL)sel withObject:object1 withObject:object2;
- retain;
- (unsigned)retainCount;
- (void)release;
- autorelease;
+ allocWithZone:(NSZone *)zone;
- copyWithZone:(NSZone *)zone;
- (void)dealloc;
+ poseAsClass:(Class)cls;
+ (BOOL)instancesRespondToSelector:(SEL)sel;
- (IMP)methodForSelector:(SEL)sel;
+ (IMP)instanceMethodForSelector:(SEL)sel;
- (void)doesNotRecognizeSelector:(SEL)sel;
@end

#endif /* _FOUNDATION_NSUTILITIES_H_ */
