/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Chunks: blocks of memory that grow. A chunk starts with an NXChunk.
 * The counts are in bytes and include the NXChunk.
 */
#ifndef CHUNK_H
#define CHUNK_H

#include <objc/zone.h>

/* The header of a chunk. */
typedef struct _NXChunk {
    short growby;  /* the minimum increment */
    int allocated; /* the bytes that are allocated */
    int used;      /* the bytes that are used */
} NXChunk;

#ifdef __cplusplus
extern "C" {
#endif

extern NXChunk *NXChunkMalloc(int growBy, int initUsed);
extern NXChunk *NXChunkRealloc(NXChunk *pc);
extern NXChunk *NXChunkGrow(NXChunk *pc, int newUsed);
extern NXChunk *NXChunkCopy(NXChunk *pc, NXChunk *dpc);
extern NXChunk *NXChunkZoneMalloc(int growBy, int initUsed, NXZone *zone);
extern NXChunk *NXChunkZoneRealloc(NXChunk *pc, NXZone *zone);
extern NXChunk *NXChunkZoneGrow(NXChunk *pc, int newUsed, NXZone *zone);
extern NXChunk *NXChunkZoneCopy(NXChunk *pc, NXChunk *dpc, NXZone *zone);

#ifdef __cplusplus
}
#endif

#endif /* CHUNK_H */
