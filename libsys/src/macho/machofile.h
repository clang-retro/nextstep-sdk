/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Internal: read a Mach-O file from the disk. */
#ifndef LIBSYS_MACHOFILE_H
#define LIBSYS_MACHOFILE_H

#include <stdint.h>

/* A Mach-O file (or the slice of a fat file for this processor) in
 * memory. */
struct machofile {
    unsigned char *data; /* the whole file (free it) */
    unsigned char *mh;   /* the Mach-O header */
    unsigned long size;  /* the size of the slice */
    int swapped;         /* nonzero if the byte order is not the host's */
};

/* Read the file name. Return 0 on success and -1 on an error. */
int __nx_read_macho(const char *name, struct machofile *mf);

/* Read a 32-bit word of the file at p. */
static inline uint32_t
__nx_mo32(const struct machofile *mf, const void *p)
{
    uint32_t v;
    __builtin_memcpy(&v, p, 4);
    return mf->swapped ? __builtin_bswap32(v) : v;
}

/* Read a 16-bit word of the file at p. */
static inline uint16_t
__nx_mo16(const struct machofile *mf, const void *p)
{
    uint16_t v;
    __builtin_memcpy(&v, p, 2);
    return mf->swapped ? __builtin_bswap16(v) : v;
}

#endif
