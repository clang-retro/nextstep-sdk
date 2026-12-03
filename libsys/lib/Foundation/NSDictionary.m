/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Dictionaries. NSDictionary and NSMutableDictionary are abstract.
 * [NSDictionary alloc] and [NSMutableDictionary alloc] make a
 * _NSMutableDictionary: an open hash table that uses hash and isEqual:
 * of the keys. The dictionary copies the keys and retains the values.
 */
#import "NSPrivate.h"
#include <stdlib.h>
#include <string.h>

/* One slot of the hash table. key is nil for an empty slot. */
struct dict_slot {
    id key;
    id value;
};

/* The hash table of a dictionary. */
struct dict_table {
    struct dict_slot *slots;
    unsigned size; /* a power of 2 */
    unsigned count;
    unsigned used; /* count plus the removed slots */
};

@interface _NSDictionary : NSDictionary {
  @public
    struct dict_table t;
}
@end

@interface _NSMutableDictionary : NSMutableDictionary {
  @public
    struct dict_table t;
}
@end

/* A removed slot. */
#define DICT_REMOVED ((id)1)

/* An enumerator over a snapshot of the keys or the values. */
@interface _NSDictEnumerator : NSEnumerator {
    NSArray *items;
    unsigned next;
}
- initWithArray:(NSArray *)a;
@end

@implementation NSDictionary

/* Allocate a _NSDictionary for NSDictionary. */
+ allocWithZone:(NSZone *)zone
{
    if (self == [NSDictionary class])
        return (id)NSAllocateObject([_NSDictionary class], 0, zone);
    return (id)NSAllocateObject(self, 0, zone);
}

/* Subclasses implement it. */
- (unsigned)count
{
    _NSRaise(NSInvalidArgumentException, "%s must implement count", isa->name);
}

/* Subclasses implement it. */
- objectForKey:(NSString *)aKey
{
    (void)aKey;
    _NSRaise(NSInvalidArgumentException, "%s must implement objectForKey:", isa->name);
}

/* Subclasses implement it. */
- (NSEnumerator *)keyEnumerator
{
    _NSRaise(NSInvalidArgumentException, "%s must implement keyEnumerator", isa->name);
}

/* Return an immutable copy (the dictionary itself if it is a
 * _NSDictionary). */
- copyWithZone:(NSZone *)zone
{
    if ([self isMemberOfClass:[_NSDictionary class]] && NSShouldRetainWithZone(self, zone))
        return [self retain];
    return [[NSDictionary allocWithZone:zone] initWithDictionary:self];
}

/* Return a mutable copy. */
- mutableCopyWithZone:(NSZone *)zone
{
    return [[NSMutableDictionary allocWithZone:zone] initWithDictionary:self];
}

/* Return YES if anObject is a dictionary with equal keys and values. */
- (BOOL)isEqual:anObject
{
    if (anObject == self)
        return YES;
    return [anObject isKindOfClass:[NSDictionary class]] && [self isEqualToDictionary:anObject];
}

/* Return the number of entries. */
- (unsigned)hash
{
    return [self count];
}

@end

@implementation NSDictionary (NSExtendedDictionary)

/* Return YES if other has the same keys with equal values. */
- (BOOL)isEqualToDictionary:(NSDictionary *)other
{
    NSEnumerator *e;
    id k;
    if (other == self)
        return YES;
    if ([other count] != [self count])
        return NO;
    e = [self keyEnumerator];
    while ((k = [e nextObject]) != nil)
        if (![[self objectForKey:k] isEqual:[other objectForKey:k]])
            return NO;
    return YES;
}

/* Return the dictionary as a property list: {key = value; ...}. */
- (NSString *)description
{
    return [self descriptionWithIndent:0];
}

/* Return the dictionary as a property list, indented at level. */
- (NSString *)descriptionWithIndent:(unsigned)level
{
    return _NSDescription(self, level);
}

/* Return a new array with the keys. */
- (NSArray *)allKeys
{
    NSMutableArray *a = [NSMutableArray arrayWithCapacity:[self count]];
    NSEnumerator *e = [self keyEnumerator];
    id k;
    while ((k = [e nextObject]) != nil)
        [a addObject:k];
    return a;
}

/* Return a new array with the values. */
- (NSArray *)allValues
{
    NSMutableArray *a = [NSMutableArray arrayWithCapacity:[self count]];
    NSEnumerator *e = [self keyEnumerator];
    id k;
    while ((k = [e nextObject]) != nil)
        [a addObject:[self objectForKey:k]];
    return a;
}

/* Return a new array with the keys whose values are equal to
 * anObject. */
- (NSArray *)allKeysForObject:anObject
{
    NSMutableArray *a = [NSMutableArray arrayWithCapacity:0];
    NSEnumerator *e = [self keyEnumerator];
    id k;
    while ((k = [e nextObject]) != nil)
        if ([[self objectForKey:k] isEqual:anObject])
            [a addObject:k];
    return a;
}

/* Write the description (a property list) to the file at path. */
- (BOOL)writeToFile:(NSString *)path atomically:(BOOL)useAuxiliaryFile
{
    NSData *d = [[self description] dataUsingEncoding:NSISOLatin1StringEncoding
                                 allowLossyConversion:YES];
    return [d writeToFile:path atomically:useAuxiliaryFile];
}

/* Return an enumerator over the values. */
- (NSEnumerator *)objectEnumerator
{
    return [[self allValues] objectEnumerator];
}

@end

@implementation NSMutableDictionary

/* Allocate a _NSMutableDictionary for NSMutableDictionary. */
+ allocWithZone:(NSZone *)zone
{
    if (self == [NSMutableDictionary class])
        return (id)NSAllocateObject([_NSMutableDictionary class], 0, zone);
    return (id)NSAllocateObject(self, 0, zone);
}

/* Subclasses implement it. */
- (void)setObject:anObject forKey:(NSString *)aKey
{
    (void)anObject;
    (void)aKey;
    _NSRaise(NSInvalidArgumentException, "%s must implement setObject:forKey:", isa->name);
}

/* Subclasses implement it. */
- (void)removeObjectForKey:(NSString *)aKey
{
    (void)aKey;
    _NSRaise(NSInvalidArgumentException, "%s must implement removeObjectForKey:", isa->name);
}

@end

@implementation NSMutableDictionary (NSExtendedMutableDictionary)

/* Remove all the entries. */
- (void)removeAllObjects
{
    [self removeObjectsForKeys:[self allKeys]];
}

/* Remove the entries of the keys in keyArray. */
- (void)removeObjectsForKeys:(NSArray *)keyArray
{
    unsigned i, n = [keyArray count];
    for (i = 0; i < n; i++)
        [self removeObjectForKey:[keyArray objectAtIndex:i]];
}

/* Add (or replace) the entries of otherDictionary. */
- (void)addEntriesFromDictionary:(NSDictionary *)otherDictionary
{
    NSEnumerator *e = [otherDictionary keyEnumerator];
    id k;
    while ((k = [e nextObject]) != nil)
        [self setObject:[otherDictionary objectForKey:k] forKey:k];
}

@end

@implementation NSDictionary (NSDictionaryCreation)

/* Return a new empty dictionary. */
+ dictionary
{
    return [[[self alloc] initWithObjects:NULL forKeys:NULL count:0] autorelease];
}

/* Return a new dictionary with count values and keys. */
+ dictionaryWithObjects:(id *)objects forKeys:(NSString **)keys count:(unsigned)count
{
    return [[[self alloc] initWithObjects:objects forKeys:keys count:count] autorelease];
}

/* Return a new dictionary with the values and keys of two arrays. */
+ dictionaryWithObjects:(NSArray *)objects forKeys:(NSArray *)keys
{
    unsigned n = [objects count], i;
    id *o, *k, d;
    if ([keys count] != n)
        _NSRaise(NSInvalidArgumentException, "dictionaryWithObjects:forKeys: count mismatch");
    o = malloc((n ? n : 1) * sizeof(id));
    k = malloc((n ? n : 1) * sizeof(id));
    for (i = 0; i < n; i++) {
        o[i] = [objects objectAtIndex:i];
        k[i] = [keys objectAtIndex:i];
    }
    d = [[self alloc] initWithObjects:o forKeys:(NSString **)k count:n];
    free(o);
    free(k);
    return [d autorelease];
}

/* Initialize with count values and keys. */
- initWithObjects:(id *)objects forKeys:(NSString **)keys count:(unsigned)count
{
    (void)objects;
    (void)keys;
    (void)count;
    _NSRaise(NSInvalidArgumentException,
             "%s must implement initWithObjects:forKeys:count:", isa->name);
}

/* Initialize with the entries of otherDictionary. */
- initWithDictionary:(NSDictionary *)otherDictionary
{
    NSArray *keys = [otherDictionary allKeys];
    unsigned n = [keys count], i;
    id *o = malloc((n ? n : 1) * sizeof(id)), *k = malloc((n ? n : 1) * sizeof(id)), r;
    for (i = 0; i < n; i++) {
        k[i] = [keys objectAtIndex:i];
        o[i] = [otherDictionary objectForKey:k[i]];
    }
    r = [self initWithObjects:o forKeys:(NSString **)k count:n];
    free(o);
    free(k);
    return r;
}

/* Initialize with the property list in the file at path. Return nil if
 * the file is not a dictionary. */
- initWithContentsOfFile:(NSString *)path
{
    NSString *s = [[[NSString alloc] initWithContentsOfFile:path] autorelease];
    id plist = nil;
    if (s) {
        NS_DURING
        plist = [s propertyList];
        NS_HANDLER
        plist = nil;
        NS_ENDHANDLER
    }
    if (![plist isKindOfClass:[NSDictionary class]]) {
        [self release];
        return nil;
    }
    return [self initWithDictionary:plist];
}

@end

@implementation NSMutableDictionary (NSMutableDictionaryCreation)

/* Return a new empty mutable dictionary. */
+ dictionaryWithCapacity:(unsigned)numItems
{
    return [[[self alloc] initWithCapacity:numItems] autorelease];
}

/* Initialize an empty dictionary. */
- initWithCapacity:(unsigned)numItems
{
    (void)numItems;
    return [self initWithObjects:NULL forKeys:NULL count:0];
}

@end

/* Return the slot of key in t, or the empty slot to put it in. */
static struct dict_slot *
dict_find(struct dict_table *t, id key)
{
    unsigned i = [key hash] & (t->size - 1);
    struct dict_slot *removed = NULL;
    for (;;) {
        struct dict_slot *s = &t->slots[i];
        if (!s->key)
            return removed ? removed : s;
        if (s->key == DICT_REMOVED) {
            if (!removed)
                removed = s;
        } else if (s->key == key || [s->key isEqual:key]) {
            return s;
        }
        i = (i + 1) & (t->size - 1);
    }
}

/* Make the slots of t at least twice the number of entries, and at
 * least min. */
static void
dict_grow(struct dict_table *t, unsigned min)
{
    struct dict_slot *old = t->slots;
    unsigned i, old_size = t->size;
    t->size = old_size ? old_size * 2 : 16;
    while (t->size < t->count * 2 + 2 || t->size < min)
        t->size *= 2;
    t->slots = calloc(t->size, sizeof(struct dict_slot));
    t->used = t->count;
    for (i = 0; i < old_size; i++)
        if (old[i].key && old[i].key != DICT_REMOVED)
            *dict_find(t, old[i].key) = old[i];
    free(old);
}

/* Set the value of key in t to value. */
static void
dict_set(struct dict_table *t, id value, id key)
{
    struct dict_slot *s;
    if (!value || !key)
        _NSRaise(NSInvalidArgumentException, "setObject:forKey: %s is nil",
                 value ? "key" : "object");
    if (!t->slots || (t->used + 1) * 4 > t->size * 3)
        dict_grow(t, 0);
    s = dict_find(t, key);
    if (s->key && s->key != DICT_REMOVED) {
        id old = s->value;
        s->value = [value retain];
        [old release];
        return;
    }
    if (!s->key)
        t->used++;
    s->key =
        [key respondsToSelector:@selector(copyWithZone:)] ? [key copyWithZone:NULL] : [key retain];
    s->value = [value retain];
    t->count++;
}

/* Return the value of key in t, or nil. */
static id
dict_get(struct dict_table *t, id key)
{
    struct dict_slot *s;
    if (!key || !t->count)
        return nil;
    s = dict_find(t, key);
    return s->key && s->key != DICT_REMOVED ? s->value : nil;
}

/* Remove the entry of key from t. */
static void
dict_remove(struct dict_table *t, id key)
{
    struct dict_slot *s;
    id k, v;
    if (!key || !t->count)
        return;
    s = dict_find(t, key);
    if (!s->key || s->key == DICT_REMOVED)
        return;
    k = s->key;
    v = s->value;
    s->key = DICT_REMOVED;
    s->value = nil;
    t->count--;
    [k release];
    [v release];
}

/* Release the keys and the values of t, and free its slots. */
static void
dict_free(struct dict_table *t)
{
    unsigned i;
    for (i = 0; i < t->size; i++)
        if (t->slots[i].key && t->slots[i].key != DICT_REMOVED) {
            [t->slots[i].key release];
            [t->slots[i].value release];
        }
    free(t->slots);
    t->slots = NULL;
}

/* Return an enumerator over a snapshot of the keys of t. */
static NSEnumerator *
dict_keys(struct dict_table *t)
{
    NSMutableArray *a = [NSMutableArray arrayWithCapacity:t->count];
    unsigned i;
    for (i = 0; i < t->size; i++)
        if (t->slots[i].key && t->slots[i].key != DICT_REMOVED)
            [a addObject:t->slots[i].key];
    return [[[_NSDictEnumerator alloc] initWithArray:a] autorelease];
}

/* Fill t with n values and keys. */
static void
dict_init(struct dict_table *t, id *objects, id *keys, unsigned n)
{
    unsigned i;
    dict_grow(t, n * 2);
    for (i = 0; i < n; i++)
        dict_set(t, objects[i], keys[i]);
}

@implementation _NSDictionary

/* Initialize with count values and keys. */
- initWithObjects:(id *)objects forKeys:(NSString **)keys count:(unsigned)n
{
    dict_init(&t, objects, (id *)keys, n);
    return self;
}

/* Release the keys and the values. */
- (void)dealloc
{
    dict_free(&t);
    [super dealloc];
}

/* Return the number of entries. */
- (unsigned)count
{
    return t.count;
}

/* Return the value of aKey, or nil. */
- objectForKey:(NSString *)aKey
{
    return dict_get(&t, aKey);
}

/* Return an enumerator over the keys. */
- (NSEnumerator *)keyEnumerator
{
    return dict_keys(&t);
}

@end

@implementation _NSMutableDictionary

/* Initialize with count values and keys. */
- initWithObjects:(id *)objects forKeys:(NSString **)keys count:(unsigned)n
{
    dict_init(&t, objects, (id *)keys, n);
    return self;
}

/* Initialize an empty dictionary with space for numItems entries. */
- initWithCapacity:(unsigned)numItems
{
    dict_grow(&t, numItems * 2);
    return self;
}

/* Release the keys and the values. */
- (void)dealloc
{
    dict_free(&t);
    [super dealloc];
}

/* Return the number of entries. */
- (unsigned)count
{
    return t.count;
}

/* Return the value of aKey, or nil. */
- objectForKey:(NSString *)aKey
{
    return dict_get(&t, aKey);
}

/* Return an enumerator over the keys. */
- (NSEnumerator *)keyEnumerator
{
    return dict_keys(&t);
}

/* Set the value of aKey to anObject. */
- (void)setObject:anObject forKey:(NSString *)aKey
{
    dict_set(&t, anObject, aKey);
}

/* Remove the entry of aKey. */
- (void)removeObjectForKey:(NSString *)aKey
{
    dict_remove(&t, aKey);
}

@end

@implementation _NSDictEnumerator

/* Initialize with the array of the items (retained). */
- initWithArray:(NSArray *)a
{
    items = [a retain];
    next = 0;
    return self;
}

/* Release the items. */
- (void)dealloc
{
    [items release];
    [super dealloc];
}

/* Return the next item, or nil at the end. */
- nextObject
{
    return next < [items count] ? [items objectAtIndex:next++] : nil;
}

@end
