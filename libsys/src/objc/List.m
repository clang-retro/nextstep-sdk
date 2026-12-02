/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * List: an ordered array of objects. The array grows when it is full.
 * A List does not keep nil objects: addObject:nil does nothing.
 */
#include <objc/List.h>
#include <objc/error.h>
#include <string.h>

@implementation List

/* Make sure that the array has space for n objects. Return self, or nil
 * if there is no memory. */
- (id)nx_grow:(unsigned int)n
{
    id *p;

    if (n <= maxElements)
        return self;
    p = NXZoneRealloc([self zone], dataPtr, n * sizeof(id));
    if (p == NULL)
        return nil;
    dataPtr = p;
    maxElements = n;
    return self;
}

/* Initialize an empty list. */
- init
{
    return [self initCount:0];
}

/* Initialize an empty list with space for numSlots objects. */
- initCount:(unsigned int)numSlots
{
    [super init];
    numElements = 0;
    maxElements = 0;
    dataPtr = NULL;
    if (numSlots && [self nx_grow:numSlots] == nil)
        return [super free];
    return self;
}

/* Release the list. The objects stay. */
- free
{
    if (dataPtr)
        NXZoneFree([self zone], dataPtr);
    dataPtr = NULL;
    return [super free];
}

/* Send free to each object and empty the list. */
- freeObjects
{
    while (numElements > 0) {
        id obj = dataPtr[--numElements];

        [obj free];
    }
    return self;
}

/* Return a copy of the list in zone. The copy has the same objects. */
- copyFromZone:(NXZone *)zone
{
    List *copy = [super copyFromZone:zone];

    copy->dataPtr = NULL;
    copy->maxElements = 0;
    copy->numElements = 0;
    if ([copy nx_grow:maxElements] == nil)
        return [copy free];
    if (numElements)
        memcpy(copy->dataPtr, dataPtr, numElements * sizeof(id));
    copy->numElements = numElements;
    return copy;
}

/* Return YES if anObject is a List with the same objects in the same
 * order. */
- (BOOL)isEqual:anObject
{
    List *other = anObject;

    if (anObject == self)
        return YES;
    if (![anObject isKindOf:[List class]] || other->numElements != numElements)
        return NO;
    return numElements == 0 || memcmp(dataPtr, other->dataPtr, numElements * sizeof(id)) == 0;
}

/* Return the number of objects the list can hold without growth. */
- (unsigned int)capacity
{
    return maxElements;
}

/* Return the number of objects. */
- (unsigned int)count
{
    return numElements;
}

/* Return the object at index, or nil if index is too large. */
- objectAt:(unsigned int)index
{
    return index < numElements ? dataPtr[index] : nil;
}

/* Return the last object, or nil if the list is empty. */
- lastObject
{
    return numElements ? dataPtr[numElements - 1] : nil;
}

/* Add anObject at the end. Return self, or nil if anObject is nil. */
- addObject:anObject
{
    return [self insertObject:anObject at:numElements];
}

/* Put anObject at index and move the objects after it. Return self, or
 * nil if anObject is nil or index is too large. */
- insertObject:anObject at:(unsigned int)index
{
    if (anObject == nil || index > numElements)
        return nil;
    if (numElements == maxElements && [self nx_grow:maxElements ? 2 * maxElements : 8] == nil)
        return nil;
    memmove(dataPtr + index + 1, dataPtr + index, (numElements - index) * sizeof(id));
    dataPtr[index] = anObject;
    numElements++;
    return self;
}

/* Remove the object at index. Return it, or nil if index is too large. */
- removeObjectAt:(unsigned int)index
{
    id obj;

    if (index >= numElements)
        return nil;
    obj = dataPtr[index];
    numElements--;
    memmove(dataPtr + index, dataPtr + index + 1, (numElements - index) * sizeof(id));
    return obj;
}

/* Remove the last object. Return it, or nil if the list is empty. */
- removeLastObject
{
    return numElements ? dataPtr[--numElements] : nil;
}

/* Put newObject at index. Return the old object, or nil if newObject is
 * nil or index is too large. */
- replaceObjectAt:(unsigned int)index with:newObject
{
    id old;

    if (newObject == nil || index >= numElements)
        return nil;
    old = dataPtr[index];
    dataPtr[index] = newObject;
    return old;
}

/* Add all the objects of otherList at the end. */
- appendList:(List *)otherList
{
    unsigned int i, n = [otherList count];

    for (i = 0; i < n; i++)
        [self addObject:[otherList objectAt:i]];
    return self;
}

/* Return the index of the first occurrence of anObject, or
 * NX_NOT_IN_LIST. */
- (unsigned int)indexOf:anObject
{
    unsigned int i;

    for (i = 0; i < numElements; i++)
        if (dataPtr[i] == anObject)
            return i;
    return NX_NOT_IN_LIST;
}

/* Add anObject at the end if it is not in the list. */
- addObjectIfAbsent:anObject
{
    if ([self indexOf:anObject] == NX_NOT_IN_LIST)
        return [self addObject:anObject];
    return self;
}

/* Remove the first occurrence of anObject. Return it, or nil. */
- removeObject:anObject
{
    unsigned int i = [self indexOf:anObject];

    return i == NX_NOT_IN_LIST ? nil : [self removeObjectAt:i];
}

/* Replace the first occurrence of anObject with newObject. Return
 * anObject, or nil. */
- replaceObject:anObject with:newObject
{
    unsigned int i = [self indexOf:anObject];

    return i == NX_NOT_IN_LIST ? nil : [self replaceObjectAt:i with:newObject];
}

/* Remove all the objects. The capacity stays. */
- empty
{
    numElements = 0;
    return self;
}

/* Send aSelector to each object, from the last to the first. */
- makeObjectsPerform:(SEL)aSelector
{
    unsigned int i;

    for (i = numElements; i > 0; i--)
        [dataPtr[i - 1] perform:aSelector];
    return self;
}

/* Send aSelector with the argument anObject to each object, from the
 * last to the first. */
- makeObjectsPerform:(SEL)aSelector with:anObject
{
    unsigned int i;

    for (i = numElements; i > 0; i--)
        [dataPtr[i - 1] perform:aSelector with:anObject];
    return self;
}

/* Make space for numSlots objects. Return nil if numSlots is less than
 * the count. */
- setAvailableCapacity:(unsigned int)numSlots
{
    id *p;

    if (numSlots < numElements)
        return nil;
    if (numSlots == 0) {
        if (dataPtr)
            NXZoneFree([self zone], dataPtr);
        dataPtr = NULL;
        maxElements = 0;
        return self;
    }
    p = NXZoneRealloc([self zone], dataPtr, numSlots * sizeof(id));
    if (p == NULL)
        return nil;
    dataPtr = p;
    maxElements = numSlots;
    return self;
}

/* Write the count and the objects to stream. */
- write:(NXTypedStream *)stream
{
    [super write:stream];
    NXWriteTypes(stream, "i", &numElements);
    if (numElements)
        NXWriteArray(stream, "@", (int)numElements, dataPtr);
    return self;
}

/* Read the count and the objects from stream. */
- read:(NXTypedStream *)stream
{
    unsigned int n;

    [super read:stream];
    NXReadTypes(stream, "i", &n);
    dataPtr = NULL;
    numElements = maxElements = 0;
    if (n) {
        if ([self nx_grow:n] == nil)
            NX_RAISE(TYPEDSTREAM_INTERNAL_ERROR, stream, "no memory");
        NXReadArray(stream, "@", (int)n, dataPtr);
        numElements = n;
    }
    return self;
}

@end
