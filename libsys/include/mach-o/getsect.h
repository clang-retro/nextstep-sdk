/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Find segments and sections of the program in memory (NeXTSTEP SDK). */
#ifndef _MACH_O_GETSECT_H_
#define _MACH_O_GETSECT_H_

#include <mach-o/loader.h>

#ifdef __cplusplus
extern "C" {
#endif
const struct section *getsectbyname(const char *segname, const char *sectname);
char *getsectdata(const char *segname, const char *sectname, int *size);
char *getsectdatafromlib(const char *libname, const char *segname, const char *sectname, int *size);
const struct section *getsectbynamefromheader(const struct mach_header *mhp, const char *segname,
                                              const char *sectname);
char *getsectdatafromheader(const struct mach_header *mhp, const char *segname,
                            const char *sectname, int *size);
const struct segment_command *getsegbyname(const char *segname);
struct mach_header **getmachheaders(void);
#ifdef __cplusplus
}
#endif

#endif /* _MACH_O_GETSECT_H_ */
