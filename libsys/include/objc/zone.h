/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Memory zones (NeXTSTEP SDK). A zone is a group of allocated blocks.
 * All blocks come from malloc, so free can release a block of any
 * zone. */
#ifndef _OBJC_ZONE_H_
#define _OBJC_ZONE_H_

#include <stddef.h>

/* A zone. Only the first four members are public. */
typedef struct _NXZone {
    void *(*realloc)(struct _NXZone *zonep, void *ptr, size_t size);
    void *(*malloc)(struct _NXZone *zonep, size_t size);
    void (*free)(struct _NXZone *zonep, void *ptr);
    void (*destroy)(struct _NXZone *zonep);
} NXZone;

#define NX_NOZONE ((NXZone *)0)

#define NXDestroyZone(zonep)            ((*(zonep)->destroy)(zonep))
#define NXZoneMalloc(zonep, size)       ((*(zonep)->malloc)(zonep, size))
#define NXZoneRealloc(zonep, ptr, size) ((*(zonep)->realloc)(zonep, ptr, size))
#define NXZoneFree(zonep, ptr)          ((*(zonep)->free)(zonep, ptr))

#ifdef __cplusplus
extern "C" {
#endif
NXZone *NXDefaultMallocZone(void);
NXZone *NXCreateZone(size_t startSize, size_t granularity, int canFree);
NXZone *NXCreateChildZone(NXZone *parentZone, size_t startSize, size_t granularity,
                          int canFree);
void NXMergeZone(NXZone *zonep);
void *NXZoneCalloc(NXZone *zonep, size_t numElems, size_t byteSize);
NXZone *NXZoneFromPtr(void *ptr);
void NXZonePtrInfo(void *ptr);
int NXMallocCheck(void);
void NXNameZone(NXZone *z, const char *name);
#ifdef __cplusplus
}
#endif

#endif /* _OBJC_ZONE_H_ */
