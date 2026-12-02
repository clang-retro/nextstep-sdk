/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Processor architecture names (NeXTSTEP SDK). */
#ifndef _MACH_O_ARCH_H_
#define _MACH_O_ARCH_H_

#include <architecture/byte_order.h>
#include <mach-o/fat.h>
#include <mach/machine.h>

/* The name, the processor type and the byte order of an architecture. */
typedef struct {
    const char *name;
    cpu_type_t cputype;
    cpu_subtype_t cpusubtype;
    enum NXByteOrder byteorder;
    const char *description;
} NXArchInfo;

#ifdef __cplusplus
extern "C" {
#endif
const NXArchInfo *NXGetAllArchInfos(void);
const NXArchInfo *NXGetLocalArchInfo(void);
const NXArchInfo *NXGetArchInfoFromName(const char *name);
const NXArchInfo *NXGetArchInfoFromCpuType(cpu_type_t cputype, cpu_subtype_t cpusubtype);
struct fat_arch *NXFindBestFatArch(cpu_type_t cputype, cpu_subtype_t cpusubtype,
                                   struct fat_arch *fat_archs, unsigned long nfat_archs);
cpu_subtype_t NXCombineCpuSubtypes(cpu_type_t cputype, cpu_subtype_t cpusubtype1,
                                   cpu_subtype_t cpusubtype2);
#ifdef __cplusplus
}
#endif

#endif /* _MACH_O_ARCH_H_ */
