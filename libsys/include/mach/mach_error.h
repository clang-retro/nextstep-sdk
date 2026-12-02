/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Messages for Mach error codes (NeXTSTEP SDK). */
#ifndef _MACH_MACH_ERROR_H_
#define _MACH_MACH_ERROR_H_

#include <mach/kern_return.h>

#ifdef __cplusplus
extern "C" {
#endif
char *mach_error_string(kern_return_t error_value);
void mach_error(const char *str, kern_return_t error_value);
char *mach_errormsg(kern_return_t error_value);
#ifdef __cplusplus
}
#endif

#endif /* _MACH_MACH_ERROR_H_ */
