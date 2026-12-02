/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* A memory stream on a section of a Mach-O file. */
#include "../macho/machofile.h"
#include <mach-o/loader.h>
#include <stdlib.h>
#include <streams/streams.h>
#include <string.h>

/* Open a read-only memory stream with a copy of section sectionName of
 * segment segmentName in the Mach-O file fileName. Return null if the
 * file or the section is not there. */
NXStream *
NXGetStreamOnSection(const char *fileName, const char *segmentName, const char *sectionName)
{
    struct machofile mf;
    NXStream *s = NULL;
    if (__nx_read_macho(fileName, &mf) < 0)
        return NULL;
    const unsigned char *mh = mf.mh;
    uint32_t ncmds = __nx_mo32(&mf, mh + 16);
    const unsigned char *lc = mh + 28;
    for (uint32_t i = 0; i < ncmds && !s; i++) {
        uint32_t cmd = __nx_mo32(&mf, lc), cmdsize = __nx_mo32(&mf, lc + 4);
        if (cmd == LC_SEGMENT) {
            uint32_t nsects = __nx_mo32(&mf, lc + 48);
            const unsigned char *sect = lc + 56;
            for (uint32_t k = 0; k < nsects; k++, sect += 68) {
                if (strncmp((const char *)sect, sectionName, 16) ||
                    strncmp((const char *)sect + 16, segmentName, 16))
                    continue;
                uint32_t size = __nx_mo32(&mf, sect + 36);
                uint32_t off = __nx_mo32(&mf, sect + 40);
                uint32_t flags = __nx_mo32(&mf, sect + 56);
                char *copy = malloc(size ? size : 1);
                if (!copy)
                    break;
                if ((flags & 0xff) == S_ZEROFILL || off == 0)
                    memset(copy, 0, size);
                else if (off + (unsigned long)size <= mf.size)
                    memcpy(copy, mh + off, size);
                else {
                    free(copy);
                    break;
                }
                s = NXOpenMemory(copy, (int)size, NX_READONLY);
                /* The stream owns the copy: NXCloseMemory can free it. */
                s->flags &= ~NX_USER_OWNS_BUF;
                break;
            }
        }
        if (cmdsize < 8)
            break;
        lc += cmdsize;
    }
    free(mf.data);
    return s;
}
