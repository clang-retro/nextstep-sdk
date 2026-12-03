/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Ordered collections of objects. */
#ifndef _FOUNDATION_NSARRAY_H_
#define _FOUNDATION_NSARRAY_H_

#import <foundation/NSObject.h>
#import <foundation/NSRange.h>
#import <foundation/NSUtilities.h>

@class NSString;
@class NSEnumerator;

@interface NSArray : NSObject <NSCopying, NSMutableCopying>
- (unsigned)count;
- objectAtIndex:(unsigned)index;
@end

@interface NSArray (NSExtendedArray)
- (unsigned)indexOfObjectIdenticalTo:anObject;
- (unsigned)indexOfObject:anObject;
- (BOOL)containsObject:anObject;
- (BOOL)isEqualToArray:(NSArray *)otherArray;
- lastObject;
- (void)makeObjectsPerform:(SEL)aSelector;
- (void)makeObjectsPerform:(SEL)aSelector withObject:argument;
- (NSArray *)sortedArrayUsingSelector:(SEL)comparator;
- (NSArray *)sortedArrayUsingFunction:(int (*)(id, id, void *))comparator context:(void *)context;
- (NSString *)componentsJoinedByString:(NSString *)separator;
- firstObjectCommonWithArray:(NSArray *)otherArray;
- (NSArray *)subarrayWithRange:(NSRange)range;
- (NSEnumerator *)objectEnumerator;
- (NSEnumerator *)reverseObjectEnumerator;
- (NSString *)description;
- (NSString *)descriptionWithIndent:(unsigned)level;
@end

@interface NSMutableArray : NSArray
- (void)addObject:anObject;
- (void)replaceObjectAtIndex:(unsigned)index withObject:anObject;
- (void)removeLastObject;
- (void)insertObject:anObject atIndex:(unsigned)index;
- (void)removeObjectAtIndex:(unsigned)index;
@end

@interface NSMutableArray (NSExtendedMutableArray)
- (void)removeObjectIdenticalTo:anObject;
- (void)removeObject:anObject;
- (void)removeAllObjects;
- (void)addObjectsFromArray:(NSArray *)otherArray;
- (void)removeObjectsFromIndices:(unsigned *)indices numIndices:(unsigned)count;
- (void)removeObjectsInArray:(NSArray *)otherArray;
- (void)sortUsingFunction:(int (*)(id, id, void *))compare context:(void *)context;
@end

@interface NSArray (NSArrayCreation)
+ allocWithZone:(NSZone *)zone;
+ array;
+ arrayWithObject:anObject;
+ arrayWithObjects:firstObj, ...;
- initWithObjects:(id *)objects count:(unsigned)count;
- initWithObjects:firstObj, ...;
- initWithArray:(NSArray *)array;
@end

@interface NSMutableArray (NSMutableArrayCreation)
+ allocWithZone:(NSZone *)zone;
+ arrayWithCapacity:(unsigned)numItems;
- initWithCapacity:(unsigned)numItems;
@end

#endif /* _FOUNDATION_NSARRAY_H_ */
