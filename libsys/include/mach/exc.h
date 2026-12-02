/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Exception messages: the client side (NeXTSTEP SDK). */
#ifndef _MACH_EXC_H_
#define _MACH_EXC_H_

#include <mach/mach_types.h>

#ifdef __cplusplus
extern "C" {
#endif
kern_return_t exception_raise(port_t exception_port, port_t clear_port, port_t thread,
                              port_t task, int exception, int code, int subcode);
#ifdef __cplusplus
}
#endif

#endif /* _MACH_EXC_H_ */
