/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Arrays. NSArray and NSMutableArray are abstract. [NSArray alloc] makes
 * a _NSArray (a fixed C array of objects) and [NSMutableArray alloc]
 * makes a _NSMutableArray (a growable C array). An array retains its
 * objects.
 */
#import "NSPrivate.h"
#include <stdlib.h>
#include <string.h>

@interface _NSArray : NSArray {
  @public
    id *items;
    unsigned n;
}
@end

@interface _NSMutableArray : NSMutableArray {
  @public
    id *items;
    unsigned n, cap;
}
@end

/* An enumerator over an array, forwards or backwards. */
@interface _NSArrayEnumerator : NSEnumerator {
    NSArray *array;
    unsigned next, count;
    BOOL reverse;
}
- initWithArray:(NSArray *)a reverse:(BOOL)r;
@end

/* Raise NSRangeException if index is not less than count. */
static void
check_index(unsigned index, unsigned count, const char *where)
{
    if (index >= count)
        _NSRaise(NSRangeException, "%s: index %u beyond bounds %u", where, index, count);
}

@implementation NSArray

/* Allocate a _NSArray for NSArray. */
+ allocWithZone:(NSZone *)zone
{
    if (self == [NSArray class])
        return (id)NSAllocateObject([_NSArray class], 0, zone);
    return (id)NSAllocateObject(self, 0, zone);
}

/* Return the number of objects. Subclasses implement it. */
- (unsigned)count
{
    _NSRaise(NSInvalidArgumentException, "%s must implement count", isa->name);
}

/* Return the object at index. Subclasses implement it. */
- objectAtIndex:(unsigned)index
{
    (void)index;
    _NSRaise(NSInvalidArgumentException, "%s must implement objectAtIndex:", isa->name);
}

/* Return an immutable copy (the array itself if it is a _NSArray). */
- copyWithZone:(NSZone *)zone
{
    if ([self isMemberOfClass:[_NSArray class]] && NSShouldRetainWithZone(self, zone))
        return [self retain];
    return [[NSArray allocWithZone:zone] initWithArray:self];
}

/* Return a mutable copy. */
- mutableCopyWithZone:(NSZone *)zone
{
    return [[NSMutableArray allocWithZone:zone] initWithArray:self];
}

/* Return YES if anObject is an array with equal objects. */
- (BOOL)isEqual:anObject
{
    if (anObject == self)
        return YES;
    return [anObject isKindOfClass:[NSArray class]] && [self isEqualToArray:anObject];
}

/* Return the number of objects. */
- (unsigned)hash
{
    return [self count];
}

@end

@implementation NSArray (NSExtendedArray)

/* Return the index of anObject (by address), or NSNotFound. */
- (unsigned)indexOfObjectIdenticalTo:anObject
{
    unsigned i, n = [self count];
    for (i = 0; i < n; i++)
        if ([self objectAtIndex:i] == anObject)
            return i;
    return NSNotFound;
}

/* Return the index of an object equal to anObject, or NSNotFound. */
- (unsigned)indexOfObject:anObject
{
    unsigned i, n = [self count];
    for (i = 0; i < n; i++)
        if ([[self objectAtIndex:i] isEqual:anObject])
            return i;
    return NSNotFound;
}

/* Return YES if the array has an object equal to anObject. */
- (BOOL)containsObject:anObject
{
    return [self indexOfObject:anObject] != NSNotFound;
}

/* Return YES if otherArray has equal objects in the same order. */
- (BOOL)isEqualToArray:(NSArray *)otherArray
{
    unsigned i, n = [self count];
    if (otherArray == self)
        return YES;
    if ([otherArray count] != n)
        return NO;
    for (i = 0; i < n; i++)
        if (![[self objectAtIndex:i] isEqual:[otherArray objectAtIndex:i]])
            return NO;
    return YES;
}

/* Return the last object, or nil. */
- lastObject
{
    unsigned n = [self count];
    return n ? [self objectAtIndex:n - 1] : nil;
}

/* Send aSelector to each object. */
- (void)makeObjectsPerform:(SEL)aSelector
{
    unsigned i, n = [self count];
    for (i = 0; i < n; i++)
        [[self objectAtIndex:i] perform:aSelector];
}

/* Send aSelector with argument to each object. */
- (void)makeObjectsPerform:(SEL)aSelector withObject:argument
{
    unsigned i, n = [self count];
    for (i = 0; i < n; i++)
        [[self objectAtIndex:i] perform:aSelector withObject:argument];
}

/* Compare a and b with the selector in context. */
static int
compare_with_selector(id a, id b, void *context)
{
    return (int)(long)objc_msgSend(a, (SEL)context, b);
}

/* Return a sorted copy: comparator gives an NSComparisonResult. */
- (NSArray *)sortedArrayUsingSelector:(SEL)comparator
{
    return [self sortedArrayUsingFunction:compare_with_selector context:(void *)comparator];
}

/* Return a sorted copy: comparator returns less than 0, 0 or more than
 * 0. The sort is stable. */
- (NSArray *)sortedArrayUsingFunction:(int (*)(id, id, void *))comparator context:(void *)context
{
    NSMutableArray *m = [[self mutableCopy] autorelease];
    [m sortUsingFunction:comparator context:context];
    return [NSArray arrayWithArrayLocal:m];
}

/* Return the descriptions of the objects with separator between them. */
- (NSString *)componentsJoinedByString:(NSString *)separator
{
    NSMutableString *s = [NSMutableString stringWithCapacity:0];
    unsigned i, n = [self count];
    for (i = 0; i < n; i++) {
        if (i)
            [s appendString:separator];
        [s appendString:[[self objectAtIndex:i] description]];
    }
    return s;
}

/* Return the first object that is also in otherArray, or nil. */
- firstObjectCommonWithArray:(NSArray *)otherArray
{
    unsigned i, n = [self count];
    for (i = 0; i < n; i++) {
        id o = [self objectAtIndex:i];
        if ([otherArray containsObject:o])
            return o;
    }
    return nil;
}

/* Return a new array with the objects in range. */
- (NSArray *)subarrayWithRange:(NSRange)range
{
    unsigned n = [self count], i;
    id *objs;
    NSArray *a;
    if (range.location > n || range.length > n - range.location)
        _NSRaise(NSRangeException, "subarrayWithRange: range {%u, %u} beyond bounds %u",
                 range.location, range.length, n);
    objs = malloc((range.length ? range.length : 1) * sizeof(id));
    for (i = 0; i < range.length; i++)
        objs[i] = [self objectAtIndex:range.location + i];
    a = [[[NSArray alloc] initWithObjects:objs count:range.length] autorelease];
    free(objs);
    return a;
}

/* Return an enumerator from the first to the last object. */
- (NSEnumerator *)objectEnumerator
{
    return [[[_NSArrayEnumerator alloc] initWithArray:self reverse:NO] autorelease];
}

/* Return an enumerator from the last to the first object. */
- (NSEnumerator *)reverseObjectEnumerator
{
    return [[[_NSArrayEnumerator alloc] initWithArray:self reverse:YES] autorelease];
}

/* Return the array as a property list: (a, b, c). */
- (NSString *)description
{
    return [self descriptionWithIndent:0];
}

/* Return the array as a property list, indented at level. */
- (NSString *)descriptionWithIndent:(unsigned)level
{
    return _NSDescription(self, level);
}

@end

@implementation NSArray (NSArrayCreation)

/* Return a new empty array. */
+ array
{
    return [[[self alloc] initWithObjects:NULL count:0] autorelease];
}

/* Return a new array with one object. */
+ arrayWithObject:anObject
{
    return [[[self alloc] initWithObjects:&anObject count:1] autorelease];
}

/* Return a new array with the objects up to nil. */
+ arrayWithObjects:firstObj, ...
{
    va_list ap;
    id a;
    unsigned n = 0, i;
    id *objs;
    va_start(ap, firstObj);
    if (firstObj) {
        n = 1;
        while (va_arg(ap, id))
            n++;
    }
    va_end(ap);
    objs = malloc((n ? n : 1) * sizeof(id));
    va_start(ap, firstObj);
    if (n)
        objs[0] = firstObj;
    for (i = 1; i < n; i++)
        objs[i] = va_arg(ap, id);
    va_end(ap);
    a = [[self alloc] initWithObjects:objs count:n];
    free(objs);
    return [a autorelease];
}

/* Return a new array with the objects of m (private). */
+ arrayWithArrayLocal:(NSArray *)m
{
    return [[[self alloc] initWithArray:m] autorelease];
}

/* Initialize with count objects. Subclasses implement it. */
- initWithObjects:(id *)objects count:(unsigned)count
{
    (void)objects;
    (void)count;
    _NSRaise(NSInvalidArgumentException, "%s must implement initWithObjects:count:", isa->name);
}

/* Initialize with the objects up to nil. */
- initWithObjects:firstObj, ...
{
    va_list ap;
    unsigned n = 0, i;
    id *objs, r;
    va_start(ap, firstObj);
    if (firstObj) {
        n = 1;
        while (va_arg(ap, id))
            n++;
    }
    va_end(ap);
    objs = malloc((n ? n : 1) * sizeof(id));
    va_start(ap, firstObj);
    if (n)
        objs[0] = firstObj;
    for (i = 1; i < n; i++)
        objs[i] = va_arg(ap, id);
    va_end(ap);
    r = [self initWithObjects:objs count:n];
    free(objs);
    return r;
}

/* Initialize with the objects of array. */
- initWithArray:(NSArray *)array
{
    unsigned n = [array count], i;
    id *objs = malloc((n ? n : 1) * sizeof(id)), r;
    for (i = 0; i < n; i++)
        objs[i] = [array objectAtIndex:i];
    r = [self initWithObjects:objs count:n];
    free(objs);
    return r;
}

@end

@implementation _NSArray

/* Initialize with count objects, and retain them. Raise if one is
 * nil. */
- initWithObjects:(id *)objects count:(unsigned)count
{
    unsigned i;
    items = malloc((count ? count : 1) * sizeof(id));
    for (i = 0; i < count; i++) {
        if (!objects[i]) {
            n = i;
            [self release];
            _NSRaise(NSInvalidArgumentException, "initWithObjects:count: object %u is nil", i);
        }
        items[i] = [objects[i] retain];
    }
    n = count;
    return self;
}

/* Release the objects. */
- (void)dealloc
{
    unsigned i;
    for (i = 0; i < n; i++)
        [items[i] release];
    free(items);
    [super dealloc];
}

/* Return the number of objects. */
- (unsigned)count
{
    return n;
}

/* Return the object at index. */
- objectAtIndex:(unsigned)index
{
    check_index(index, n, "objectAtIndex:");
    return items[index];
}

@end

@implementation NSMutableArray

/* Allocate a _NSMutableArray for NSMutableArray. */
+ allocWithZone:(NSZone *)zone
{
    if (self == [NSMutableArray class])
        return (id)NSAllocateObject([_NSMutableArray class], 0, zone);
    return (id)NSAllocateObject(self, 0, zone);
}

/* Add anObject at the end. */
- (void)addObject:anObject
{
    [self insertObject:anObject atIndex:[self count]];
}

/* Subclasses implement it. */
- (void)replaceObjectAtIndex:(unsigned)index withObject:anObject
{
    (void)index;
    (void)anObject;
    _NSRaise(NSInvalidArgumentException,
             "%s must implement replaceObjectAtIndex:withObject:", isa->name);
}

/* Remove the last object. */
- (void)removeLastObject
{
    unsigned n = [self count];
    if (!n)
        _NSRaise(NSRangeException, "removeLastObject: the array is empty");
    [self removeObjectAtIndex:n - 1];
}

/* Subclasses implement it. */
- (void)insertObject:anObject atIndex:(unsigned)index
{
    (void)anObject;
    (void)index;
    _NSRaise(NSInvalidArgumentException, "%s must implement insertObject:atIndex:", isa->name);
}

/* Subclasses implement it. */
- (void)removeObjectAtIndex:(unsigned)index
{
    (void)index;
    _NSRaise(NSInvalidArgumentException, "%s must implement removeObjectAtIndex:", isa->name);
}

@end

@implementation NSMutableArray (NSExtendedMutableArray)

/* Remove all the objects with the address of anObject. */
- (void)removeObjectIdenticalTo:anObject
{
    unsigned i = [self count];
    while (i-- > 0)
        if ([self objectAtIndex:i] == anObject)
            [self removeObjectAtIndex:i];
}

/* Remove all the objects equal to anObject. */
- (void)removeObject:anObject
{
    unsigned i = [self count];
    [[anObject retain] autorelease];
    while (i-- > 0)
        if ([[self objectAtIndex:i] isEqual:anObject])
            [self removeObjectAtIndex:i];
}

/* Remove all the objects. */
- (void)removeAllObjects
{
    unsigned i = [self count];
    while (i-- > 0)
        [self removeObjectAtIndex:i];
}

/* Add the objects of otherArray at the end. */
- (void)addObjectsFromArray:(NSArray *)otherArray
{
    unsigned i, n = [otherArray count];
    for (i = 0; i < n; i++)
        [self addObject:[otherArray objectAtIndex:i]];
}

/* Compare two unsigned values (for qsort). */
static int
compare_unsigned(const void *a, const void *b)
{
    unsigned x = *(const unsigned *)a, y = *(const unsigned *)b;
    return x < y ? 1 : x > y ? -1 : 0;
}

/* Remove the objects at the count indices. */
- (void)removeObjectsFromIndices:(unsigned *)indices numIndices:(unsigned)count
{
    unsigned *sorted = malloc((count ? count : 1) * sizeof(unsigned)), i;
    memcpy(sorted, indices, count * sizeof(unsigned));
    /* Remove from the largest index, once for each index. */
    qsort(sorted, count, sizeof(unsigned), compare_unsigned);
    for (i = 0; i < count; i++)
        if (i == 0 || sorted[i] != sorted[i - 1])
            [self removeObjectAtIndex:sorted[i]];
    free(sorted);
}

/* Remove the objects that are equal to an object of otherArray. */
- (void)removeObjectsInArray:(NSArray *)otherArray
{
    unsigned i, n = [otherArray count];
    for (i = 0; i < n; i++)
        [self removeObject:[otherArray objectAtIndex:i]];
}

/* Sort the array with compare (a stable merge sort). */
- (void)sortUsingFunction:(int (*)(id, id, void *))compare context:(void *)context
{
    unsigned n = [self count], i, width;
    id *a = malloc((n ? n : 1) * sizeof(id)), *b = malloc((n ? n : 1) * sizeof(id)), *t;
    for (i = 0; i < n; i++)
        a[i] = [[self objectAtIndex:i] retain];
    for (width = 1; width < n; width *= 2) {
        for (i = 0; i < n; i += 2 * width) {
            unsigned lo = i, mid = i + width < n ? i + width : n;
            unsigned hi = i + 2 * width < n ? i + 2 * width : n, l = lo, r = mid, k = lo;
            while (l < mid && r < hi)
                b[k++] = compare(a[r], a[l], context) < 0 ? a[r++] : a[l++];
            while (l < mid)
                b[k++] = a[l++];
            while (r < hi)
                b[k++] = a[r++];
        }
        t = a;
        a = b;
        b = t;
    }
    for (i = 0; i < n; i++) {
        [self replaceObjectAtIndex:i withObject:a[i]];
        [a[i] release];
    }
    free(a);
    free(b);
}

@end

@implementation NSMutableArray (NSMutableArrayCreation)

/* Return a new empty mutable array. */
+ arrayWithCapacity:(unsigned)numItems
{
    return [[[self alloc] initWithCapacity:numItems] autorelease];
}

/* Initialize an empty array. */
- initWithCapacity:(unsigned)numItems
{
    (void)numItems;
    return [self initWithObjects:NULL count:0];
}

@end

@implementation _NSMutableArray

/* Initialize with count objects, and retain them. */
- initWithObjects:(id *)objects count:(unsigned)count
{
    unsigned i;
    cap = count + 8;
    items = malloc(cap * sizeof(id));
    for (i = 0; i < count; i++) {
        if (!objects[i]) {
            n = i;
            [self release];
            _NSRaise(NSInvalidArgumentException, "initWithObjects:count: object %u is nil", i);
        }
        items[i] = [objects[i] retain];
    }
    n = count;
    return self;
}

/* Initialize an empty array with space for numItems objects. */
- initWithCapacity:(unsigned)numItems
{
    cap = numItems ? numItems : 8;
    items = malloc(cap * sizeof(id));
    n = 0;
    return self;
}

/* Release the objects. */
- (void)dealloc
{
    unsigned i;
    for (i = 0; i < n; i++)
        [items[i] release];
    free(items);
    [super dealloc];
}

/* Return the number of objects. */
- (unsigned)count
{
    return n;
}

/* Return the object at index. */
- objectAtIndex:(unsigned)index
{
    check_index(index, n, "objectAtIndex:");
    return items[index];
}

/* Insert anObject at index. */
- (void)insertObject:anObject atIndex:(unsigned)index
{
    if (!anObject)
        _NSRaise(NSInvalidArgumentException, "insertObject:atIndex: object is nil");
    if (index > n)
        _NSRaise(NSRangeException, "insertObject:atIndex: index %u beyond bounds %u", index, n);
    if (n == cap) {
        cap = cap * 2 + 8;
        items = realloc(items, cap * sizeof(id));
    }
    memmove(items + index + 1, items + index, (n - index) * sizeof(id));
    items[index] = [anObject retain];
    n++;
}

/* Replace the object at index with anObject. */
- (void)replaceObjectAtIndex:(unsigned)index withObject:anObject
{
    id old;
    if (!anObject)
        _NSRaise(NSInvalidArgumentException, "replaceObjectAtIndex:withObject: object is nil");
    check_index(index, n, "replaceObjectAtIndex:withObject:");
    old = items[index];
    items[index] = [anObject retain];
    [old release];
}

/* Remove the object at index. */
- (void)removeObjectAtIndex:(unsigned)index
{
    id old;
    check_index(index, n, "removeObjectAtIndex:");
    old = items[index];
    memmove(items + index, items + index + 1, (n - index - 1) * sizeof(id));
    n--;
    [old release];
}

@end

@implementation _NSArrayEnumerator

/* Initialize an enumerator over a (retained). */
- initWithArray:(NSArray *)a reverse:(BOOL)r
{
    array = [a retain];
    count = [a count];
    reverse = r;
    next = 0;
    return self;
}

/* Release the array. */
- (void)dealloc
{
    [array release];
    [super dealloc];
}

/* Return the next object, or nil at the end. */
- nextObject
{
    if (next >= count || next >= [array count])
        return nil;
    next++;
    return [array objectAtIndex:reverse ? count - next : next - 1];
}

@end
