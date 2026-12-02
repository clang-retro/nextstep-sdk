/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Hash tables (NXHashTable) and unique strings (NXAtom). The table keeps
 * a chain of entries in each bucket, and doubles the number of buckets
 * when it has more entries than buckets.
 */
#include <objc/hashtable.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* One entry in a bucket chain. */
struct entry {
    struct entry *next;
    const void *data;
};

/* Return the hash of data in table. */
static unsigned
hash_of(NXHashTable *t, const void *data)
{
    return t->prototype->hash ? t->prototype->hash(t->info, data) : NXPtrHash(t->info, data);
}

/* Return nonzero if a and b are equal in table. */
static int
equal(NXHashTable *t, const void *a, const void *b)
{
    return t->prototype->isEqual ? t->prototype->isEqual(t->info, a, b) : a == b;
}

/* Release data with the free function of the table. */
static void
free_data(NXHashTable *t, void *data)
{
    if (t->prototype->free)
        t->prototype->free(t->info, data);
}

/* Return the bucket array of table. */
static struct entry **
buckets(NXHashTable *t)
{
    return (struct entry **)t->buckets;
}

/* Make a hash table with room for about capacity entries, in zone. */
NXHashTable *
NXCreateHashTableFromZone(NXHashTablePrototype prototype, unsigned capacity, const void *info,
                          NXZone *zone)
{
    (void)zone;
    NXHashTable *t = malloc(sizeof *t + sizeof prototype);
    if (!t)
        return NULL;
    NXHashTablePrototype *p = (NXHashTablePrototype *)(t + 1);
    *p = prototype;
    unsigned n = 8;
    while (n < capacity)
        n *= 2;
    t->prototype = p;
    t->count = 0;
    t->nbBuckets = n;
    t->info = info;
    t->buckets = calloc(n, sizeof(struct entry *));
    if (!t->buckets) {
        free(t);
        return NULL;
    }
    return t;
}

/* Make a hash table with room for about capacity entries. */
NXHashTable *
NXCreateHashTable(NXHashTablePrototype prototype, unsigned capacity, const void *info)
{
    return NXCreateHashTableFromZone(prototype, capacity, info, NULL);
}

/* Remove all entries. If release is nonzero, release each data. */
static void
clear(NXHashTable *t, int release)
{
    struct entry **b = buckets(t);
    for (unsigned i = 0; i < t->nbBuckets; i++) {
        struct entry *e = b[i], *n;
        for (; e; e = n) {
            n = e->next;
            if (release)
                free_data(t, (void *)e->data);
            free(e);
        }
        b[i] = NULL;
    }
    t->count = 0;
}

/* Release each data and the table. */
void
NXFreeHashTable(NXHashTable *t)
{
    clear(t, 1);
    free(t->buckets);
    free(t);
}

/* Remove all entries, but do not release the data. */
void
NXEmptyHashTable(NXHashTable *t)
{
    clear(t, 0);
}

/* Remove all entries and release the data. */
void
NXResetHashTable(NXHashTable *t)
{
    clear(t, 1);
}

/* Return YES if the two tables have the same entries. */
BOOL
NXCompareHashTables(NXHashTable *a, NXHashTable *b)
{
    if (a->count != b->count)
        return NO;
    NXHashState s = NXInitHashState(a);
    void *d;
    while (NXNextHashState(a, &s, &d))
        if (!NXHashMember(b, d))
            return NO;
    return YES;
}

/* Make a copy of the table. The copy has the same data pointers. */
NXHashTable *
NXCopyHashTable(NXHashTable *t)
{
    NXHashTable *c = NXCreateHashTable(*t->prototype, t->count, t->info);
    if (!c)
        return NULL;
    NXHashState s = NXInitHashState(t);
    void *d;
    while (NXNextHashState(t, &s, &d))
        NXHashInsert(c, d);
    return c;
}

/* Return the number of entries. */
unsigned
NXCountHashTable(NXHashTable *t)
{
    return t->count;
}

/* Find the entry that is equal to data. */
static struct entry *
find(NXHashTable *t, const void *data)
{
    struct entry *e = buckets(t)[hash_of(t, data) & (t->nbBuckets - 1)];
    for (; e; e = e->next)
        if (equal(t, e->data, data))
            return e;
    return NULL;
}

/* Return nonzero if an entry is equal to data. */
int
NXHashMember(NXHashTable *t, const void *data)
{
    return find(t, data) != NULL;
}

/* Return the entry that is equal to data, or null. */
void *
NXHashGet(NXHashTable *t, const void *data)
{
    struct entry *e = find(t, data);
    return e ? (void *)e->data : NULL;
}

/* Double the number of buckets. */
static void
grow(NXHashTable *t)
{
    unsigned n = t->nbBuckets * 2;
    struct entry **nb = calloc(n, sizeof *nb);
    if (!nb)
        return;
    struct entry **ob = buckets(t);
    for (unsigned i = 0; i < t->nbBuckets; i++) {
        struct entry *e = ob[i], *next;
        for (; e; e = next) {
            next = e->next;
            unsigned h = hash_of(t, e->data) & (n - 1);
            e->next = nb[h];
            nb[h] = e;
        }
    }
    free(ob);
    t->buckets = nb;
    t->nbBuckets = n;
}

/* Put data in the table. Return the entry that data replaces, or null. */
void *
NXHashInsert(NXHashTable *t, const void *data)
{
    struct entry *e = find(t, data);
    if (e) {
        void *old = (void *)e->data;
        e->data = data;
        return old;
    }
    if (t->count >= t->nbBuckets)
        grow(t);
    e = malloc(sizeof *e);
    if (!e)
        return NULL;
    unsigned h = hash_of(t, data) & (t->nbBuckets - 1);
    e->data = data;
    e->next = buckets(t)[h];
    buckets(t)[h] = e;
    t->count++;
    return NULL;
}

/* Put data in the table if no entry is equal to it. Return the entry in
 * the table. */
void *
NXHashInsertIfAbsent(NXHashTable *t, const void *data)
{
    struct entry *e = find(t, data);
    if (e)
        return (void *)e->data;
    NXHashInsert(t, data);
    return (void *)data;
}

/* Remove the entry that is equal to data. Return it, or null. */
void *
NXHashRemove(NXHashTable *t, const void *data)
{
    struct entry **p = &buckets(t)[hash_of(t, data) & (t->nbBuckets - 1)];
    for (; *p; p = &(*p)->next) {
        if (equal(t, (*p)->data, data)) {
            struct entry *e = *p;
            void *old = (void *)e->data;
            *p = e->next;
            free(e);
            t->count--;
            return old;
        }
    }
    return NULL;
}

/* Return the start position for NXNextHashState. */
NXHashState
NXInitHashState(NXHashTable *t)
{
    NXHashState s = { (int)t->nbBuckets, 0 };
    return s;
}

/* Put the next entry in *data and return 1, or return 0 after the last
 * entry. Do not change the table during the iteration. */
int
NXNextHashState(NXHashTable *t, NXHashState *s, void **data)
{
    while (s->i > 0) {
        struct entry *e = buckets(t)[s->i - 1];
        for (int k = 0; e && k < s->j; k++)
            e = e->next;
        if (e) {
            s->j++;
            *data = (void *)e->data;
            return 1;
        }
        s->i--;
        s->j = 0;
    }
    return 0;
}

/* Hash a pointer: mix the bits of the address. */
unsigned
NXPtrHash(const void *info, const void *data)
{
    (void)info;
    uintptr_t p = (uintptr_t)data;
    return (unsigned)(p ^ (p >> 7) ^ (p >> 16));
}

/* Hash a string (null gives 0). */
unsigned
NXStrHash(const void *info, const void *data)
{
    (void)info;
    unsigned h = 0;
    for (const unsigned char *s = data; s && *s; s++)
        h = h * 31 + *s;
    return h;
}

/* Return nonzero if the two pointers are equal. */
int
NXPtrIsEqual(const void *info, const void *a, const void *b)
{
    (void)info;
    return a == b;
}

/* Return nonzero if the two strings are equal (null is equal to
 * null). */
int
NXStrIsEqual(const void *info, const void *a, const void *b)
{
    (void)info;
    if (a == b)
        return 1;
    if (!a || !b)
        return 0;
    return strcmp(a, b) == 0;
}

/* Do nothing: the free function for data that the table does not own. */
void
NXNoEffectFree(const void *info, void *data)
{
    (void)info;
    (void)data;
}

/* Release data with free. */
void
NXReallyFree(const void *info, void *data)
{
    (void)info;
    free(data);
}

/* Hash the pointer at the start of a structure. */
static unsigned
ptr_key_hash(const void *info, const void *data)
{
    return NXPtrHash(info, *(void *const *)data);
}

/* Compare the pointers at the start of two structures. */
static int
ptr_key_equal(const void *info, const void *a, const void *b)
{
    (void)info;
    return *(void *const *)a == *(void *const *)b;
}

/* Hash the string at the start of a structure. */
static unsigned
str_key_hash(const void *info, const void *data)
{
    return NXStrHash(info, *(const char *const *)data);
}

/* Compare the strings at the start of two structures. */
static int
str_key_equal(const void *info, const void *a, const void *b)
{
    return NXStrIsEqual(info, *(const char *const *)a, *(const char *const *)b);
}

const NXHashTablePrototype NXPtrPrototype = { NXPtrHash, NXPtrIsEqual, NXNoEffectFree, 0 };
const NXHashTablePrototype NXStrPrototype = { NXStrHash, NXStrIsEqual, NXNoEffectFree, 0 };
const NXHashTablePrototype NXPtrStructKeyPrototype = { ptr_key_hash, ptr_key_equal,
                                                       NXReallyFree, 0 };
const NXHashTablePrototype NXStrStructKeyPrototype = { str_key_hash, str_key_equal,
                                                       NXReallyFree, 0 };

/* The table of unique strings. */
static NXHashTable *atoms;

/* Return the unique string that is equal to string. If there is none,
 * keep string itself (do not copy it). */
NXAtom
NXUniqueStringNoCopy(const char *string)
{
    if (!string)
        return NULL;
    if (!atoms && !(atoms = NXCreateHashTable(NXStrPrototype, 64, NULL)))
        return NULL;
    return NXHashInsertIfAbsent(atoms, string);
}

/* Return the unique string that is equal to the first length bytes of
 * buffer (up to a null byte). */
NXAtom
NXUniqueStringWithLength(const char *buffer, int length)
{
    char tmp[length + 1];
    memcpy(tmp, buffer, length);
    tmp[length] = '\0';
    if (atoms) {
        NXAtom a = NXHashGet(atoms, tmp);
        if (a)
            return a;
    }
    char *copy = malloc(strlen(tmp) + 1);
    if (!copy)
        return NULL;
    strcpy(copy, tmp);
    return NXUniqueStringNoCopy(copy);
}

/* Return the unique string that is equal to buffer. */
NXAtom
NXUniqueString(const char *buffer)
{
    return buffer ? NXUniqueStringWithLength(buffer, (int)strlen(buffer)) : NULL;
}

/* Return a copy of buffer in zone. */
char *
NXCopyStringBufferFromZone(const char *buffer, NXZone *zone)
{
    size_t n = strlen(buffer) + 1;
    char *s = zone ? NXZoneMalloc(zone, n) : malloc(n);
    if (s)
        memcpy(s, buffer, n);
    return s;
}

/* Return a copy of buffer. */
char *
NXCopyStringBuffer(const char *buffer)
{
    return NXCopyStringBufferFromZone(buffer, NULL);
}
