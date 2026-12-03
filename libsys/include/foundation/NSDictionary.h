/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Collections of objects with keys. */
#ifndef _FOUNDATION_NSDICTIONARY_H_
#define _FOUNDATION_NSDICTIONARY_H_

#import <foundation/NSObject.h>

@class NSArray;
@class NSString;
@class NSEnumerator;

@interface NSDictionary : NSObject <NSCopying, NSMutableCopying>
- (unsigned)count;
- objectForKey:(NSString *)aKey;
- (NSEnumerator *)keyEnumerator;
@end

@interface NSDictionary (NSExtendedDictionary)
- (BOOL)isEqualToDictionary:(NSDictionary *)other;
- (NSString *)description;
- (NSString *)descriptionWithIndent:(unsigned)level;
- (NSArray *)allKeys;
- (NSArray *)allValues;
- (NSArray *)allKeysForObject:anObject;
- (BOOL)writeToFile:(NSString *)path atomically:(BOOL)useAuxiliaryFile;
- (NSEnumerator *)objectEnumerator;
@end

@interface NSMutableDictionary : NSDictionary
- (void)setObject:anObject forKey:(NSString *)aKey;
- (void)removeObjectForKey:(NSString *)aKey;
@end

@interface NSMutableDictionary (NSExtendedMutableDictionary)
- (void)removeAllObjects;
- (void)removeObjectsForKeys:(NSArray *)keyArray;
- (void)addEntriesFromDictionary:(NSDictionary *)otherDictionary;
@end

@interface NSDictionary (NSDictionaryCreation)
+ allocWithZone:(NSZone *)zone;
+ dictionary;
+ dictionaryWithObjects:(id *)objects forKeys:(NSString **)keys count:(unsigned)count;
+ dictionaryWithObjects:(NSArray *)objects forKeys:(NSArray *)keys;
- initWithObjects:(id *)objects forKeys:(NSString **)keys count:(unsigned)count;
- initWithDictionary:(NSDictionary *)otherDictionary;
- initWithContentsOfFile:(NSString *)path;
@end

@interface NSMutableDictionary (NSMutableDictionaryCreation)
+ allocWithZone:(NSZone *)zone;
+ dictionaryWithCapacity:(unsigned)numItems;
- initWithCapacity:(unsigned)numItems;
@end

#endif /* _FOUNDATION_NSDICTIONARY_H_ */
