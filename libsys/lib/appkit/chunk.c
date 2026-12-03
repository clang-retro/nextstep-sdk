/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Chunks: blocks of memory that grow. The counts include the NXChunk header. */
#include <appkit/chunk.h>
#include <string.h>

/* Returns the zone to use: the default zone if zone is NULL. */
static NXZone *
zone_of(NXZone *zone)
{
    return zone ? zone : NXDefaultMallocZone();
}

/* Allocates a chunk with initUsed bytes in use. */
NXChunk *
NXChunkZoneMalloc(int growBy, int initUsed, NXZone *zone)
{
    int size = initUsed > (int)sizeof(NXChunk) ? initUsed : (int)sizeof(NXChunk);
    NXChunk *pc;
    if (growBy > 0 && size < growBy)
        size = growBy;
    pc = NXZoneMalloc(zone_of(zone), size);
    if (!pc)
        return NULL;
    memset(pc, 0, size);
    pc->growby = growBy;
    pc->allocated = size;
    pc->used = initUsed > (int)sizeof(NXChunk) ? initUsed : (int)sizeof(NXChunk);
    return pc;
}

/* Allocates a chunk in the default zone. */
NXChunk *
NXChunkMalloc(int growBy, int initUsed)
{
    return NXChunkZoneMalloc(growBy, initUsed, NULL);
}

/* Changes the allocation of a chunk to size bytes. */
static NXChunk *
resize(NXChunk *pc, int size, NXZone *zone)
{
    NXChunk *n = NXZoneRealloc(zone_of(zone), pc, size);
    if (!n)
        return NULL;
    if (size > n->allocated)
        memset((char *)n + n->allocated, 0, size - n->allocated);
    n->allocated = size;
    return n;
}

/* Makes the chunk larger by its growby value (or by half if growby is 0). */
NXChunk *
NXChunkZoneRealloc(NXChunk *pc, NXZone *zone)
{
    int add = pc->growby > 0 ? pc->growby : pc->allocated / 2 + 16;
    return resize(pc, pc->allocated + add, zone);
}

/* Makes a chunk larger in the default zone. */
NXChunk *
NXChunkRealloc(NXChunk *pc)
{
    return NXChunkZoneRealloc(pc, NULL);
}

/*
 * Sets the bytes in use to newUsed. If the chunk is too small, the
 * function makes it larger by a multiple of growby. Returns the chunk,
 * which can be at a new address.
 */
NXChunk *
NXChunkZoneGrow(NXChunk *pc, int newUsed, NXZone *zone)
{
    if (newUsed > pc->allocated) {
        int size = pc->allocated;
        int add = pc->growby > 0 ? pc->growby : 16;
        while (size < newUsed)
            size += add > size / 2 ? add : size / 2;
        pc = resize(pc, size, zone);
        if (!pc)
            return NULL;
    }
    pc->used = newUsed;
    return pc;
}

/* Sets the bytes in use in the default zone. */
NXChunk *
NXChunkGrow(NXChunk *pc, int newUsed)
{
    return NXChunkZoneGrow(pc, newUsed, NULL);
}

/*
 * Copies the used bytes of pc to dpc. The function makes dpc larger if
 * necessary, and keeps the growby value of dpc. Returns dpc.
 */
NXChunk *
NXChunkZoneCopy(NXChunk *pc, NXChunk *dpc, NXZone *zone)
{
    short growby = dpc->growby;
    if (pc->used > dpc->allocated) {
        dpc = resize(dpc, pc->used, zone);
        if (!dpc)
            return NULL;
    }
    memcpy((char *)dpc + sizeof(NXChunk), (char *)pc + sizeof(NXChunk), pc->used - sizeof(NXChunk));
    dpc->used = pc->used;
    dpc->growby = growby;
    return dpc;
}

/* Copies a chunk in the default zone. */
NXChunk *
NXChunkCopy(NXChunk *pc, NXChunk *dpc)
{
    return NXChunkZoneCopy(pc, dpc, NULL);
}
