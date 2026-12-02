/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The 4.3BSD signal calls of NeXTSTEP: sigvec, sigstack, the signal
 * masks, and the signal context of a handler. */
#ifndef _SYS_SIGNAL_H_
#define _SYS_SIGNAL_H_

#include <signal.h>

/* The bit of signal m in a 4.3BSD signal mask. */
#define sigmask(m) (1 << ((m) - 1))

/* The action for a signal (sigvec). */
struct sigvec {
    void (*sv_handler)(int);
    int sv_mask;  /* the signals to block in the handler */
    int sv_flags; /* SV_ONSTACK, SV_INTERRUPT */
};

#define SV_ONSTACK 0x0001   /* run the handler on the signal stack */
#define SV_INTERRUPT 0x0002 /* do not restart system calls */
#define sv_onstack sv_flags

/* The signal stack (sigstack). */
struct sigstack {
    char *ss_sp;    /* the top of the stack */
    int ss_onstack; /* nonzero while the handler runs on it */
};

/* The registers that sigreturn sets again after a handler. */
#if defined(__m68k__)
struct sigcontext {
    int sc_onstack;
    int sc_mask;
    int sc_sp;
    int sc_pc;
    int sc_ps;
    int sc_d0;
};
#else
struct sigcontext {
    int sc_onstack;
    int sc_mask;
    unsigned int sc_eax;
    unsigned int sc_ebx;
    unsigned int sc_ecx;
    unsigned int sc_edx;
    unsigned int sc_edi;
    unsigned int sc_esi;
    unsigned int sc_ebp;
    unsigned int sc_esp;
    unsigned int sc_ss;
    unsigned int sc_eflags;
    unsigned int sc_eip;
    unsigned int sc_cs;
    unsigned int sc_ds;
    unsigned int sc_es;
    unsigned int sc_fs;
    unsigned int sc_gs;
};
#endif

#define BADSIG ((void (*)(int)) - 1)

#ifdef __cplusplus
extern "C" {
#endif

int sigvec(int sig, const struct sigvec *vec, struct sigvec *ovec);
int sigstack(const struct sigstack *ss, struct sigstack *oss);
int sigblock(int mask);
int sigsetmask(int mask);
int sigpause(int mask);
int siginterrupt(int sig, int flag);
int sigreturn(struct sigcontext *scp);

#ifdef __cplusplus
}
#endif

#endif /* _SYS_SIGNAL_H_ */
