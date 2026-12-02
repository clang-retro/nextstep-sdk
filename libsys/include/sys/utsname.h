/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* System name (NeXTSTEP SDK). The layout is that of the NeXTSTEP
 * kernel. */
#ifndef _SYS_UTSNAME_H
#define _SYS_UTSNAME_H

#define _SYS_NAMELEN 32

/* The names of the system. */
struct utsname {
    char sysname[_SYS_NAMELEN];
    char nodename[_SYS_NAMELEN];
    char release[_SYS_NAMELEN];
    char version[_SYS_NAMELEN];
    char machine[_SYS_NAMELEN];
};

#ifdef __cplusplus
extern "C" {
#endif
int uname(struct utsname *);
#ifdef __cplusplus
}
#endif

#endif /* _SYS_UTSNAME_H */
