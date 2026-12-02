/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Processor types and subtypes (NeXTSTEP SDK). The values are those of
 * the Mach-O format. */
#ifndef _MACH_MACHINE_H_
#define _MACH_MACHINE_H_

typedef int cpu_type_t;
typedef int cpu_subtype_t;

#define CPU_TYPE_ANY     (-1)
#define CPU_TYPE_VAX     1
#define CPU_TYPE_ROMP    2
#define CPU_TYPE_NS32032 4
#define CPU_TYPE_NS32332 5
#define CPU_TYPE_MC680x0 6
#define CPU_TYPE_I386    7
#define CPU_TYPE_MIPS    8
#define CPU_TYPE_NS32532 9
#define CPU_TYPE_HPPA    11
#define CPU_TYPE_ARM     12
#define CPU_TYPE_MC88000 13
#define CPU_TYPE_SPARC   14
#define CPU_TYPE_I860    15
#define CPU_TYPE_I860_LITTLE 16
#define CPU_TYPE_RS6000  17
#define CPU_TYPE_MC98000 18

#define CPU_SUBTYPE_MULTIPLE (-1)

#define CPU_SUBTYPE_MC680x0_ALL  1
#define CPU_SUBTYPE_MC68030      1
#define CPU_SUBTYPE_MC68040      2
#define CPU_SUBTYPE_MC68030_ONLY 3

#define CPU_SUBTYPE_I386_ALL 3
#define CPU_SUBTYPE_386      3
#define CPU_SUBTYPE_486      4
#define CPU_SUBTYPE_486SX    (4 + 128)
#define CPU_SUBTYPE_586      5
#define CPU_SUBTYPE_586SX    (5 + 128)

#define CPU_SUBTYPE_HPPA_ALL    0
#define CPU_SUBTYPE_HPPA_7100   0
#define CPU_SUBTYPE_HPPA_7100LC 1

#define CPU_SUBTYPE_SPARC_ALL 0

#define CPU_SUBTYPE_MC88000_ALL 0
#define CPU_SUBTYPE_I860_ALL    0

#endif /* _MACH_MACHINE_H_ */
