/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* StreamTable: a HashTable that keeps each value as an archive in a
 * typed stream buffer (NeXTSTEP SDK). */
#ifndef _OBJC_STREAMTABLE_H_
#define _OBJC_STREAMTABLE_H_

#include <objc/HashTable.h>

@interface StreamTable : HashTable

+ new;
+ newKeyDesc:(const char *)aKeyDesc;
- init;
- initKeyDesc:(const char *)aKeyDesc;
- free;
- freeObjects;
- valueForStreamKey:(const void *)aKey;
- insertStreamKey:(const void *)aKey value:aValue;
- removeStreamKey:(const void *)aKey;
- (NXHashState)initStreamState;
- (BOOL)nextStreamState:(NXHashState *)aState key:(const void **)aKey value:(id *)aValue;
- write:(NXTypedStream *)stream;
- read:(NXTypedStream *)stream;

@end

#endif /* _OBJC_STREAMTABLE_H_ */
