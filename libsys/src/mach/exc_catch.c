/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The default catch_exception_raise. A program that uses exc_server
 * supplies its own; the linker then does not use this file. */
#include <mach/exc_server.h>

/* Refuse the exception. */
kern_return_t
catch_exception_raise(port_t exception_port, port_t thread, port_t task, int exception, int code,
                      int subcode)
{
    (void)exception_port;
    (void)thread;
    (void)task;
    (void)exception;
    (void)code;
    (void)subcode;
    return KERN_FAILURE;
}
