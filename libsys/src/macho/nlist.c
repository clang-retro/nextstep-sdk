/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Read the symbol table of a Mach-O file. */
#include "machofile.h"
#include <mach-o/loader.h>
#include <mach-o/nlist.h>
#include <stdlib.h>
#include <string.h>

/* For each entry of list (up to an entry with a null or empty name), find
 * the symbol with that name in the file filename and fill in its type,
 * section, description and value. A symbol that is not found gets zeros.
 * Return the number of symbols that were not found, or -1 on an error. */
int
nlist(const char *filename, struct nlist *list)
{
    struct machofile mf;
    int missing = 0;
    struct nlist *p;
    for (p = list; p->n_un.n_name && p->n_un.n_name[0]; p++) {
        p->n_type = 0;
        p->n_sect = 0;
        p->n_desc = 0;
        p->n_value = 0;
        missing++;
    }
    if (__nx_read_macho(filename, &mf) < 0)
        return -1;
    const unsigned char *mh = mf.mh;
    uint32_t ncmds = __nx_mo32(&mf, mh + 16);
    const unsigned char *lc = mh + 28;
    for (uint32_t i = 0; i < ncmds; i++) {
        if (lc + 8 > mh + mf.size)
            break;
        uint32_t cmd = __nx_mo32(&mf, lc), cmdsize = __nx_mo32(&mf, lc + 4);
        if (cmd == LC_SYMTAB) {
            uint32_t symoff = __nx_mo32(&mf, lc + 8), nsyms = __nx_mo32(&mf, lc + 12);
            uint32_t stroff = __nx_mo32(&mf, lc + 16), strsize = __nx_mo32(&mf, lc + 20);
            if (symoff + 12UL * nsyms > mf.size || stroff + (unsigned long)strsize > mf.size)
                break;
            const char *strs = (const char *)mh + stroff;
            for (uint32_t k = 0; k < nsyms && missing; k++) {
                const unsigned char *s = mh + symoff + 12 * k;
                uint32_t strx = __nx_mo32(&mf, s);
                if (strx == 0 || strx >= strsize)
                    continue;
                const char *name = strs + strx;
                for (p = list; p->n_un.n_name && p->n_un.n_name[0]; p++) {
                    if (p->n_type == 0 && p->n_value == 0 && !strcmp(p->n_un.n_name, name)) {
                        p->n_type = s[4];
                        p->n_sect = s[5];
                        p->n_desc = (short)__nx_mo16(&mf, s + 6);
                        p->n_value = __nx_mo32(&mf, s + 8);
                        missing--;
                        break;
                    }
                }
            }
            break;
        }
        if (cmdsize < 8)
            break;
        lc += cmdsize;
    }
    free(mf.data);
    return missing;
}
