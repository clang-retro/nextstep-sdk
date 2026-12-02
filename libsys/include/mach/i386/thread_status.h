/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* i386 thread states (NeXTSTEP SDK). */
#ifndef _MACH_I386_THREAD_STATUS_
#define _MACH_I386_THREAD_STATUS_

#define i386_THREAD_STATE       (-1)
#define i386_THREAD_FPSTATE     (-2)
#define i386_THREAD_EXCEPTSTATE (-3)
#define i386_THREAD_CTHREADSTATE (-4)

/* The integer and segment registers. */
typedef struct {
    unsigned int eax, ebx, ecx, edx, edi, esi, ebp, esp;
    unsigned int ss, eflags, eip, cs, ds, es, fs, gs;
} i386_thread_state_t;
#define i386_THREAD_STATE_COUNT (sizeof(i386_thread_state_t) / sizeof(int))

/* The trap number and the error code of an exception. */
typedef struct {
    unsigned int trapno;
    unsigned int err;
} i386_thread_exceptstate_t;
#define i386_THREAD_EXCEPTSTATE_COUNT (sizeof(i386_thread_exceptstate_t) / sizeof(int))

/* The cthreads self pointer. */
typedef struct {
    unsigned int self;
} i386_thread_cthreadstate_t;
#define i386_THREAD_CTHREADSTATE_COUNT (sizeof(i386_thread_cthreadstate_t) / sizeof(int))

#define USER_CODE_SELECTOR 0x000f
#define USER_DATA_SELECTOR 0x0017

#endif /* _MACH_I386_THREAD_STATUS_ */
