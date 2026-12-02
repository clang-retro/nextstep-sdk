/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * StreamTable: a HashTable whose values are archives. insertStreamKey:
 * writes the object to a buffer with NXWriteRootObjectToBuffer. Each
 * read with valueForStreamKey: makes a new copy of the object.
 */
#include <objc/StreamTable.h>
#include <objc/error.h>
#include <objc/typedstream.h>
#include <stdlib.h>
#include <string.h>

/* An archive of one value. */
struct st_buf {
    int len;
    char data[];
};

/* Return a new archive of obj, or NULL for nil. */
static struct st_buf *
archive(id obj)
{
    struct st_buf *b;
    char *data;
    int len;

    if (obj == nil)
        return NULL;
    data = NXWriteRootObjectToBuffer(obj, &len);
    if (data == NULL)
        return NULL;
    b = malloc(sizeof(*b) + (size_t)len);
    if (b) {
        b->len = len;
        memcpy(b->data, data, (size_t)len);
    }
    NXFreeObjectBuffer(data, len);
    return b;
}

/* Return a new object from the archive b, or nil. */
static id
unarchive(const struct st_buf *b)
{
    return b ? NXReadObjectFromBuffer(b->data, b->len) : nil;
}

@implementation StreamTable

/* Return a new table with object keys. */
+ new { return [[self alloc] init]; }

/* Return a new table with keys of the descriptor aKeyDesc. */
+ newKeyDesc:(const char *)aKeyDesc
{
    return [[self alloc] initKeyDesc:aKeyDesc];
}

/* Initialize a table with object keys. */
- init
{
    return [self initKeyDesc:"@"];
}

/* Initialize a table with keys of the descriptor aKeyDesc. */
- initKeyDesc:(const char *)aKeyDesc
{
    return [super initKeyDesc:aKeyDesc valueDesc:"!"];
}

/* Release the table and its archives. */
- free
{
    [self freeKeys:NULL values:free];
    return [super free];
}

/* Release the archives, send free to keys that are objects, and empty
 * the table. */
- freeObjects
{
    NXHashState st = [self initState];
    const void *k;
    void *v;

    if (keyDesc[0] == '@')
        while ([self nextState:&st key:&k value:&v])
            [(id)k free];
    return [self freeKeys:NULL values:free];
}

/* Return a new copy of the value of aKey, or nil. */
- valueForStreamKey:(const void *)aKey
{
    return unarchive([self valueForKey:aKey]);
}

/* Keep an archive of aValue for aKey. Return the old value, or nil. */
- insertStreamKey:(const void *)aKey value:aValue
{
    struct st_buf *old = [self insertKey:aKey value:archive(aValue)];
    id r = unarchive(old);

    free(old);
    return r;
}

/* Remove aKey. Return its value, or nil. */
- removeStreamKey:(const void *)aKey
{
    struct st_buf *old = [self removeKey:aKey];
    id r = unarchive(old);

    free(old);
    return r;
}

/* Return a state for nextStreamState:key:value:. */
- (NXHashState)initStreamState
{
    return [self initState];
}

/* Get the next key and a new copy of its value. Return NO at the end. */
- (BOOL)nextStreamState:(NXHashState *)aState key:(const void **)aKey value:(id *)aValue
{
    void *v;

    if (![self nextState:aState key:aKey value:&v])
        return NO;
    if (aValue)
        *aValue = unarchive(v);
    return YES;
}

/* Write the key descriptor, the count, and each key with its archive. */
- write:(NXTypedStream *)stream
{
    NXHashState st = [self initState];
    const void *k;
    void *v;

    NXWriteTypes(stream, "%i", &keyDesc, &count);
    while ([self nextState:&st key:&k value:&v]) {
        struct st_buf *b = v;
        int len = b ? b->len : 0;

        NXWriteType(stream, keyDesc, &k);
        NXWriteTypes(stream, "i", &len);
        if (len)
            NXWriteArray(stream, "c", len, b->data);
    }
    return self;
}

/* Read the key descriptor, the count, and each key with its archive. */
- read:(NXTypedStream *)stream
{
    unsigned int n, i;
    const char *kd;

    NXReadTypes(stream, "%i", &kd, &n);
    [self initKeyDesc:kd];
    for (i = 0; i < n; i++) {
        const void *k = NULL;
        struct st_buf *b = NULL;
        int len;

        NXReadType(stream, keyDesc, &k);
        NXReadTypes(stream, "i", &len);
        if (len > 0) {
            b = malloc(sizeof(*b) + (size_t)len);
            if (b == NULL)
                NX_RAISE(TYPEDSTREAM_INTERNAL_ERROR, stream, "no memory");
            b->len = len;
            NXReadArray(stream, "c", len, b->data);
        }
        [self insertKey:k value:b];
    }
    return self;
}

@end
