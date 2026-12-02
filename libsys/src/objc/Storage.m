/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Storage: an ordered array of elements of one size. The description is
 * an Objective-C type string for one element (for archives).
 */
#include <objc/Storage.h>
#include <objc/error.h>
#include <string.h>

@implementation Storage

/* Make sure that the array has space for n elements. Return self, or
 * nil if there is no memory. */
- (id)nx_grow:(unsigned int)n
{
    void *p;

    if (n <= maxElements)
        return self;
    p = NXZoneRealloc([self zone], dataPtr, n * elementSize);
    if (p == NULL)
        return nil;
    dataPtr = p;
    maxElements = n;
    return self;
}

/* Return the address of element i. */
- (char *)nx_at:(unsigned int)i
{
    return (char *)dataPtr + i * elementSize;
}

/* Initialize an empty array of ids. */
- init
{
    return [self initCount:0 elementSize:sizeof(id) description:"@"];
}

/* Initialize an array of count elements of sizeInBytes bytes each. All
 * the bytes are 0. */
- initCount:(unsigned int)count
    elementSize:(unsigned int)sizeInBytes
    description:(const char *)descriptor
{
    [super init];
    dataPtr = NULL;
    description = descriptor;
    elementSize = sizeInBytes ? sizeInBytes : 1;
    numElements = maxElements = 0;
    if (count) {
        if ([self nx_grow:count] == nil)
            return [super free];
        memset(dataPtr, 0, count * elementSize);
        numElements = count;
    }
    return self;
}

/* Release the array. */
- free
{
    if (dataPtr)
        NXZoneFree([self zone], dataPtr);
    dataPtr = NULL;
    return [super free];
}

/* Remove all the elements. The capacity stays. */
- empty
{
    numElements = 0;
    return self;
}

/* Return a copy of the array in zone. */
- copyFromZone:(NXZone *)zone
{
    Storage *copy = [super copyFromZone:zone];

    copy->dataPtr = NULL;
    copy->numElements = copy->maxElements = 0;
    if ([copy nx_grow:maxElements] == nil)
        return [copy free];
    if (numElements)
        memcpy(copy->dataPtr, dataPtr, numElements * elementSize);
    copy->numElements = numElements;
    return copy;
}

/* Return YES if anObject is a Storage with the same description and the
 * same bytes. */
- (BOOL)isEqual:anObject
{
    Storage *other = anObject;

    if (anObject == self)
        return YES;
    if (![anObject isKindOf:[Storage class]] || other->numElements != numElements ||
        other->elementSize != elementSize || strcmp(other->description, description) != 0)
        return NO;
    return numElements == 0 || memcmp(dataPtr, other->dataPtr, numElements * elementSize) == 0;
}

/* Return the type string of one element. */
- (const char *)description
{
    return description;
}

/* Return the number of elements. */
- (unsigned int)count
{
    return numElements;
}

/* Return the address of the element at index, or NULL if index is too
 * large. */
- (void *)elementAt:(unsigned int)index
{
    return index < numElements ? [self nx_at:index] : NULL;
}

/* Copy anElement to index. Return self, or nil if index is too large. */
- replaceElementAt:(unsigned int)index with:(void *)anElement
{
    if (index >= numElements)
        return nil;
    memcpy([self nx_at:index], anElement, elementSize);
    return self;
}

/* Set the count to numSlots. New elements have 0 bytes. */
- setNumSlots:(unsigned int)numSlots
{
    if (numSlots > numElements) {
        if ([self nx_grow:numSlots] == nil)
            return nil;
        memset([self nx_at:numElements], 0, (numSlots - numElements) * elementSize);
    }
    numElements = numSlots;
    return self;
}

/* Make space for numSlots elements. Return nil if numSlots is less than
 * the count. */
- setAvailableCapacity:(unsigned int)numSlots
{
    void *p;

    if (numSlots < numElements)
        return nil;
    if (numSlots == 0)
        return self;
    p = NXZoneRealloc([self zone], dataPtr, numSlots * elementSize);
    if (p == NULL)
        return nil;
    dataPtr = p;
    maxElements = numSlots;
    return self;
}

/* Copy anElement to the end. */
- addElement:(void *)anElement
{
    return [self insertElement:anElement at:numElements];
}

/* Remove the last element. */
- removeLastElement
{
    if (numElements)
        numElements--;
    return self;
}

/* Copy anElement to index and move the elements after it. Return nil if
 * index is too large. */
- insertElement:(void *)anElement at:(unsigned int)index
{
    if (index > numElements)
        return nil;
    if (numElements == maxElements && [self nx_grow:maxElements ? 2 * maxElements : 8] == nil)
        return nil;
    memmove([self nx_at:index + 1], [self nx_at:index], (numElements - index) * elementSize);
    memcpy([self nx_at:index], anElement, elementSize);
    numElements++;
    return self;
}

/* Remove the element at index and move the elements after it. Return nil
 * if index is too large. */
- removeElementAt:(unsigned int)index
{
    if (index >= numElements)
        return nil;
    numElements--;
    memmove([self nx_at:index], [self nx_at:index + 1], (numElements - index) * elementSize);
    return self;
}

/* Write the description, the element size, the count and the elements to
 * stream. */
- write:(NXTypedStream *)stream
{
    [super write:stream];
    NXWriteTypes(stream, "%ii", &description, &elementSize, &numElements);
    if (numElements)
        NXWriteArray(stream, description, (int)numElements, dataPtr);
    return self;
}

/* Read the description, the element size, the count and the elements
 * from stream. */
- read:(NXTypedStream *)stream
{
    unsigned int n;

    [super read:stream];
    NXReadTypes(stream, "%ii", &description, &elementSize, &n);
    dataPtr = NULL;
    numElements = maxElements = 0;
    if (n) {
        if ([self nx_grow:n] == nil)
            NX_RAISE(TYPEDSTREAM_INTERNAL_ERROR, stream, "no memory");
        NXReadArray(stream, description, (int)n, dataPtr);
        numElements = n;
    }
    return self;
}

@end
