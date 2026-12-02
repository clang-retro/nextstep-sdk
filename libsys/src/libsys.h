/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Internal declarations for libsys, the NeXTSTEP system layer of the SDK.
 * The functions here go into libc.a next to picolibc.
 */
#ifndef LIBSYS_H
#define LIBSYS_H

#include <errno.h>
#include <stddef.h>
#include <stdint.h>

/*
 * Make 4.3BSD system call n with up to six arguments (picolibc's NeXTSTEP
 * layer). On failure, set errno and return -1.
 */
long __nextstep_syscall(long n, long a, long b, long c, long d, long e, long f);

/* Set errno from a NeXTSTEP error number and return -1 (picolibc). */
long __nextstep_error(long e);

/*
 * Make 4.3BSD system call n and also return the second result register
 * (d1 on the 68k, edx on the i386) in *second. Some calls (getuid,
 * getgid, getpid, pipe, fork) give two results.
 */
long __nx_syscall2(long n, long *second, long a, long b, long c, long d);

#define NX0(n) __nextstep_syscall((n), 0, 0, 0, 0, 0, 0)
#define NX1(n, a) __nextstep_syscall((n), (long)(a), 0, 0, 0, 0, 0)
#define NX2(n, a, b) __nextstep_syscall((n), (long)(a), (long)(b), 0, 0, 0, 0)
#define NX3(n, a, b, c) __nextstep_syscall((n), (long)(a), (long)(b), (long)(c), 0, 0, 0)
#define NX4(n, a, b, c, d) \
    __nextstep_syscall((n), (long)(a), (long)(b), (long)(c), (long)(d), 0, 0)
#define NX5(n, a, b, c, d, e) \
    __nextstep_syscall((n), (long)(a), (long)(b), (long)(c), (long)(d), (long)(e), 0)
#define NX6(n, a, b, c, d, e, f) \
    __nextstep_syscall((n), (long)(a), (long)(b), (long)(c), (long)(d), (long)(e), (long)(f))

/* The 4.3BSD time value of the NeXTSTEP kernel: two 32-bit words. */
struct nx_timeval {
    long tv_sec;
    long tv_usec;
};

/* The 4.3BSD resource usage of the NeXTSTEP kernel. */
struct nx_rusage {
    struct nx_timeval ru_utime;
    struct nx_timeval ru_stime;
    long ru_other[14];
};

/* NeXTSTEP system call numbers (4.3BSD numbers). */
enum {
    NX_SYS_fork = 2,
    NX_SYS_wait4 = 7,
    NX_SYS_link = 9,
    NX_SYS_mknod = 14,
    NX_SYS_chmod = 15,
    NX_SYS_chown = 16,
    NX_SYS_getpid = 20,
    NX_SYS_getuid = 24,
    NX_SYS_sync = 36,
    NX_SYS_dup = 41,
    NX_SYS_pipe = 42,
    NX_SYS_profil = 44,
    NX_SYS_getgid = 47,
    NX_SYS_acct = 51,
    NX_SYS_ioctl = 54,
    NX_SYS_reboot = 55,
    NX_SYS_symlink = 57,
    NX_SYS_readlink = 58,
    NX_SYS_execve = 59,
    NX_SYS_umask = 60,
    NX_SYS_chroot = 61,
    NX_SYS_getpagesize = 64,
    NX_SYS_getgroups = 79,
    NX_SYS_setgroups = 80,
    NX_SYS_getpgrp = 81,
    NX_SYS_setpgrp = 82,
    NX_SYS_setitimer = 83,
    NX_SYS_getitimer = 86,
    NX_SYS_gethostname = 87,
    NX_SYS_sethostname = 88,
    NX_SYS_getdtablesize = 89,
    NX_SYS_dup2 = 90,
    NX_SYS_fcntl = 92,
    NX_SYS_select = 93,
    NX_SYS_fsync = 95,
    NX_SYS_setpriority = 96,
    NX_SYS_socket = 97,
    NX_SYS_connect = 98,
    NX_SYS_accept = 99,
    NX_SYS_getpriority = 100,
    NX_SYS_send = 101,
    NX_SYS_recv = 102,
    NX_SYS_bind = 104,
    NX_SYS_setsockopt = 105,
    NX_SYS_listen = 106,
    NX_SYS_sigpending = 52,
    NX_SYS_sigvec = 108,
    NX_SYS_sigblock = 109,
    NX_SYS_sigsetmask = 110,
    NX_SYS_sigpause = 111,
    NX_SYS_sigstack = 112,
    NX_SYS_recvmsg = 113,
    NX_SYS_sendmsg = 114,
    NX_SYS_gettimeofday = 116,
    NX_SYS_getrusage = 117,
    NX_SYS_getsockopt = 118,
    NX_SYS_readv = 120,
    NX_SYS_writev = 121,
    NX_SYS_settimeofday = 122,
    NX_SYS_fchown = 123,
    NX_SYS_fchmod = 124,
    NX_SYS_recvfrom = 125,
    NX_SYS_setreuid = 126,
    NX_SYS_setregid = 127,
    NX_SYS_truncate = 129,
    NX_SYS_ftruncate = 130,
    NX_SYS_flock = 131,
    NX_SYS_sendto = 133,
    NX_SYS_shutdown = 134,
    NX_SYS_socketpair = 135,
    NX_SYS_utimes = 138,
    NX_SYS_adjtime = 140,
    NX_SYS_getpeername = 141,
    NX_SYS_gethostid = 142,
    NX_SYS_sethostid = 143,
    NX_SYS_getrlimit = 144,
    NX_SYS_setrlimit = 145,
    NX_SYS_killpg = 146,
    NX_SYS_setsid = 147,
    NX_SYS_getsockname = 150,
    NX_SYS_setprivexec = 152,
    NX_SYS_getdirentries = 156,
    NX_SYS_statfs = 157,
    NX_SYS_fstatfs = 158,
    NX_SYS_unmount = 159,
    NX_SYS_getdomainname = 162,
    NX_SYS_setdomainname = 163,
    NX_SYS_quotactl = 165,
    NX_SYS_mount = 167,
    NX_SYS_rpause = 172,
    NX_SYS_uname = 182,
    NX_SYS_setpgid = 183,
};

#endif /* LIBSYS_H */
