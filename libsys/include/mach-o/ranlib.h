/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The table of contents of an archive (NeXTSTEP SDK). */
#ifndef _MACH_O_RANLIB_H_
#define _MACH_O_RANLIB_H_

#define SYMDEF        "__.SYMDEF"
#define SYMDEF_SORTED "__.SYMDEF SORTED"

/* One entry of the table of contents: a symbol name and the offset of
 * the archive member that defines it. */
struct ranlib {
    union {
        unsigned long ran_strx;
        char *ran_name;
    } ran_un;
    unsigned long ran_off;
};

#endif /* _MACH_O_RANLIB_H_ */
