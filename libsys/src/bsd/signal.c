/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The 4.3BSD signal mask calls of the NeXTSTEP kernel, and the out-of-line
 * forms of picolibc's signal set functions.
 *
 * The 4.3BSD calls use the kernel signal mask: bit (n - 1) is signal n.
 * They do not change picolibc's own signal emulation (signal, raise and
 * sigprocmask).
 */
#include "../libsys.h"
#include <signal.h>
#include <unistd.h>

#undef sigaddset
#undef sigdelset
#undef sigemptyset
#undef sigfillset
#undef sigismember

/* Add mask to the kernel signal mask. Return the old mask. */
int
sigblock(int mask)
{
    return (int)NX1(NX_SYS_sigblock, mask);
}

/* Set the kernel signal mask to mask. Return the old mask. */
int
sigsetmask(int mask)
{
    return (int)NX1(NX_SYS_sigsetmask, mask);
}

/* Set the kernel signal mask to mask and wait for a signal. */
int
sigpause(int mask)
{
    return (int)NX1(NX_SYS_sigpause, mask);
}

/* Wait for a signal. */
int
pause(void)
{
    return sigpause(sigblock(0));
}

/* Add signal sig to the set. */
int
sigaddset(sigset_t *set, const int sig)
{
    if (sig <= 0 || sig >= NSIG) {
        errno = EINVAL;
        return -1;
    }
    *set |= (sigset_t)1 << sig;
    return 0;
}

/* Remove signal sig from the set. */
int
sigdelset(sigset_t *set, const int sig)
{
    if (sig <= 0 || sig >= NSIG) {
        errno = EINVAL;
        return -1;
    }
    *set &= ~((sigset_t)1 << sig);
    return 0;
}

/* Remove all signals from the set. */
int
sigemptyset(sigset_t *set)
{
    *set = 0;
    return 0;
}

/* Add all signals to the set. */
int
sigfillset(sigset_t *set)
{
    *set = ~(sigset_t)0;
    return 0;
}

/* Return 1 if signal sig is in the set, and 0 if not. */
int
sigismember(const sigset_t *set, int sig)
{
    if (sig <= 0 || sig >= NSIG) {
        errno = EINVAL;
        return -1;
    }
    return (int)((*set >> sig) & 1);
}
