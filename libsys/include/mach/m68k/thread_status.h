/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* 68k thread states (NeXTSTEP SDK). */
#ifndef _MACH_M68K_THREAD_STATUS_
#define _MACH_M68K_THREAD_STATUS_

#define M68K_THREAD_STATE_REGS     1
#define M68K_THREAD_STATE_68882    2
#define M68K_THREAD_STATE_USER_REG 3
#define M68K_THREAD_STATE_MAXFLAVOR 3

/* The integer registers. */
struct m68k_thread_state_regs {
    int dreg[8];
    int areg[8];
    short pad0;
    short sr;
    int pc;
};
#define M68K_THREAD_STATE_REGS_COUNT (sizeof(struct m68k_thread_state_regs) / sizeof(int))

/* The 68881 and 68882 floating-point registers. */
struct m68k_thread_state_68882 {
    struct {
        int fp[3];
    } regs[8];
    int cr;
    int sr;
    int iar;
    int state;
};
#define M68K_THREAD_STATE_68882_COUNT (sizeof(struct m68k_thread_state_68882) / sizeof(int))

/* The user register (cthreads keeps the thread pointer in it). */
struct m68k_thread_state_user_reg {
    int user_reg;
};
#define M68K_THREAD_STATE_USER_REG_COUNT \
    (sizeof(struct m68k_thread_state_user_reg) / sizeof(int))

#endif /* _MACH_M68K_THREAD_STATUS_ */
