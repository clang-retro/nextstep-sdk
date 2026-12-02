/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* NXStringTable: a table of strings with string keys, read from and
 * written to "key" = "value"; files (NeXTSTEP SDK). */
#ifndef _OBJC_NXSTRINGTABLE_H_
#define _OBJC_NXSTRINGTABLE_H_

#include <objc/HashTable.h>

#define MAX_NXSTRINGTABLE_LENGTH 1024

@interface NXStringTable : HashTable

- init;
- free;
- (const char *)valueForStringKey:(const char *)aString;
- readFromStream:(NXStream *)stream;
- readFromFile:(const char *)fileName;
- writeToStream:(NXStream *)stream;
- writeToFile:(const char *)fileName;

@end

static inline const char *
NXLocalString(const char *key, const char *value, const char *comment)
{
    (void)comment;
    return value ? value : key;
}

#endif /* _OBJC_NXSTRINGTABLE_H_ */
