/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Process, user and group calls of the 4.3BSD layer of the NeXTSTEP
 * kernel.
 */
#include "../libsys.h"
#include <stdarg.h>
#include <sys/types.h>
#include <unistd.h>

/* Hook that the Mach layer sets to get its ports again in a new child. */
void (*__nx_fork_child_hook)(void);

/* Make a copy of the process. Return the child's process ID in the parent
 * and zero in the child. */
pid_t
fork(void)
{
    long child = 0;
    long pid = __nx_syscall2(NX_SYS_fork, &child, 0, 0, 0, 0);
    if (pid < 0)
        return -1;
    if (child) {
        if (__nx_fork_child_hook)
            __nx_fork_child_hook();
        return 0;
    }
    return (pid_t)pid;
}

/* Make a copy of the process. The NeXTSTEP kernel has no vfork, so this
 * is fork. */
pid_t
vfork(void)
{
    return fork();
}

/* Return the process ID of the parent process. */
pid_t
getppid(void)
{
    long ppid = 0;
    if (__nx_syscall2(NX_SYS_getpid, &ppid, 0, 0, 0, 0) < 0)
        return -1;
    return (pid_t)ppid;
}

/* Return the real user ID. */
uid_t
getuid(void)
{
    long e;
    return (uid_t)__nx_syscall2(NX_SYS_getuid, &e, 0, 0, 0, 0);
}

/* Return the effective user ID. */
uid_t
geteuid(void)
{
    long e = 0;
    __nx_syscall2(NX_SYS_getuid, &e, 0, 0, 0, 0);
    return (uid_t)e;
}

/* Return the real group ID. */
gid_t
getgid(void)
{
    long e;
    return (gid_t)__nx_syscall2(NX_SYS_getgid, &e, 0, 0, 0, 0);
}

/* Return the effective group ID. */
gid_t
getegid(void)
{
    long e = 0;
    __nx_syscall2(NX_SYS_getgid, &e, 0, 0, 0, 0);
    return (gid_t)e;
}

/* Set the real and the effective user IDs. A value of -1 keeps an ID. */
int
setreuid(uid_t ruid, uid_t euid)
{
    return (int)NX2(NX_SYS_setreuid, (long)(int)ruid, (long)(int)euid);
}

/* Set the real and the effective group IDs. A value of -1 keeps an ID. */
int
setregid(gid_t rgid, gid_t egid)
{
    return (int)NX2(NX_SYS_setregid, (long)(int)rgid, (long)(int)egid);
}

/* Set the real and the effective user IDs to uid. */
int
setuid(uid_t uid)
{
    return setreuid(uid, uid);
}

/* Set the effective user ID. */
int
seteuid(uid_t uid)
{
    return setreuid((uid_t)-1, uid);
}

/* Set the real user ID. */
int
setruid(uid_t uid)
{
    return setreuid(uid, (uid_t)-1);
}

/* Set the real and the effective group IDs to gid. */
int
setgid(gid_t gid)
{
    return setregid(gid, gid);
}

/* Set the effective group ID. */
int
setegid(gid_t gid)
{
    return setregid((gid_t)-1, gid);
}

/* Set the real group ID. */
int
setrgid(gid_t gid)
{
    return setregid(gid, (gid_t)-1);
}

/* NeXTSTEP keeps group IDs as 16-bit values in the kernel. */
#define NX_NGROUPS 16

/* Get the supplementary group IDs. Return the number of IDs. */
int
getgroups(int n, gid_t list[])
{
    short g[NX_NGROUPS];
    int max = n > NX_NGROUPS || n == 0 ? NX_NGROUPS : n;
    int r = (int)NX2(NX_SYS_getgroups, max, g);
    if (r < 0)
        return -1;
    if (n == 0)
        return r;
    if (r > n) {
        errno = EINVAL;
        return -1;
    }
    for (int i = 0; i < r; i++)
        list[i] = (gid_t)(unsigned short)g[i];
    return r;
}

/* Set the supplementary group IDs. */
int
setgroups(int n, const gid_t *list)
{
    short g[NX_NGROUPS];
    if (n < 0 || n > NX_NGROUPS) {
        errno = EINVAL;
        return -1;
    }
    for (int i = 0; i < n; i++)
        g[i] = (short)list[i];
    return (int)NX2(NX_SYS_setgroups, n, g);
}

/* Return the process group of the process. */
pid_t
getpgrp(void)
{
    return (pid_t)NX1(NX_SYS_getpgrp, 0);
}

/* Put the process in a process group of its own (the 4.3BSD
 * setpgrp(0, getpid())). */
int
setpgrp(void)
{
    return (int)NX2(NX_SYS_setpgrp, 0, getpid());
}

/* Put process pid in process group pgid. */
int
setpgid(pid_t pid, pid_t pgid)
{
    return (int)NX2(NX_SYS_setpgid, pid, pgid);
}

/* Make a new session with the process as its leader. */
pid_t
setsid(void)
{
    return (pid_t)NX0(NX_SYS_setsid);
}

/* Send signal sig to all processes in process group pgrp. */
int
killpg(pid_t pgrp, int sig)
{
    return (int)NX2(NX_SYS_killpg, pgrp, sig);
}

/* Run the program at path with the arguments argv and the environment
 * envp. Return only on failure. */
int
execve(const char *path, char *const argv[], char *const envp[])
{
    return (int)NX3(NX_SYS_execve, path, argv, envp);
}

/* Run the program at path with the arguments that follow it. The argument
 * after the terminating null pointer is the environment. */
int
execle(const char *path, const char *arg0, ...)
{
    va_list ap;
    int n = 1;
    va_start(ap, arg0);
    while (va_arg(ap, const char *))
        n++;
    va_end(ap);
    const char *argv[n + 1];
    char *const *envp;
    va_start(ap, arg0);
    argv[0] = arg0;
    for (int i = 1; i <= n; i++)
        argv[i] = va_arg(ap, const char *);
    envp = va_arg(ap, char *const *);
    va_end(ap);
    return execve(path, (char *const *)argv, envp);
}

/* Return the size of the descriptor table. */
int
getdtablesize(void)
{
    return (int)NX0(NX_SYS_getdtablesize);
}

/* Get the scheduling priority of a process, process group or user. */
int
getpriority(int which, id_t who)
{
    /* A priority can be -1. The caller must clear errno before the call
     * and examine it after the call. */
    return (int)NX2(NX_SYS_getpriority, which, who);
}

/* Set the scheduling priority of a process, process group or user. */
int
setpriority(int which, id_t who, int prio)
{
    return (int)NX3(NX_SYS_setpriority, which, who, prio);
}

/* Add incr to the scheduling priority of the process. Return the new
 * value. */
int
nice(int incr)
{
    errno = 0;
    int p = getpriority(0, 0);
    if (p == -1 && errno)
        return -1;
    if (setpriority(0, 0, p + incr) < 0)
        return -1;
    return getpriority(0, 0);
}

/* Write the accounting record of each process that ends to path. A null
 * path stops accounting. */
int
acct(const char *path)
{
    return (int)NX1(NX_SYS_acct, path);
}

/* Start the system again with the options in howto. */
int
reboot(int howto)
{
    return (int)NX1(NX_SYS_reboot, howto);
}

/* Change the root directory of the process to path. */
int
chroot(const char *path)
{
    return (int)NX1(NX_SYS_chroot, path);
}

/* Let (on != 0) or prevent the execution of privileged programs (a
 * NeXTSTEP call). */
int
setprivexec(int on)
{
    return (int)NX1(NX_SYS_setprivexec, on);
}

/* Start profiling: count the program counter in buf (the 4.3BSD profil
 * call). */
int
profil(char *buf, int size, int offset, int scale)
{
    return (int)NX4(NX_SYS_profil, buf, size, offset, scale);
}
