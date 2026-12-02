/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Internal: read a Mach-O file from the disk, and find the slice for this
 * processor in a fat file. */
#include "machofile.h"
#include <fcntl.h>
#include <mach-o/arch.h>
#include <mach-o/fat.h>
#include <mach-o/loader.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

/* Read a big-endian 32-bit word. */
static uint32_t
be32(const unsigned char *p)
{
    return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3];
}

/* Read the file name into mf. Return 0 on success and -1 on an error. */
int
__nx_read_macho(const char *name, struct machofile *mf)
{
    struct stat st;
    int fd = open(name, O_RDONLY);
    if (fd < 0)
        return -1;
    if (fstat(fd, &st) < 0 || st.st_size < 28) {
        close(fd);
        return -1;
    }
    unsigned long size = (unsigned long)st.st_size;
    unsigned char *d = malloc(size);
    unsigned long got = 0;
    while (d && got < size) {
        ssize_t n = read(fd, d + got, size - got);
        if (n <= 0)
            break;
        got += (unsigned long)n;
    }
    close(fd);
    if (!d || got != size) {
        free(d);
        return -1;
    }
    mf->data = d;
    mf->mh = d;
    mf->size = size;
    if (be32(d) == FAT_MAGIC) {
        uint32_t n = be32(d + 4);
        const NXArchInfo *local = NXGetLocalArchInfo();
        struct fat_arch fa[16];
        if (n > 16 || 8 + 20 * n > size)
            goto bad;
        for (uint32_t i = 0; i < n; i++) {
            fa[i].cputype = (cpu_type_t)be32(d + 8 + 20 * i);
            fa[i].cpusubtype = (cpu_subtype_t)be32(d + 12 + 20 * i);
            fa[i].offset = be32(d + 16 + 20 * i);
            fa[i].size = be32(d + 20 + 20 * i);
            fa[i].align = be32(d + 24 + 20 * i);
        }
        struct fat_arch *best = NXFindBestFatArch(local->cputype, local->cpusubtype, fa, n);
        if (!best || best->offset + best->size > size || best->size < 28)
            goto bad;
        mf->mh = d + best->offset;
        mf->size = best->size;
    }
    uint32_t magic;
    __builtin_memcpy(&magic, mf->mh, 4);
    if (magic == MH_MAGIC)
        mf->swapped = 0;
    else if (magic == MH_CIGAM)
        mf->swapped = 1;
    else
        goto bad;
    return 0;
bad:
    free(d);
    return -1;
}
