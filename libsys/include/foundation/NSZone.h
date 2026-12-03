/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Memory zones. An NSZone is an NXZone of objc/zone.h. */
#ifndef _FOUNDATION_NSZONE_H_
#define _FOUNDATION_NSZONE_H_

#import <objc/objc.h>

@class NSString;

typedef struct _NXZone NSZone;

#ifdef __cplusplus
extern "C" {
#endif
NSZone *NSDefaultMallocZone(void);
NSZone *NSCreateZone(unsigned startSize, unsigned granularity, BOOL canFree);
void NSRecycleZone(NSZone *zone);
void NSSetZoneName(NSZone *zone, NSString *name);
NSString *NSZoneName(NSZone *zone);
void *NSZoneMalloc(NSZone *zone, unsigned size);
void *NSZoneRealloc(NSZone *zone, void *ptr, unsigned size);
void NSZoneFree(NSZone *zone, void *ptr);
void *NSZoneCalloc(NSZone *zone, unsigned numElems, unsigned byteSize);
NSZone *NSZoneFromPtr(void *ptr);
#ifdef __cplusplus
}
#endif

#endif /* _FOUNDATION_NSZONE_H_ */
