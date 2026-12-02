/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Mach-O relocation entries (NeXTSTEP SDK). */
#ifndef _MACHO_RELOC_H_
#define _MACHO_RELOC_H_

/* One relocation entry. The compiler puts the first bit field in the
 * most significant bits on a big-endian processor and in the least
 * significant bits on a little-endian processor, as the Mach-O format
 * needs. */
struct relocation_info {
    long r_address;
    unsigned int r_symbolnum : 24, r_pcrel : 1, r_length : 2, r_extern : 1, r_type : 4;
};

#define R_ABS       0
#define R_SCATTERED 0x80000000

/* A scattered relocation entry (the high bit of the first word is
 * set). */
struct scattered_relocation_info {
#ifdef __BIG_ENDIAN__
    unsigned int r_scattered : 1, r_pcrel : 1, r_length : 2, r_type : 4, r_address : 24;
#else
    unsigned int r_address : 24, r_type : 4, r_length : 2, r_pcrel : 1, r_scattered : 1;
#endif
    long r_value;
};

enum reloc_type_generic {
    GENERIC_RELOC_VANILLA,
    GENERIC_RELOC_PAIR,
    GENERIC_RELOC_SECTDIFF
};

#endif /* _MACHO_RELOC_H_ */
