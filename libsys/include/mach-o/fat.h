/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Fat (multiple processor) files (NeXTSTEP SDK). The header is always in
 * big-endian byte order. */
#ifndef _MACH_O_FAT_H_
#define _MACH_O_FAT_H_

#include <mach/machine.h>

#define FAT_MAGIC 0xcafebabe
#define FAT_CIGAM 0xbebafeca

/* The header of a fat file. */
struct fat_header {
    unsigned long magic;
    unsigned long nfat_arch;
};

/* One processor slice of a fat file. */
struct fat_arch {
    cpu_type_t cputype;
    cpu_subtype_t cpusubtype;
    unsigned long offset;
    unsigned long size;
    unsigned long align;
};

#endif /* _MACH_O_FAT_H_ */
