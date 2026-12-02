/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* List: an ordered array of objects (NeXTSTEP SDK). */
#ifndef _OBJC_LIST_H_
#define _OBJC_LIST_H_

#include <objc/Object.h>

#define NX_NOT_IN_LIST 0xffffffff

@interface List : Object {
  @public
    id *dataPtr;
    unsigned int numElements;
    unsigned int maxElements;
}

- init;
- initCount:(unsigned int)numSlots;
- free;
- freeObjects;
- copyFromZone:(NXZone *)zone;
- (BOOL)isEqual:anObject;
- (unsigned int)capacity;
- (unsigned int)count;
- objectAt:(unsigned int)index;
- lastObject;
- addObject:anObject;
- insertObject:anObject at:(unsigned int)index;
- removeObjectAt:(unsigned int)index;
- removeLastObject;
- replaceObjectAt:(unsigned int)index with:newObject;
- appendList:(List *)otherList;
- (unsigned int)indexOf:anObject;
- addObjectIfAbsent:anObject;
- removeObject:anObject;
- replaceObject:anObject with:newObject;
- empty;
- makeObjectsPerform:(SEL)aSelector;
- makeObjectsPerform:(SEL)aSelector with:anObject;
- setAvailableCapacity:(unsigned int)numSlots;
- write:(NXTypedStream *)stream;
- read:(NXTypedStream *)stream;

@end

#endif /* _OBJC_LIST_H_ */
