/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Hash tables and unique strings (NeXTSTEP SDK). */
#ifndef _OBJC_LITTLE_HASHTABLE_H_
#define _OBJC_LITTLE_HASHTABLE_H_

#include <objc/objc.h>
#include <objc/zone.h>

/* The functions of a hash table. A null hash, isEqual or free gives the
 * pointer hash, pointer equality or no free. */
typedef struct {
    unsigned (*hash)(const void *info, const void *data);
    int (*isEqual)(const void *info, const void *data1, const void *data2);
    void (*free)(const void *info, void *data);
    int style;
} NXHashTablePrototype;

/* A hash table. The members are private. */
typedef struct {
    const NXHashTablePrototype *prototype;
    unsigned count;
    unsigned nbBuckets;
    void *buckets;
    const void *info;
} NXHashTable;

/* A position in a hash table, for NXNextHashState. */
typedef struct {
    int i;
    int j;
} NXHashState;

typedef const char *NXAtom;

#ifdef __cplusplus
extern "C" {
#endif
NXHashTable *NXCreateHashTableFromZone(NXHashTablePrototype prototype, unsigned capacity,
                                       const void *info, NXZone *zone);
NXHashTable *NXCreateHashTable(NXHashTablePrototype prototype, unsigned capacity,
                               const void *info);
void NXFreeHashTable(NXHashTable *table);
void NXEmptyHashTable(NXHashTable *table);
void NXResetHashTable(NXHashTable *table);
BOOL NXCompareHashTables(NXHashTable *table1, NXHashTable *table2);
NXHashTable *NXCopyHashTable(NXHashTable *table);
unsigned NXCountHashTable(NXHashTable *table);
int NXHashMember(NXHashTable *table, const void *data);
void *NXHashGet(NXHashTable *table, const void *data);
void *NXHashInsert(NXHashTable *table, const void *data);
void *NXHashInsertIfAbsent(NXHashTable *table, const void *data);
void *NXHashRemove(NXHashTable *table, const void *data);
NXHashState NXInitHashState(NXHashTable *table);
int NXNextHashState(NXHashTable *table, NXHashState *state, void **data);

unsigned NXPtrHash(const void *info, const void *data);
unsigned NXStrHash(const void *info, const void *data);
int NXPtrIsEqual(const void *info, const void *data1, const void *data2);
int NXStrIsEqual(const void *info, const void *data1, const void *data2);
void NXNoEffectFree(const void *info, void *data);
void NXReallyFree(const void *info, void *data);

extern const NXHashTablePrototype NXPtrPrototype;
extern const NXHashTablePrototype NXStrPrototype;
extern const NXHashTablePrototype NXPtrStructKeyPrototype;
extern const NXHashTablePrototype NXStrStructKeyPrototype;

NXAtom NXUniqueString(const char *buffer);
NXAtom NXUniqueStringWithLength(const char *buffer, int length);
NXAtom NXUniqueStringNoCopy(const char *string);
char *NXCopyStringBuffer(const char *buffer);
char *NXCopyStringBufferFromZone(const char *buffer, NXZone *zone);
#ifdef __cplusplus
}
#endif

#endif /* _OBJC_LITTLE_HASHTABLE_H_ */
