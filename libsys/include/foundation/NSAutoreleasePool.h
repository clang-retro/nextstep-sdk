/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Pools of objects that get a release later (autorelease). */
#ifndef _FOUNDATION_NSAUTORELEASEPOOL_H_
#define _FOUNDATION_NSAUTORELEASEPOOL_H_

#import <foundation/NSObject.h>

@interface NSAutoreleasePool : NSObject {
  @private
    unsigned lastStack;
    NSAutoreleasePool *parentPool;
    unsigned countToBeReleased;
    unsigned maxToBeReleased;
    id *toBeFreed;
}
+ (void)addObject:anObject;
- (void)addObject:anObject;
+ (void)enableDoubleReleaseCheck:(BOOL)enable;
+ (void)enableRelease:(BOOL)enable;
+ (void)setPoolCountThreshhold:(unsigned)thrash;
@end

#endif /* _FOUNDATION_NSAUTORELEASEPOOL_H_ */
