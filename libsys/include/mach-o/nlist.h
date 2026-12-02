/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Mach-O symbol table entries (NeXTSTEP SDK). */
#ifndef _MACHO_NLIST_H_
#define _MACHO_NLIST_H_

/* One symbol. */
struct nlist {
    union {
        char *n_name;
        long n_strx;
    } n_un;
    unsigned char n_type;
    unsigned char n_sect;
    short n_desc;
    unsigned long n_value;
};

#define N_STAB 0xe0
#define N_PEXT 0x10
#define N_TYPE 0x0e
#define N_EXT  0x01

#define N_UNDF 0x0
#define N_ABS  0x2
#define N_SECT 0xe
#define N_INDR 0xa

#define NO_SECT  0
#define MAX_SECT 255

#define REFERENCE_TYPE                        0xf
#define REFERENCE_FLAG_UNDEFINED_NON_LAZY     0
#define REFERENCE_FLAG_UNDEFINED_LAZY         1
#define REFERENCE_FLAG_DEFINED                2
#define REFERENCE_FLAG_PRIVATE_DEFINED        3
#define REFERENCE_FLAG_PRIVATE_UNDEFINED_NON_LAZY 4
#define REFERENCE_FLAG_PRIVATE_UNDEFINED_LAZY 5
#define REFERENCED_DYNAMICALLY                0x0010
#define N_DESC_DISCARDED                      0x8000

#ifdef __cplusplus
extern "C" {
#endif
int nlist(const char *filename, struct nlist *list);
#ifdef __cplusplus
}
#endif

#endif /* _MACHO_NLIST_H_ */
