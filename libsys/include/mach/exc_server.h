/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Exception messages: the server side (NeXTSTEP SDK). */
#ifndef _MACH_EXC_SERVER_H_
#define _MACH_EXC_SERVER_H_

#include <mach/mach_types.h>
#include <mach/message.h>

#ifdef __cplusplus
extern "C" {
#endif
/* The program supplies this function. exc_server calls it for each
 * exception message. The default returns KERN_FAILURE. */
kern_return_t catch_exception_raise(port_t exception_port, port_t thread, port_t task,
                                    int exception, int code, int subcode);
boolean_t exc_server(msg_header_t *in, msg_header_t *out);
#ifdef __cplusplus
}
#endif

#endif /* _MACH_EXC_SERVER_H_ */
