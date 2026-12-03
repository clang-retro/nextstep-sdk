/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The root class NSObject, the zones, the reference counts, the
 * autorelease pools, NSEnumerator, the run-time name functions and the
 * Foundation methods of the class Object.
 *
 * An object has a reference count of 1 when it is allocated. The other
 * references are in a table ("extra reference counts"), as in NeXT's
 * Foundation. The run time is not safe for threads, so this file is not
 * safe for threads.
 */
#import "NSPrivate.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---- Zones ---- */

/* Return the default zone. */
NSZone *
NSDefaultMallocZone(void)
{
    return (NSZone *)NXDefaultMallocZone();
}

/* Make a new zone. */
NSZone *
NSCreateZone(unsigned startSize, unsigned granularity, BOOL canFree)
{
    return (NSZone *)NXCreateZone(startSize, granularity, canFree);
}

/* Give the memory of zone to the default zone. */
void
NSRecycleZone(NSZone *zone)
{
    NXMergeZone((NXZone *)zone);
}

/* The names of the zones: a short list of zone and name. */
static struct zone_name {
    NSZone *zone;
    NSString *name;
} zone_names[16];

/* Give zone the name. */
void
NSSetZoneName(NSZone *zone, NSString *name)
{
    int i, free_slot = -1;
    if (!zone)
        zone = NSDefaultMallocZone();
    NXNameZone((NXZone *)zone, name ? [name cString] : "");
    for (i = 0; i < 16; i++) {
        if (zone_names[i].zone == zone) {
            [zone_names[i].name release];
            zone_names[i].name = [name copy];
            return;
        }
        if (!zone_names[i].zone && free_slot < 0)
            free_slot = i;
    }
    if (free_slot >= 0) {
        zone_names[free_slot].zone = zone;
        zone_names[free_slot].name = [name copy];
    }
}

/* Return the name of zone (an empty string if it has no name). */
NSString *
NSZoneName(NSZone *zone)
{
    int i;
    if (!zone)
        zone = NSDefaultMallocZone();
    for (i = 0; i < 16; i++)
        if (zone_names[i].zone == zone)
            return zone_names[i].name;
    return @"";
}

/* Allocate size bytes in zone (the default zone if zone is NULL). */
void *
NSZoneMalloc(NSZone *zone, unsigned size)
{
    if (!zone)
        zone = NSDefaultMallocZone();
    return NXZoneMalloc((NXZone *)zone, size);
}

/* Change the size of ptr in zone. ptr can be NULL. */
void *
NSZoneRealloc(NSZone *zone, void *ptr, unsigned size)
{
    if (!zone)
        zone = NSDefaultMallocZone();
    if (!ptr)
        return NXZoneMalloc((NXZone *)zone, size);
    return NXZoneRealloc((NXZone *)zone, ptr, size);
}

/* Free ptr in zone. */
void
NSZoneFree(NSZone *zone, void *ptr)
{
    if (!ptr)
        return;
    if (!zone)
        zone = NSZoneFromPtr(ptr);
    if (!zone)
        zone = NSDefaultMallocZone();
    NXZoneFree((NXZone *)zone, ptr);
}

/* Allocate numElems * byteSize bytes in zone, set to 0. */
void *
NSZoneCalloc(NSZone *zone, unsigned numElems, unsigned byteSize)
{
    if (!zone)
        zone = NSDefaultMallocZone();
    return NXZoneCalloc((NXZone *)zone, numElems, byteSize);
}

/* Return the zone of ptr, or NULL. */
NSZone *
NSZoneFromPtr(void *ptr)
{
    return (NSZone *)NXZoneFromPtr(ptr);
}

/* ---- Extra reference counts ---- */

/* An open hash table from an object to its extra reference count. A key
 * of 0 is an empty slot; a key of 1 is a removed slot. */
static struct ref_entry {
    id obj;
    unsigned count;
} *ref_table;
static unsigned ref_size, ref_used;

#define REF_REMOVED ((id)1)

/* Return the slot of obj in the table, or the slot to put it in. */
static struct ref_entry *
ref_slot(id obj)
{
    unsigned i = ((unsigned long)obj >> 2) & (ref_size - 1);
    struct ref_entry *removed = NULL;
    for (;;) {
        struct ref_entry *e = &ref_table[i];
        if (e->obj == obj)
            return e;
        if (!e->obj)
            return removed ? removed : e;
        if (e->obj == REF_REMOVED && !removed)
            removed = e;
        i = (i + 1) & (ref_size - 1);
    }
}

/* Make the table larger (or make it the first time). */
static void
ref_grow(void)
{
    struct ref_entry *old = ref_table;
    unsigned i, old_size = ref_size;
    ref_size = ref_size ? ref_size * 2 : 64;
    ref_table = calloc(ref_size, sizeof *ref_table);
    ref_used = 0;
    for (i = 0; i < old_size; i++)
        if (old[i].obj && old[i].obj != REF_REMOVED) {
            *ref_slot(old[i].obj) = old[i];
            ref_used++;
        }
    free(old);
}

/* Add 1 to the extra reference count of object. */
void
NSIncrementExtraRefCount(id object)
{
    struct ref_entry *e;
    if (!ref_table || (ref_used + 1) * 4 > ref_size * 3)
        ref_grow();
    e = ref_slot(object);
    if (e->obj != object) {
        e->obj = object;
        e->count = 0;
        ref_used++;
    }
    e->count++;
}

/* Subtract 1 from the extra reference count of object. Return YES if
 * the count was 0 (then the caller deallocates the object). */
BOOL
NSDecrementExtraRefCountWasZero(id object)
{
    struct ref_entry *e;
    if (!ref_table)
        return YES;
    e = ref_slot(object);
    if (e->obj != object)
        return YES;
    if (--e->count == 0)
        e->obj = REF_REMOVED;
    return NO;
}

/* Return the extra reference count of object. */
static unsigned
extra_ref_count(id object)
{
    struct ref_entry *e;
    if (!ref_table)
        return 0;
    e = ref_slot(object);
    return e->obj == object ? e->count : 0;
}

/* ---- Allocation ---- */

/* Allocate an instance of aClass with extraBytes more bytes in zone (the
 * default zone if zone is NULL). All the instance variables are 0. */
NSObject *
NSAllocateObject(Class aClass, unsigned extraBytes, NSZone *zone)
{
    if (!zone)
        zone = NSDefaultMallocZone();
    return (NSObject *)class_createInstanceFromZone(aClass, extraBytes, (NXZone *)zone);
}

/* Free object, which NSAllocateObject made. */
void
NSDeallocateObject(NSObject *object)
{
    if (object)
        object_dispose((id)object);
}

/* Return a copy of the bytes of object, with extraBytes more bytes, in
 * zone. */
NSObject *
NSCopyObject(NSObject *object, unsigned extraBytes, NSZone *zone)
{
    if (!zone)
        zone = NSDefaultMallocZone();
    return (NSObject *)object_copyFromZone((id)object, extraBytes, (NXZone *)zone);
}

/* Return YES if a copy of anObject in requestedZone can be a retain of
 * anObject: the zone is NULL, the default zone or the zone of
 * anObject. */
BOOL
NSShouldRetainWithZone(NSObject *anObject, NSZone *requestedZone)
{
    return !requestedZone || requestedZone == NSDefaultMallocZone() ||
           requestedZone == NSZoneFromPtr(anObject);
}

/* ---- Run-time names ---- */

/* Return the name of aSelector. */
NSString *
NSStringFromSelector(SEL aSelector)
{
    return aSelector ? [NSString stringWithCString:sel_getName(aSelector)] : nil;
}

/* Return the selector with the name, or 0 if it does not exist. */
SEL
NSSelectorFromString(NSString *aSelectorName)
{
    const char *s = [aSelectorName cString];
    return s ? sel_getUid(s) : (SEL)0;
}

/* Return the class with the name, or nil. */
Class
NSClassFromString(NSString *aClassName)
{
    return aClassName ? (Class)objc_lookUpClass([aClassName cString]) : Nil;
}

/* Return the name of aClass. */
NSString *
NSStringFromClass(Class aClass)
{
    return aClass ? [NSString stringWithCString:aClass->name] : nil;
}

/* ---- NSObject ---- */

/* Return YES if cls or one of its superclasses conforms to proto. */
static BOOL
class_conforms(Class cls, Protocol *proto)
{
    for (; cls; cls = cls->super_class) {
        struct objc_protocol_list *l;
        int i;
        for (l = cls->protocols; l; l = l->next)
            for (i = 0; i < l->count; i++)
                if ([(Protocol *)l->list[i] conformsTo:proto])
                    return YES;
    }
    return NO;
}

/* A static library links an object file only for a symbol that the
 * program uses. These files hold only categories, so NSObject refers to
 * them: a program that uses NSObject gets their methods. */
extern char _NSCodingLink, _NSPathUtilitiesLink;
__attribute__((used)) static char *const category_links[] = {&_NSCodingLink, &_NSPathUtilitiesLink};

@implementation NSObject

/* Do nothing: subclasses initialize their class here. */
+ initialize
{
    return self;
}

/* Do nothing: the run time does not send load. */
+ load
{
    return self;
}

/* Return self. */
- init
{
    return self;
}

/* Free the memory of the object. */
- (void)dealloc
{
    NSDeallocateObject(self);
}

/* Allocate and initialize an instance. */
+ new { return [[self allocWithZone:NULL] init]; }

/* Allocate an instance in zone. */
+ allocWithZone:(NSZone *)zone
{
    return NSAllocateObject(self, 0, zone);
}

/* Allocate an instance in the default zone. */
+ alloc
{
    return [self allocWithZone:NULL];
}

/* Return the superclass. */
+ superclass
{
    return (id)((Class)self)->super_class;
}

/* Return the superclass of the class of the object. */
- superclass
{
    return (id)isa->super_class;
}

/* Return the class. */
+ (Class)class
{
    return (Class)self;
}

/* Return the class of the object. */
- (Class)class
{
    return isa;
}

/* Return self. */
- self
{
    return self;
}

/* Use this class in place of aClass. */
+ (void)poseAsClass:(Class)aClass
{
    class_poseAs((Class)self, aClass);
}

/* Return YES if the instances respond to aSelector. */
+ (BOOL)instancesRespondToSelector:(SEL)aSelector
{
    return class_getInstanceMethod((Class)self, aSelector) != NULL;
}

/* Return YES if the class conforms to protocol. */
+ (BOOL)conformsToProtocol:(Protocol *)protocol
{
    return class_conforms((Class)self, protocol);
}

/* Return YES if the class of the object conforms to aProtocol. */
- (BOOL)conformsToProtocol:(Protocol *)aProtocol
{
    return class_conforms(isa, aProtocol);
}

/* Return the IMP of aSelector for the object, or NULL. */
- (IMP)methodForSelector:(SEL)aSelector
{
    Method m = class_getInstanceMethod(isa, aSelector);
    return m ? m->method_imp : (IMP)0;
}

/* Return the IMP of aSelector for the instances, or NULL. */
+ (IMP)instanceMethodForSelector:(SEL)aSelector
{
    Method m = class_getInstanceMethod((Class)self, aSelector);
    return m ? m->method_imp : (IMP)0;
}

/* Return the version of the class. */
+ (int)version
{
    return class_getVersion((Class)self);
}

/* Set the version of the class. */
+ (void)setVersion:(int)aVersion
{
    class_setVersion((Class)self, aVersion);
}

/* Raise NSInvalidArgumentException: the object does not respond to
 * aSelector. */
- (void)doesNotRecognizeSelector:(SEL)aSelector
{
    _NSRaise(NSInvalidArgumentException, "%s %s does not recognize selector %s",
             ISMETA(isa) ? "class" : "object", ((Class)(ISMETA(isa) ? (Class)self : isa))->name,
             sel_getName(aSelector));
}

/* The run time sends forward:: for a message that no method answers. */
// clang-format off
- forward:(SEL)aSelector :(marg_list)args
// clang-format on
{
    (void)args;
    [self doesNotRecognizeSelector:aSelector];
    return nil;
}

/* NSInvocation is not available: raise. */
- (void)forwardInvocation:(NSInvocation *)anInvocation
{
    (void)anInvocation;
    [self doesNotRecognizeSelector:_cmd];
}

/* NSMethodSignature is not available: return nil. */
- (NSMethodSignature *)methodSignatureForSelector:(SEL)aSelector
{
    (void)aSelector;
    return nil;
}

/* Return "<ClassName: 0xADDRESS>". */
- (NSString *)description
{
    return [NSString stringWithFormat:@"<%s: 0x%lx>", isa->name, (unsigned long)self];
}

/* Return the name of the class. */
+ (NSString *)description
{
    return [NSString stringWithCString:((Class)self)->name];
}

/* Return the class to encode. */
- (Class)classForCoder
{
    return [self class];
}

/* Return the object to encode in place of self. */
- replacementObjectForCoder:(NSCoder *)aCoder
{
    (void)aCoder;
    return self;
}

/* Return the object to use in place of the decoded self. */
- awakeAfterUsingCoder:(NSCoder *)aDecoder
{
    (void)aDecoder;
    return self;
}

/* Encode nothing. */
- (void)encodeWithCoder:(NSCoder *)aCoder
{
    (void)aCoder;
}

/* Decode nothing. */
- initWithCoder:(NSCoder *)aDecoder
{
    (void)aDecoder;
    return self;
}

/* Return YES if anObject is the object. */
- (BOOL)isEqual:object
{
    return self == object;
}

/* Return a hash of the address. */
- (unsigned)hash
{
    return (unsigned)((unsigned long)self >> 2);
}

/* Return the zone of the object. */
- (NSZone *)zone
{
    NSZone *z = NSZoneFromPtr(self);
    return z ? z : NSDefaultMallocZone();
}

/* Send aSelector to the object. */
- perform:(SEL)aSelector
{
    if (!aSelector)
        _NSRaise(NSInvalidArgumentException, "null selector");
    return objc_msgSend(self, aSelector);
}

/* Send aSelector with one argument to the object. */
- perform:(SEL)aSelector withObject:object
{
    if (!aSelector)
        _NSRaise(NSInvalidArgumentException, "null selector");
    return objc_msgSend(self, aSelector, object);
}

/* Send aSelector with two arguments to the object. */
- perform:(SEL)aSelector withObject:object1 withObject:object2
{
    if (!aSelector)
        _NSRaise(NSInvalidArgumentException, "null selector");
    return objc_msgSend(self, aSelector, object1, object2);
}

/* Return NO: the object is not a proxy. */
- (BOOL)isProxy
{
    return NO;
}

/* Return YES if the object is an instance of aClass or of a subclass. */
- (BOOL)isKindOfClass:(Class)aClass
{
    Class c;
    for (c = isa; c; c = c->super_class)
        if (c == aClass)
            return YES;
    return NO;
}

/* Return YES if the object is an instance of aClass. */
- (BOOL)isMemberOfClass:(Class)aClass
{
    return isa == aClass;
}

/* Return YES if the object responds to aSelector. */
- (BOOL)respondsToSelector:(SEL)aSelector
{
    return class_getInstanceMethod(isa, aSelector) != NULL;
}

/* Add 1 to the reference count. Return self. */
- retain
{
    NSIncrementExtraRefCount(self);
    return self;
}

/* Subtract 1 from the reference count, and send dealloc at 0. */
- (oneway void)release
{
    if (NSDecrementExtraRefCountWasZero(self))
        [self dealloc];
}

/* Put the object in the current autorelease pool. Return self. */
- autorelease
{
    [NSAutoreleasePool addObject:self];
    return self;
}

/* Return the reference count. */
- (unsigned)retainCount
{
    return extra_ref_count(self) + 1;
}

/* A class is never released. */
+ retain
{
    return self;
}

/* A class is never released. */
+ (oneway void)release
{
}

/* A class is never released. */
+ autorelease
{
    return self;
}

/* A class is never released. */
+ (unsigned)retainCount
{
    return UINT_MAX;
}

/* Return the class: a class is not copied. */
+ copyWithZone:(NSZone *)zone
{
    (void)zone;
    return self;
}

/* Return the class: a class is not copied. */
+ copy
{
    return self;
}

/* Send copyWithZone: with NULL. */
- copy
{
    return [(id)self copyWithZone:NULL];
}

/* Send mutableCopyWithZone: with NULL. */
- mutableCopy
{
    return [(id)self mutableCopyWithZone:NULL];
}

@end

/* ---- NSAutoreleasePool ---- */

static NSAutoreleasePool *current_pool;
static BOOL release_enabled = YES;
static unsigned pool_threshold;

@implementation NSAutoreleasePool

/* Make a new pool, which becomes the current pool. */
+ allocWithZone:(NSZone *)zone
{
    NSAutoreleasePool *p = (NSAutoreleasePool *)NSAllocateObject(self, 0, zone);
    p->parentPool = current_pool;
    current_pool = p;
    return p;
}

/* Put anObject in the current pool. */
+ (void)addObject:anObject
{
    if (!current_pool) {
        fprintf(stderr, "*** autorelease of %s %p with no pool in place (it leaks)\n",
                anObject ? ((Class)((struct objc_object *)anObject)->isa)->name : "nil",
                (void *)anObject);
        return;
    }
    [current_pool addObject:anObject];
}

/* Put anObject in the pool. */
- (void)addObject:anObject
{
    if (countToBeReleased == maxToBeReleased) {
        maxToBeReleased = maxToBeReleased ? maxToBeReleased * 2 : 32;
        toBeFreed = realloc(toBeFreed, maxToBeReleased * sizeof(id));
    }
    toBeFreed[countToBeReleased++] = anObject;
    if (pool_threshold && countToBeReleased % pool_threshold == 0)
        fprintf(stderr, "*** autorelease pool %p has %u objects\n", (void *)self,
                countToBeReleased);
}

/* The double release check is not available. */
+ (void)enableDoubleReleaseCheck:(BOOL)enable
{
    (void)enable;
}

/* Enable or disable the release of the objects in the pools. */
+ (void)enableRelease:(BOOL)enable
{
    release_enabled = enable;
}

/* Write a message when a pool has a multiple of thrash objects. */
+ (void)setPoolCountThreshhold:(unsigned)thrash
{
    pool_threshold = thrash;
}

/* A pool is not retained. */
- retain
{
    _NSRaise(NSInvalidArgumentException, "do not retain an autorelease pool");
}

/* A pool is not autoreleased. */
- autorelease
{
    _NSRaise(NSInvalidArgumentException, "do not autorelease an autorelease pool");
}

/* Release the pool: release the pools in it, then its objects. */
- (oneway void)release
{
    [self dealloc];
}

/* Release the pools in this pool and the objects of this pool. The
 * parent pool becomes the current pool. */
- (void)dealloc
{
    NSAutoreleasePool *p;
    unsigned i;
    /* Release the pools that were made after this pool. */
    for (p = current_pool; p && p != self; p = p->parentPool)
        ;
    if (p)
        while (current_pool != self)
            [current_pool dealloc];
    /* An object can autorelease more objects in its dealloc: release
     * until the pool is empty. */
    for (i = 0; i < countToBeReleased; i++)
        if (release_enabled)
            [toBeFreed[i] release];
    free(toBeFreed);
    if (current_pool == self)
        current_pool = parentPool;
    NSDeallocateObject(self);
}

@end

/* ---- NSEnumerator ---- */

@implementation NSEnumerator

/* Return nil: subclasses give the next object. */
- nextObject
{
    return nil;
}

@end

/* An autoreleased block of memory (for cString and similar methods). */
@interface _NSAutoBuffer : NSObject {
  @public
    void *mem;
}
@end

@implementation _NSAutoBuffer

/* Free the memory and the object. */
- (void)dealloc
{
    free(mem);
    [super dealloc];
}

@end

/* Return size bytes that are freed with the current pool. */
void *
_NSAutoreleasedBuffer(unsigned size)
{
    _NSAutoBuffer *b = [[_NSAutoBuffer alloc] init];
    b->mem = malloc(size ? size : 1);
    [b autorelease];
    return b->mem;
}

/* ---- Object (NSCompatibility) ---- */

@implementation Object (NSCompatibility)

/* Return YES if the object responds to sel. */
- (BOOL)respondsToSelector:(SEL)sel
{
    return [self respondsTo:sel];
}

/* Return YES if the object conforms to protocol. */
- (BOOL)conformsToProtocol:protocol
{
    return [self conformsTo:protocol];
}

/* Return YES if the object is a kind of cls. */
- (BOOL)isKindOfClass:(Class)cls
{
    return [self isKindOf:(id)cls];
}

/* Return YES if the object is an instance of cls. */
- (BOOL)isMemberOfClass:(Class)cls
{
    return [self isMemberOf:(id)cls];
}

/* Send sel with one argument. */
- perform:(SEL)sel withObject:object
{
    return [self perform:sel with:object];
}

/* Send sel with two arguments. */
- perform:(SEL)sel withObject:object1 withObject:object2
{
    return [self perform:sel with:object1 with:object2];
}

/* Add 1 to the reference count. */
- retain
{
    NSIncrementExtraRefCount(self);
    return self;
}

/* Return the reference count. */
- (unsigned)retainCount
{
    return extra_ref_count(self) + 1;
}

/* Subtract 1 from the reference count, and free the object at 0. */
- (void)release
{
    if (NSDecrementExtraRefCountWasZero(self))
        [self free];
}

/* Put the object in the current autorelease pool. */
- autorelease
{
    [NSAutoreleasePool addObject:self];
    return self;
}

/* Allocate an instance in zone. */
+ allocWithZone:(NSZone *)zone
{
    return [self allocFromZone:(NXZone *)(zone ? zone : NSDefaultMallocZone())];
}

/* Copy the object in zone. */
- copyWithZone:(NSZone *)zone
{
    return [self copyFromZone:(NXZone *)(zone ? zone : NSDefaultMallocZone())];
}

/* Free the object. */
- (void)dealloc
{
    [self free];
}

/* Use this class in place of cls. */
+ poseAsClass:(Class)cls
{
    return [self poseAs:(id)cls];
}

/* Return YES if the instances respond to sel. */
+ (BOOL)instancesRespondToSelector:(SEL)sel
{
    return [self instancesRespondTo:sel];
}

/* Return the IMP of sel for the object. */
- (IMP)methodForSelector:(SEL)sel
{
    return [self methodFor:sel];
}

/* Return the IMP of sel for the instances. */
+ (IMP)instanceMethodForSelector:(SEL)sel
{
    return [self instanceMethodFor:sel];
}

/* Report that the object does not respond to sel. */
- (void)doesNotRecognizeSelector:(SEL)sel
{
    [self doesNotRecognize:sel];
}

@end
