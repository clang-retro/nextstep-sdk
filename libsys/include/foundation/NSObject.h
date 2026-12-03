/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The root class NSObject, the basic protocols, the allocation functions
 * and the reference count functions.
 */
#ifndef _FOUNDATION_NSOBJECT_H_
#define _FOUNDATION_NSOBJECT_H_

#import <foundation/NSZone.h>
#import <objc/objc-class.h>
#import <stdarg.h>

@class NSInvocation;
@class NSMethodSignature;
@class NSCoder;
@class NSString;
@class NSEnumerator;
@class Protocol;

@protocol NSObject
- (BOOL)isEqual:object;
- (unsigned)hash;
- superclass;
- (Class)class;
- self;
- (NSZone *)zone;
- perform:(SEL)aSelector;
- perform:(SEL)aSelector withObject:object;
- perform:(SEL)aSelector withObject:object1 withObject:object2;
- (BOOL)isProxy;
- (BOOL)isKindOfClass:(Class)aClass;
- (BOOL)isMemberOfClass:(Class)aClass;
- (BOOL)conformsToProtocol:(Protocol *)aProtocol;
- (BOOL)respondsToSelector:(SEL)aSelector;
- retain;
- (oneway void)release;
- autorelease;
- (unsigned)retainCount;
@end

@protocol NSCopying
- copyWithZone:(NSZone *)zone;
- copy;
@end

@protocol NSMutableCopying
- mutableCopyWithZone:(NSZone *)zone;
- mutableCopy;
@end

@protocol NSCoding
- (void)encodeWithCoder:(NSCoder *)aCoder;
- initWithCoder:(NSCoder *)aDecoder;
@end

__attribute__((objc_root_class))
@interface NSObject<NSObject, NSCoding> {
    Class isa;
}
+ initialize;
+ load;
- init;
- (void)dealloc;
+ new;
+ allocWithZone:(NSZone *)zone;
+ alloc;
+ superclass;
+ (Class)class;
+ (void)poseAsClass:(Class)aClass;
+ (BOOL)instancesRespondToSelector:(SEL)aSelector;
+ (BOOL)conformsToProtocol:(Protocol *)protocol;
- (IMP)methodForSelector:(SEL)aSelector;
+ (IMP)instanceMethodForSelector:(SEL)aSelector;
+ (int)version;
+ (void)setVersion:(int)aVersion;
- (void)doesNotRecognizeSelector:(SEL)aSelector;
- (void)forwardInvocation:(NSInvocation *)anInvocation;
- (NSMethodSignature *)methodSignatureForSelector:(SEL)aSelector;
- (NSString *)description;
+ (NSString *)description;
- (Class)classForCoder;
- replacementObjectForCoder:(NSCoder *)aCoder;
- awakeAfterUsingCoder:(NSCoder *)aDecoder;
@end

#ifdef __cplusplus
extern "C" {
#endif
NSObject *NSAllocateObject(Class aClass, unsigned extraBytes, NSZone *zone);
void NSDeallocateObject(NSObject *object);
NSObject *NSCopyObject(NSObject *object, unsigned extraBytes, NSZone *zone);
BOOL NSShouldRetainWithZone(NSObject *anObject, NSZone *requestedZone);
void NSIncrementExtraRefCount(id object);
BOOL NSDecrementExtraRefCountWasZero(id object);
#ifdef __cplusplus
}
#endif

typedef enum _NSComparisonResult {
    NSOrderedAscending = -1,
    NSOrderedSame,
    NSOrderedDescending
} NSComparisonResult;

enum { NSNotFound = 0x7fffffff };

#define obsolete

#endif /* _FOUNDATION_NSOBJECT_H_ */
