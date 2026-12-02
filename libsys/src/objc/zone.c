/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Memory zones. All blocks come from malloc, so free can release a block
 * of any zone. A table records the zone of each block that a zone other
 * than the default zone allocated. NXDestroyZone releases the blocks of
 * the zone that are still in the table.
 */
#include <malloc.h>
#include <objc/hashtable.h>
#include <objc/zone.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* A zone: the public functions, then the private data. */
struct zone {
    NXZone z;
    struct zone *parent;
    char name[32];
};

/* A record of one block: its address and its zone. */
struct owner {
    void *ptr;
    struct zone *zone;
};

static NXHashTable *owners;

/* Return the record of block ptr, or null. */
static struct owner *
owner_of(void *ptr)
{
    struct owner key = { ptr, NULL };
    return owners ? NXHashGet(owners, &key) : NULL;
}

/* Record that zone z owns block ptr. */
static void
record(void *ptr, struct zone *z)
{
    if (!owners)
        owners = NXCreateHashTable(NXPtrStructKeyPrototype, 64, NULL);
    struct owner *o = owner_of(ptr);
    if (o) {
        o->zone = z;
        return;
    }
    if (!owners || !(o = malloc(sizeof *o)))
        return;
    o->ptr = ptr;
    o->zone = z;
    NXHashInsert(owners, o);
}

/* Remove the record of block ptr. */
static void
forget(void *ptr)
{
    struct owner key = { ptr, NULL };
    struct owner *o = owners ? NXHashRemove(owners, &key) : NULL;
    free(o);
}

/* Allocate size bytes in the default zone. */
static void *
default_malloc(NXZone *z, size_t size)
{
    (void)z;
    return malloc(size);
}

/* Change the size of block ptr in the default zone. */
static void *
default_realloc(NXZone *z, void *ptr, size_t size)
{
    (void)z;
    void *p = realloc(ptr, size);
    if (p && ptr && p != ptr && owner_of(ptr))
        forget(ptr);
    return p;
}

/* Release block ptr. */
static void
default_free(NXZone *z, void *ptr)
{
    (void)z;
    if (ptr && owner_of(ptr))
        forget(ptr);
    free(ptr);
}

/* The default zone cannot be destroyed. */
static void
default_destroy(NXZone *z)
{
    (void)z;
}

static struct zone default_zone = {
    { default_realloc, default_malloc, default_free, default_destroy }, NULL, "default"
};

/* Allocate size bytes in zone z. */
static void *
zone_malloc(NXZone *z, size_t size)
{
    void *p = malloc(size);
    if (p)
        record(p, (struct zone *)z);
    return p;
}

/* Change the size of block ptr in zone z. */
static void *
zone_realloc(NXZone *z, void *ptr, size_t size)
{
    void *p = realloc(ptr, size);
    if (p) {
        if (ptr && p != ptr)
            forget(ptr);
        record(p, (struct zone *)z);
    }
    return p;
}

/* Release block ptr of zone z. */
static void
zone_free(NXZone *z, void *ptr)
{
    (void)z;
    if (!ptr)
        return;
    forget(ptr);
    free(ptr);
}

/* Release all blocks of zone z, and z. */
static void
zone_destroy(NXZone *z)
{
    if (owners) {
        int again = 1;
        while (again) {
            again = 0;
            NXHashState s = NXInitHashState(owners);
            void *d;
            while (NXNextHashState(owners, &s, &d)) {
                struct owner *o = d;
                if (o->zone == (struct zone *)z) {
                    void *ptr = o->ptr;
                    forget(ptr);
                    free(ptr);
                    again = 1;
                    break;
                }
            }
        }
    }
    free(z);
}

/* Return the default zone, which is malloc. */
NXZone *
NXDefaultMallocZone(void)
{
    return &default_zone.z;
}

/* Make a zone. The sizes and canFree are hints, which are not used. */
NXZone *
NXCreateZone(size_t startSize, size_t granularity, int canFree)
{
    return NXCreateChildZone(&default_zone.z, startSize, granularity, canFree);
}

/* Make a zone that is a child of parent. */
NXZone *
NXCreateChildZone(NXZone *parent, size_t startSize, size_t granularity, int canFree)
{
    (void)startSize;
    (void)granularity;
    (void)canFree;
    struct zone *z = calloc(1, sizeof *z);
    if (!z)
        return NULL;
    z->z.malloc = zone_malloc;
    z->z.realloc = zone_realloc;
    z->z.free = zone_free;
    z->z.destroy = zone_destroy;
    z->parent = (struct zone *)parent;
    return &z->z;
}

/* Give the blocks of zone z to its parent zone, and release z. */
void
NXMergeZone(NXZone *z)
{
    struct zone *zz = (struct zone *)z;
    struct zone *parent = zz->parent ? zz->parent : &default_zone;
    if (z == &default_zone.z)
        return;
    if (owners) {
        NXHashState s = NXInitHashState(owners);
        void *d;
        while (NXNextHashState(owners, &s, &d)) {
            struct owner *o = d;
            if (o->zone == zz)
                o->zone = parent == &default_zone ? NULL : parent;
        }
    }
    free(zz);
}

/* Allocate an array of n elements of size bytes in zone z, and set it to
 * zero. */
void *
NXZoneCalloc(NXZone *z, size_t n, size_t size)
{
    if (size && n > (size_t)-1 / size)
        return NULL;
    void *p = NXZoneMalloc(z, n * size);
    if (p)
        memset(p, 0, n * size);
    return p;
}

/* Return the zone of block ptr. */
NXZone *
NXZoneFromPtr(void *ptr)
{
    struct owner *o = owner_of(ptr);
    return o && o->zone ? &o->zone->z : &default_zone.z;
}

/* Write the zone and the size of block ptr to the standard error. */
void
NXZonePtrInfo(void *ptr)
{
    struct zone *z = (struct zone *)NXZoneFromPtr(ptr);
    fprintf(stderr, "%p: zone %p (%s), %lu bytes\n", ptr, (void *)z, z->name[0] ? z->name : "?",
            (unsigned long)malloc_usable_size(ptr));
}

/* Check the heap. Return 0 if it is correct. picolibc's malloc has no
 * check, so this always returns 0. */
int
NXMallocCheck(void)
{
    return 0;
}

/* Give the name name to zone z. */
void
NXNameZone(NXZone *z, const char *name)
{
    struct zone *zz = (struct zone *)z;
    strncpy(zz->name, name, sizeof zz->name - 1);
    zz->name[sizeof zz->name - 1] = '\0';
}
