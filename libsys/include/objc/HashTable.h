/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* HashTable: a table of keys and values (NeXTSTEP SDK). A descriptor
 * gives the type of the keys or the values: "@" an object (hash and
 * isEqual:), "*" a string, "%" a unique string (NXAtom), "i" an int, "!"
 * a pointer that the table does not examine. */
#ifndef _OBJC_HASHTABLE_CLASS_H_
#define _OBJC_HASHTABLE_CLASS_H_

#include <objc/Object.h>

typedef struct {
    int i;
    void *j;
} NXHashTableState;

@interface HashTable : Object {
  @public
    unsigned int count;
    const char *keyDesc;
    const char *valueDesc;
  @private
    unsigned int nbBuckets;
    void *buckets;
}

- init;
- initKeyDesc:(const char *)aKeyDesc;
- initKeyDesc:(const char *)aKeyDesc valueDesc:(const char *)aValueDesc;
- initKeyDesc:(const char *)aKeyDesc
    valueDesc:(const char *)aValueDesc
     capacity:(unsigned int)aCapacity;
- free;
- freeObjects;
- freeKeys:(void (*)(void *))keyFunc values:(void (*)(void *))valueFunc;
- empty;
- copyFromZone:(NXZone *)zone;
- (unsigned int)count;
- (BOOL)isKey:(const void *)aKey;
- (void *)valueForKey:(const void *)aKey;
- (void *)insertKey:(const void *)aKey value:(void *)aValue;
- (void *)removeKey:(const void *)aKey;
- (NXHashState)initState;
- (BOOL)nextState:(NXHashState *)aState key:(const void **)aKey value:(void **)aValue;
- write:(NXTypedStream *)stream;
- read:(NXTypedStream *)stream;

@end

#endif /* _OBJC_HASHTABLE_CLASS_H_ */
