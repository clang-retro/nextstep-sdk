/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Storage: an ordered array of elements of one type (NeXTSTEP SDK). */
#ifndef _OBJC_STORAGE_H_
#define _OBJC_STORAGE_H_

#include <objc/Object.h>

@interface Storage : Object {
  @public
    void *dataPtr;
    const char *description;
    unsigned int numElements;
    unsigned int maxElements;
    unsigned int elementSize;
}

- init;
- initCount:(unsigned int)count
    elementSize:(unsigned int)sizeInBytes
    description:(const char *)descriptor;
- free;
- empty;
- copyFromZone:(NXZone *)zone;
- (BOOL)isEqual:anObject;
- (const char *)description;
- (unsigned int)count;
- (void *)elementAt:(unsigned int)index;
- replaceElementAt:(unsigned int)index with:(void *)anElement;
- setNumSlots:(unsigned int)numSlots;
- setAvailableCapacity:(unsigned int)numSlots;
- addElement:(void *)anElement;
- removeLastElement;
- insertElement:(void *)anElement at:(unsigned int)index;
- removeElementAt:(unsigned int)index;
- write:(NXTypedStream *)stream;
- read:(NXTypedStream *)stream;

@end

#endif /* _OBJC_STORAGE_H_ */
