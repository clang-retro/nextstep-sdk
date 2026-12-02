/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Find segments and sections in the Mach-O header of the program, which
 * ld_classic puts in memory at _mh_execute_header.
 */
#include <mach-o/getsect.h>
#include <stddef.h>
#include <string.h>

extern const struct mach_header _mh_execute_header;

/* Return the segment command segname in the header mhp, or null. */
static const struct segment_command *
seg_in(const struct mach_header *mhp, const char *segname)
{
    const struct load_command *lc = (const void *)(mhp + 1);
    for (unsigned long i = 0; i < mhp->ncmds; i++) {
        if (lc->cmd == LC_SEGMENT) {
            const struct segment_command *sg = (const void *)lc;
            if (!strncmp(sg->segname, segname, sizeof sg->segname))
                return sg;
        }
        lc = (const void *)((const char *)lc + lc->cmdsize);
    }
    return NULL;
}

/* Return the section sectname of segment segname in the header mhp, or
 * null. */
const struct section *
getsectbynamefromheader(const struct mach_header *mhp, const char *segname, const char *sectname)
{
    const struct load_command *lc = (const void *)(mhp + 1);
    for (unsigned long i = 0; i < mhp->ncmds; i++) {
        if (lc->cmd == LC_SEGMENT) {
            const struct segment_command *sg = (const void *)lc;
            const struct section *s = (const void *)(sg + 1);
            for (unsigned long j = 0; j < sg->nsects; j++, s++)
                if (!strncmp(s->segname, segname, sizeof s->segname) &&
                    !strncmp(s->sectname, sectname, sizeof s->sectname))
                    return s;
        }
        lc = (const void *)((const char *)lc + lc->cmdsize);
    }
    return NULL;
}

/* Return the address of section sectname of segment segname in the
 * header mhp, and put its size in *size. Return null if it is not
 * there. */
char *
getsectdatafromheader(const struct mach_header *mhp, const char *segname, const char *sectname,
                      int *size)
{
    const struct section *s = getsectbynamefromheader(mhp, segname, sectname);
    if (!s) {
        *size = 0;
        return NULL;
    }
    *size = (int)s->size;
    return (char *)s->addr;
}

/* Return the section sectname of segment segname of the program, or
 * null. */
const struct section *
getsectbyname(const char *segname, const char *sectname)
{
    return getsectbynamefromheader(&_mh_execute_header, segname, sectname);
}

/* Return the address of section sectname of segment segname of the
 * program, and put its size in *size. */
char *
getsectdata(const char *segname, const char *sectname, int *size)
{
    return getsectdatafromheader(&_mh_execute_header, segname, sectname, size);
}

/* Return the segment command segname of the program, or null. */
const struct segment_command *
getsegbyname(const char *segname)
{
    return seg_in(&_mh_execute_header, segname);
}

/* Return a null-terminated list of the Mach-O headers in memory. A
 * static program has only its own header. */
struct mach_header **
getmachheaders(void)
{
    static struct mach_header *list[2];
    list[0] = (struct mach_header *)&_mh_execute_header;
    list[1] = NULL;
    return list;
}

/* Return the address of section sectname of segment segname of the
 * shared library libname, and put its size in *size. A static program
 * has no shared libraries, so put 0 in *size and return null. */
char *
getsectdatafromlib(const char *libname, const char *segname, const char *sectname, int *size)
{
    (void)libname;
    (void)segname;
    (void)sectname;
    if (size)
        *size = 0;
    return NULL;
}
