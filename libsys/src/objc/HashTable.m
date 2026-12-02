/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * HashTable: a table of keys and values. Each bucket is a list of
 * nodes. The table doubles the number of buckets when the count is
 * larger than the number of buckets. The key descriptor selects the hash
 * and the comparison: "@" sends hash and isEqual:, "*" compares the
 * characters of strings, all other descriptors compare the pointers.
 */
#include <objc/HashTable.h>
#include <objc/error.h>
#include <string.h>

struct ht_node {
    struct ht_node *next;
    const void *key;
    void *value;
};

/* Return the hash of key for the descriptor desc. */
static unsigned int
key_hash(const char *desc, const void *key)
{
    if (desc[0] == '@')
        return key ? [(id)key hash] : 0;
    if (desc[0] == '*') {
        const unsigned char *s = key;
        unsigned int h = 0;

        if (s)
            while (*s)
                h = h * 31 + *s++;
        return h;
    }
    return (unsigned int)(unsigned long)key >> 2 ^ (unsigned int)(unsigned long)key;
}

/* Return 1 if the keys a and b are equal for the descriptor desc. */
static int
key_equal(const char *desc, const void *a, const void *b)
{
    if (a == b)
        return 1;
    if (a == NULL || b == NULL)
        return 0;
    if (desc[0] == '@')
        return [(id)a isEqual:(id)b];
    if (desc[0] == '*')
        return strcmp(a, b) == 0;
    return 0;
}

@implementation HashTable

/* Make n empty buckets and move all the nodes into them. Return self, or
 * nil if there is no memory. */
- (id)nx_rehash:(unsigned int)n
{
    struct ht_node **nb = NXZoneCalloc([self zone], n, sizeof(*nb));
    struct ht_node **old = buckets;
    unsigned int i;

    if (nb == NULL)
        return nil;
    for (i = 0; i < nbBuckets; i++) {
        struct ht_node *node, *next;

        for (node = old[i]; node; node = next) {
            unsigned int b = key_hash(keyDesc, node->key) % n;

            next = node->next;
            node->next = nb[b];
            nb[b] = node;
        }
    }
    if (old)
        NXZoneFree([self zone], old);
    buckets = nb;
    nbBuckets = n;
    return self;
}

/* Return the address of the pointer to the node of aKey. The pointer is
 * NULL if aKey is not in the table. */
- (struct ht_node **)nx_find:(const void *)aKey
{
    struct ht_node **pp = &((struct ht_node **)buckets)[key_hash(keyDesc, aKey) % nbBuckets];

    for (; *pp; pp = &(*pp)->next)
        if (key_equal(keyDesc, (*pp)->key, aKey))
            break;
    return pp;
}

/* Initialize a table of objects with object keys. */
- init
{
    return [self initKeyDesc:"@" valueDesc:"@" capacity:0];
}

/* Initialize a table with object values. */
- initKeyDesc:(const char *)aKeyDesc
{
    return [self initKeyDesc:aKeyDesc valueDesc:"@" capacity:0];
}

/* Initialize a table. */
- initKeyDesc:(const char *)aKeyDesc valueDesc:(const char *)aValueDesc
{
    return [self initKeyDesc:aKeyDesc valueDesc:aValueDesc capacity:0];
}

/* Initialize a table with space for aCapacity pairs. */
- initKeyDesc:(const char *)aKeyDesc
    valueDesc:(const char *)aValueDesc
     capacity:(unsigned int)aCapacity
{
    unsigned int n = 8;

    [super init];
    keyDesc = aKeyDesc ? aKeyDesc : "@";
    valueDesc = aValueDesc ? aValueDesc : "@";
    count = 0;
    nbBuckets = 0;
    buckets = NULL;
    while (n < aCapacity)
        n *= 2;
    if ([self nx_rehash:n] == nil)
        return [super free];
    return self;
}

/* Release the table. The keys and the values stay. */
- free
{
    [self empty];
    if (buckets)
        NXZoneFree([self zone], buckets);
    buckets = NULL;
    return [super free];
}

/* Send free to the keys and the values that are objects, then empty the
 * table. */
- freeObjects
{
    unsigned int i;

    for (i = 0; i < nbBuckets; i++) {
        struct ht_node *node;

        for (node = ((struct ht_node **)buckets)[i]; node; node = node->next) {
            if (keyDesc[0] == '@' && node->key)
                [(id)node->key free];
            if (valueDesc[0] == '@' && node->value)
                [(id)node->value free];
        }
    }
    return [self empty];
}

/* Call keyFunc for each key and valueFunc for each value, then empty the
 * table. A NULL function is not called. */
- freeKeys:(void (*)(void *))keyFunc values:(void (*)(void *))valueFunc
{
    unsigned int i;

    for (i = 0; i < nbBuckets; i++) {
        struct ht_node *node;

        for (node = ((struct ht_node **)buckets)[i]; node; node = node->next) {
            if (keyFunc)
                keyFunc((void *)node->key);
            if (valueFunc)
                valueFunc(node->value);
        }
    }
    return [self empty];
}

/* Remove all the pairs. */
- empty
{
    unsigned int i;

    for (i = 0; i < nbBuckets; i++) {
        struct ht_node *node, *next;

        for (node = ((struct ht_node **)buckets)[i]; node; node = next) {
            next = node->next;
            NXZoneFree([self zone], node);
        }
        ((struct ht_node **)buckets)[i] = NULL;
    }
    count = 0;
    return self;
}

/* Return a copy of the table in zone. The copy has the same keys and
 * values. */
- copyFromZone:(NXZone *)zone
{
    HashTable *copy = [super copyFromZone:zone];
    unsigned int i;

    copy->buckets = NULL;
    copy->nbBuckets = 0;
    copy->count = 0;
    if ([copy nx_rehash:nbBuckets] == nil)
        return [copy free];
    for (i = 0; i < nbBuckets; i++) {
        struct ht_node *node;

        for (node = ((struct ht_node **)buckets)[i]; node; node = node->next)
            [copy insertKey:node->key value:node->value];
    }
    return copy;
}

/* Return the number of pairs. */
- (unsigned int)count
{
    return count;
}

/* Return YES if aKey is in the table. */
- (BOOL)isKey:(const void *)aKey
{
    return *[self nx_find:aKey] != NULL;
}

/* Return the value of aKey, or nil if aKey is not in the table. */
- (void *)valueForKey:(const void *)aKey
{
    struct ht_node *node = *[self nx_find:aKey];

    return node ? node->value : NULL;
}

/* Set the value of aKey. Return the old value, or nil if aKey was not in
 * the table. */
- (void *)insertKey:(const void *)aKey value:(void *)aValue
{
    struct ht_node **pp = [self nx_find:aKey];
    struct ht_node *node;
    void *old;

    if (*pp) {
        old = (*pp)->value;
        (*pp)->value = aValue;
        return old;
    }
    node = NXZoneMalloc([self zone], sizeof(*node));
    if (node == NULL)
        return NULL;
    node->key = aKey;
    node->value = aValue;
    node->next = NULL;
    *pp = node;
    if (++count > nbBuckets)
        (void)[self nx_rehash:2 * nbBuckets];
    return NULL;
}

/* Remove aKey. Return its value, or nil if aKey was not in the table. */
- (void *)removeKey:(const void *)aKey
{
    struct ht_node **pp = [self nx_find:aKey];
    struct ht_node *node = *pp;
    void *old;

    if (node == NULL)
        return NULL;
    old = node->value;
    *pp = node->next;
    NXZoneFree([self zone], node);
    count--;
    return old;
}

/* Return a state for nextState:key:value: at the start of the table. */
- (NXHashState)initState
{
    NXHashState s = {0, 0};

    return s;
}

/* Get the next pair and move aState after it. Return NO at the end. The
 * table must not change during the enumeration. */
- (BOOL)nextState:(NXHashState *)aState key:(const void **)aKey value:(void **)aValue
{
    while ((unsigned int)aState->i < nbBuckets) {
        struct ht_node *node = ((struct ht_node **)buckets)[aState->i];
        int j;

        for (j = 0; node && j < aState->j; j++)
            node = node->next;
        if (node) {
            aState->j++;
            if (aKey)
                *aKey = node->key;
            if (aValue)
                *aValue = node->value;
            return YES;
        }
        aState->i++;
        aState->j = 0;
    }
    return NO;
}

/* Write the descriptors, the count and the pairs to stream. A key or a
 * value with the descriptor "!" is not written. */
- write:(NXTypedStream *)stream
{
    NXHashState st = [self initState];
    const void *k;
    void *v;

    [super write:stream];
    NXWriteTypes(stream, "%%i", &keyDesc, &valueDesc, &count);
    while ([self nextState:&st key:&k value:&v]) {
        if (keyDesc[0] != '!')
            NXWriteType(stream, keyDesc, &k);
        if (valueDesc[0] != '!')
            NXWriteType(stream, valueDesc, &v);
    }
    return self;
}

/* Read the descriptors, the count and the pairs from stream. */
- read:(NXTypedStream *)stream
{
    unsigned int n, i;

    [super read:stream];
    NXReadTypes(stream, "%%i", &keyDesc, &valueDesc, &n);
    count = 0;
    nbBuckets = 0;
    buckets = NULL;
    if ([self nx_rehash:8] == nil)
        NX_RAISE(TYPEDSTREAM_INTERNAL_ERROR, stream, "no memory");
    for (i = 0; i < n; i++) {
        const void *k = NULL;
        void *v = NULL;

        if (keyDesc[0] != '!')
            NXReadType(stream, keyDesc, &k);
        if (valueDesc[0] != '!')
            NXReadType(stream, valueDesc, &v);
        [self insertKey:k value:v];
    }
    return self;
}

@end
