/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Architecture names and the choice of a slice in a fat file.
 */
#include <mach-o/arch.h>
#include <stddef.h>
#include <string.h>

static const NXArchInfo archs[] = {
    { "m68k", CPU_TYPE_MC680x0, CPU_SUBTYPE_MC680x0_ALL, NX_BigEndian, "Motorola 68K" },
    { "i386", CPU_TYPE_I386, CPU_SUBTYPE_I386_ALL, NX_LittleEndian, "Intel 80x86" },
    { "hppa", CPU_TYPE_HPPA, CPU_SUBTYPE_HPPA_ALL, NX_BigEndian, "HP-PA" },
    { "sparc", CPU_TYPE_SPARC, CPU_SUBTYPE_SPARC_ALL, NX_BigEndian, "SPARC" },
    { "m88k", CPU_TYPE_MC88000, CPU_SUBTYPE_MC88000_ALL, NX_BigEndian, "Motorola 88K" },
    { "i860", CPU_TYPE_I860, CPU_SUBTYPE_I860_ALL, NX_BigEndian, "Intel 860" },
    { "m68030", CPU_TYPE_MC680x0, CPU_SUBTYPE_MC68030_ONLY, NX_BigEndian, "Motorola 68030" },
    { "m68040", CPU_TYPE_MC680x0, CPU_SUBTYPE_MC68040, NX_BigEndian, "Motorola 68040" },
    { "i486", CPU_TYPE_I386, CPU_SUBTYPE_486, NX_LittleEndian, "Intel 80486" },
    { "i486SX", CPU_TYPE_I386, CPU_SUBTYPE_486SX, NX_LittleEndian, "Intel 80486SX" },
    { "pentium", CPU_TYPE_I386, CPU_SUBTYPE_586, NX_LittleEndian, "Intel Pentium" },
    { "hppa7100LC", CPU_TYPE_HPPA, CPU_SUBTYPE_HPPA_7100LC, NX_BigEndian, "HP-PA 7100LC" },
    { NULL, 0, 0, NX_UnknownByteOrder, NULL },
};

/* Return the table of all known architectures. A null name ends it. */
const NXArchInfo *
NXGetAllArchInfos(void)
{
    return archs;
}

/* Return the architecture of this processor. */
const NXArchInfo *
NXGetLocalArchInfo(void)
{
#ifdef __m68k__
    return &archs[0];
#else
    return &archs[1];
#endif
}

/* Return the architecture with the name name, or null. */
const NXArchInfo *
NXGetArchInfoFromName(const char *name)
{
    for (const NXArchInfo *a = archs; a->name; a++)
        if (!strcmp(a->name, name))
            return a;
    return NULL;
}

/* Return the architecture for a processor type and subtype. The subtype
 * CPU_SUBTYPE_MULTIPLE gives the family. Return null if it is not known. */
const NXArchInfo *
NXGetArchInfoFromCpuType(cpu_type_t cputype, cpu_subtype_t cpusubtype)
{
    for (const NXArchInfo *a = archs; a->name; a++)
        if (a->cputype == cputype &&
            (cpusubtype == CPU_SUBTYPE_MULTIPLE || a->cpusubtype == cpusubtype))
            return a;
    return NULL;
}

/* Return the best slice for the processor type and subtype in the fat
 * entries, or null. An exact subtype is best; the "all" subtype of the
 * family is next; any slice of the family is last. */
struct fat_arch *
NXFindBestFatArch(cpu_type_t cputype, cpu_subtype_t cpusubtype, struct fat_arch *fa,
                  unsigned long n)
{
    struct fat_arch *all = NULL, *any = NULL;
    for (unsigned long i = 0; i < n; i++) {
        if (fa[i].cputype != cputype)
            continue;
        if (fa[i].cpusubtype == cpusubtype)
            return &fa[i];
        const NXArchInfo *fam = NXGetArchInfoFromCpuType(cputype, CPU_SUBTYPE_MULTIPLE);
        if (fam && fa[i].cpusubtype == fam->cpusubtype && !all)
            all = &fa[i];
        if (!any)
            any = &fa[i];
    }
    if (all)
        return all;
    /* A 68030-only program does not run on a 68040, and the reverse. */
    if (cputype == CPU_TYPE_MC680x0)
        return NULL;
    return any;
}

/* Return the subtype for an object that combines code for two subtypes
 * of a processor, or -1 if the code cannot be combined. */
cpu_subtype_t
NXCombineCpuSubtypes(cpu_type_t cputype, cpu_subtype_t a, cpu_subtype_t b)
{
    if (a == b)
        return a;
    if (cputype == CPU_TYPE_MC680x0) {
        if (a == CPU_SUBTYPE_MC680x0_ALL)
            return b;
        if (b == CPU_SUBTYPE_MC680x0_ALL)
            return a;
        return (cpu_subtype_t)-1;
    }
    if (cputype == CPU_TYPE_I386) {
        /* The newer processor runs the code of the older one. */
        int ra = a & 127, rb = b & 127;
        return ra > rb ? a : b;
    }
    if (cputype == CPU_TYPE_HPPA)
        return a > b ? a : b;
    return (cpu_subtype_t)-1;
}
