/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Messages for Mach exceptions (NeXTSTEP SDK). */
#ifndef _MACH_MACH_EXCEPTION_H_
#define _MACH_MACH_EXCEPTION_H_

#include <mach/exception.h>

#ifdef __cplusplus
extern "C" {
#endif
char *mach_exception_string(int exception);
void mach_exception(const char *str, int exception);
char *mach_NeXT_exception_string(int exception, int code, int subcode);
void mach_NeXT_exception(const char *str, int exception, int code, int subcode);
#ifdef __cplusplus
}
#endif

#endif /* _MACH_MACH_EXCEPTION_H_ */
