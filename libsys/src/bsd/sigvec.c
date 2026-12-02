/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Signals from the kernel: sigvec, sigstack, sigpending, and the POSIX
 * and ANSI calls on top of them (sigaction, sigprocmask, sigsuspend,
 * signal, raise, siginterrupt).
 *
 * The kernel calls __sigtramp for each caught signal. __sigtramp calls
 * __sigcatch[sig]. sigaction with SA_SIGINFO or SA_RESETHAND puts
 * call_action in __sigcatch, and call_action calls the handler of the
 * program.
 *
 * A picolibc signal set has bit n for signal n. A kernel signal mask has
 * bit n - 1 for signal n.
 */
#include "../libsys.h"
#include <signal.h>
#include <string.h>
#include <sys/signal.h>
#include <unistd.h>

/* The handlers of the program, indexed by the signal number. */
void (*__sigcatch[NSIG])(int, int, struct sigcontext *);

void __sigtramp(void);

/* The sigaction handlers and flags for call_action. */
static struct sigaction actions[NSIG];

/* The signals that do not restart system calls (siginterrupt). */
static int interrupt_mask;

/* Change a picolibc signal set to a kernel signal mask. */
static int
set_to_mask(sigset_t set)
{
    return (int)((unsigned long)set >> 1);
}

/* Change a kernel signal mask to a picolibc signal set. */
static sigset_t
mask_to_set(int mask)
{
    return (sigset_t)((unsigned long)(unsigned int)mask << 1);
}

/* Return 1 if sig is a signal number that a program can catch. */
static int
catchable(int sig)
{
    return sig > 0 && sig < NSIG && sig != SIGKILL && sig != SIGSTOP;
}

/* Set the action of signal sig to vec. Put the old action in ovec. */
int
sigvec(int sig, const struct sigvec *vec, struct sigvec *ovec)
{
    void (*old)(int, int, struct sigcontext *);
    struct sigvec kv;
    long r;

    if (!catchable(sig)) {
        errno = EINVAL;
        return -1;
    }
    old = __sigcatch[sig];
    if (vec) {
        kv = *vec;
        __sigcatch[sig] = (void (*)(int, int, struct sigcontext *))vec->sv_handler;
        if (kv.sv_handler != SIG_DFL && kv.sv_handler != SIG_IGN)
            kv.sv_handler = (void (*)(int))__sigtramp;
    }
    r = NX3(NX_SYS_sigvec, sig, vec ? &kv : NULL, ovec);
    if (r < 0) {
        __sigcatch[sig] = old;
        return -1;
    }
    if (ovec && ovec->sv_handler != SIG_DFL && ovec->sv_handler != SIG_IGN)
        ovec->sv_handler = (void (*)(int))old;
    return 0;
}

/* Set the signal stack to ss. Put the old signal stack in oss. */
int
sigstack(const struct sigstack *ss, struct sigstack *oss)
{
    return (int)NX2(NX_SYS_sigstack, ss, oss);
}

/* Call the sigaction handler of signal sig. */
static void
call_action(int sig, int code, struct sigcontext *scp)
{
    struct sigaction a = actions[sig];

    if (a.sa_flags & SA_RESETHAND) {
        struct sigvec v = {SIG_DFL, 0, 0};

        (void)sigvec(sig, &v, NULL);
    }
    if (a.sa_flags & SA_SIGINFO) {
        siginfo_t info;

        memset(&info, 0, sizeof(info));
        info.si_signo = sig;
        info.si_code = code;
        a.sa_sigaction(sig, &info, scp);
    } else {
        ((void (*)(int, int, struct sigcontext *))a.sa_handler)(sig, code, scp);
    }
}

/* Set the action of signal sig to act. Put the old action in oact. */
int
sigaction(int sig, const struct sigaction *restrict act, struct sigaction *restrict oact)
{
    struct sigvec v, ov;
    int indirect;

    if (!catchable(sig)) {
        errno = EINVAL;
        return -1;
    }
    indirect = __sigcatch[sig] == call_action;
    if (act) {
        v.sv_handler = act->sa_handler;
        v.sv_mask = set_to_mask(act->sa_mask);
        if (act->sa_flags & SA_NODEFER)
            v.sv_mask &= ~sigmask(sig);
        v.sv_flags = 0;
        if (act->sa_flags & SA_ONSTACK)
            v.sv_flags |= SV_ONSTACK;
        if (!(act->sa_flags & SA_RESTART))
            v.sv_flags |= SV_INTERRUPT;
        if ((act->sa_flags & (SA_SIGINFO | SA_RESETHAND)) && act->sa_handler != SIG_DFL &&
            act->sa_handler != SIG_IGN)
            v.sv_handler = (void (*)(int))call_action;
    }
    if (sigvec(sig, act ? &v : NULL, &ov) < 0)
        return -1;
    if (oact) {
        if (indirect) {
            *oact = actions[sig];
        } else {
            oact->sa_handler = ov.sv_handler;
            oact->sa_flags = 0;
        }
        oact->sa_mask = mask_to_set(ov.sv_mask);
        oact->sa_flags &= ~(SA_ONSTACK | SA_RESTART);
        if (ov.sv_flags & SV_ONSTACK)
            oact->sa_flags |= SA_ONSTACK;
        if (!(ov.sv_flags & SV_INTERRUPT))
            oact->sa_flags |= SA_RESTART;
    }
    if (act)
        actions[sig] = *act;
    return 0;
}

/* Change the signal mask as how says (SIG_BLOCK, SIG_UNBLOCK,
 * SIG_SETMASK). Put the old mask in oset. */
int
sigprocmask(int how, const sigset_t *restrict set, sigset_t *restrict oset)
{
    int old;

    if (set == NULL) {
        old = sigblock(0);
    } else {
        int m = set_to_mask(*set);

        switch (how) {
        case SIG_BLOCK:
            old = sigblock(m);
            break;
        case SIG_UNBLOCK:
            old = sigblock(0);
            (void)sigsetmask(old & ~m);
            break;
        case SIG_SETMASK:
            old = sigsetmask(m);
            break;
        default:
            errno = EINVAL;
            return -1;
        }
    }
    if (oset)
        *oset = mask_to_set(old);
    return 0;
}

/* Put the blocked signals that wait for delivery in set. */
int
sigpending(sigset_t *set)
{
    long r;

    errno = 0;
    r = NX0(NX_SYS_sigpending);

    if (r == -1 && errno)
        return -1;
    *set = mask_to_set((int)r);
    return 0;
}

/* Set the signal mask to mask and wait for a signal. */
int
sigsuspend(const sigset_t *mask)
{
    return sigpause(set_to_mask(*mask));
}

/* Set the handler of signal sig to func. System calls restart after the
 * handler, unless siginterrupt changed this. Return the old handler. */
_sig_func_ptr
signal(int sig, _sig_func_ptr func)
{
    struct sigvec v, ov;

    v.sv_handler = func;
    v.sv_mask = 0;
    v.sv_flags = (interrupt_mask & sigmask(sig)) ? SV_INTERRUPT : 0;
    if (sigvec(sig, &v, &ov) < 0)
        return SIG_ERR;
    return ov.sv_handler;
}

/* Set whether signal sig stops (flag nonzero) or restarts (flag 0) the
 * system calls that it interrupts. */
int
siginterrupt(int sig, int flag)
{
    struct sigvec v;

    if (sigvec(sig, NULL, &v) < 0)
        return -1;
    if (flag) {
        interrupt_mask |= sigmask(sig);
        v.sv_flags |= SV_INTERRUPT;
    } else {
        interrupt_mask &= ~sigmask(sig);
        v.sv_flags &= ~SV_INTERRUPT;
    }
    return sigvec(sig, &v, NULL);
}

/* Send signal sig to this process. */
int
raise(int sig)
{
    return kill(getpid(), sig);
}
