/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * File and descriptor calls of the 4.3BSD layer of the NeXTSTEP kernel.
 */
#include "../libsys.h"
#include <fcntl.h>
#include <stdarg.h>
#include <sys/ioctl.h>
#include <sys/stat.h>
#include <sys/uio.h>
#include <sys/types.h>
#include <termios.h>
#include <unistd.h>

/* NeXTSTEP file status flags (the 4.3BSD values). */
#define NX_FNDELAY 0x0004
#define NX_FAPPEND 0x0008
#define NX_FASYNC  0x0040

/* NeXTSTEP file type of a FIFO in the mode of mknod. */
#define NX_S_IFIFO 0010000

/* The record lock of the NeXTSTEP kernel. */
struct nx_flock {
    short l_type;
    short l_whence;
    long l_start;
    long l_len;
    short l_pid;
    short l_xxx;
};

/* Return a new descriptor for the same file as fd. */
int
dup(int fd)
{
    return (int)NX1(NX_SYS_dup, fd);
}

/* Make descriptor fd2 refer to the same file as fd. */
int
dup2(int fd, int fd2)
{
    return (int)NX2(NX_SYS_dup2, fd, fd2);
}

/* Make a pipe. Put the read descriptor in fds[0] and the write descriptor
 * in fds[1]. */
int
pipe(int fds[2])
{
    long w = 0;
    long r = __nx_syscall2(NX_SYS_pipe, &w, 0, 0, 0, 0);
    if (r < 0)
        return -1;
    fds[0] = (int)r;
    fds[1] = (int)w;
    return 0;
}

/* Make a hard link to path1 with the name path2. */
int
link(const char *path1, const char *path2)
{
    return (int)NX2(NX_SYS_link, path1, path2);
}

/* Make a symbolic link with the name path2 that contains path1. */
int
symlink(const char *path1, const char *path2)
{
    return (int)NX2(NX_SYS_symlink, path1, path2);
}

/* Read the contents of the symbolic link path into buf. Return the number
 * of bytes. The result has no terminating null. */
ssize_t
readlink(const char *restrict path, char *restrict buf, size_t n)
{
    return (ssize_t)NX3(NX_SYS_readlink, path, buf, n);
}

/* Change the mode of the file at path. */
int
chmod(const char *path, mode_t mode)
{
    return (int)NX2(NX_SYS_chmod, path, mode & 07777);
}

/* Change the mode of the file at path, relative to the directory fd.
 * The kernel has no calls relative to a directory, so fd must be
 * AT_FDCWD or path must be absolute. The kernel cannot change the mode of
 * a symbolic link, so with AT_SYMLINK_NOFOLLOW a link gives EOPNOTSUPP. */
int
fchmodat(int fd, const char *path, mode_t mode, int flag)
{
    if (fd != AT_FDCWD && path[0] != '/') {
        errno = ENOSYS;
        return -1;
    }
    if (flag & AT_SYMLINK_NOFOLLOW) {
        struct stat st;
        if (lstat(path, &st) < 0)
            return -1;
        if (S_ISLNK(st.st_mode)) {
            errno = EOPNOTSUPP;
            return -1;
        }
    }
    return chmod(path, mode);
}

/* Change the mode of the open file fd. */
int
fchmod(int fd, mode_t mode)
{
    return (int)NX2(NX_SYS_fchmod, fd, mode & 07777);
}

/* Change the owner and the group of the file at path. */
int
chown(const char *path, uid_t owner, gid_t group)
{
    return (int)NX3(NX_SYS_chown, path, (long)(int)owner, (long)(int)group);
}

/* Change the owner and the group of the open file fd. */
int
fchown(int fd, uid_t owner, gid_t group)
{
    return (int)NX3(NX_SYS_fchown, fd, (long)(int)owner, (long)(int)group);
}

/* Change the mode bits of a picolibc mode to the NeXTSTEP (4.3BSD) file
 * type and permission bits. The file type bits are the same, except
 * for a FIFO. */
static long
nx_mode(mode_t mode)
{
    long m = mode & 07777;
    if (S_ISFIFO(mode))
        return m | NX_S_IFIFO;
    return m | (mode & 0170000);
}

/* Make a special file, a directory or a FIFO at path. */
int
mknod(const char *path, mode_t mode, dev_t dev)
{
    return (int)NX3(NX_SYS_mknod, path, nx_mode(mode), (long)dev);
}

/* Make a FIFO at path. */
int
mkfifo(const char *path, mode_t mode)
{
    return (int)NX3(NX_SYS_mknod, path, (mode & 07777) | NX_S_IFIFO, 0);
}

/* Set the length of the file at path. The NeXTSTEP kernel accepts only
 * 32-bit lengths. */
int
truncate(const char *path, off_t len)
{
    if ((long)len != len) {
        errno = EFBIG;
        return -1;
    }
    return (int)NX2(NX_SYS_truncate, path, (long)len);
}

/* Set the length of the open file fd. */
int
ftruncate(int fd, off_t len)
{
    if ((long)len != len) {
        errno = EFBIG;
        return -1;
    }
    return (int)NX2(NX_SYS_ftruncate, fd, (long)len);
}

/* Write the changed data of fd to the disk. */
int
fsync(int fd)
{
    return (int)NX1(NX_SYS_fsync, fd);
}

/* Write all changed data of the file systems to the disks. */
void
sync(void)
{
    NX0(NX_SYS_sync);
}

/* Apply or remove an advisory lock on the open file fd. */
int
flock(int fd, int op)
{
    return (int)NX2(NX_SYS_flock, fd, op);
}

/* Set the file mode creation mask. Return the old mask. */
mode_t
umask(mode_t mask)
{
    return (mode_t)NX1(NX_SYS_umask, mask & 0777);
}

/* Change picolibc file status flags to NeXTSTEP flags. */
static long
to_nx_flags(long f)
{
    long r = f & O_ACCMODE;
    if (f & O_NONBLOCK)
        r |= NX_FNDELAY;
    if (f & O_APPEND)
        r |= NX_FAPPEND;
#ifdef O_ASYNC
    if (f & O_ASYNC)
        r |= NX_FASYNC;
#endif
    return r;
}

/* Change NeXTSTEP file status flags to picolibc flags. */
static long
from_nx_flags(long f)
{
    long r = f & 3;
    if (f & NX_FNDELAY)
        r |= O_NONBLOCK;
    if (f & NX_FAPPEND)
        r |= O_APPEND;
#ifdef O_ASYNC
    if (f & NX_FASYNC)
        r |= O_ASYNC;
#endif
    return r;
}

/* Do the operation cmd on the open file fd. */
int
fcntl(int fd, int cmd, ...)
{
    va_list ap;
    va_start(ap, cmd);
    long arg = va_arg(ap, long);
    va_end(ap);
    switch (cmd) {
    case F_GETFL: {
        long r = NX3(NX_SYS_fcntl, fd, 3, 0);
        return r < 0 ? -1 : (int)from_nx_flags(r);
    }
    case F_SETFL:
        return (int)NX3(NX_SYS_fcntl, fd, 4, to_nx_flags(arg));
    case F_GETLK:
    case F_SETLK:
    case F_SETLKW: {
        struct flock *fl = (struct flock *)arg;
        struct nx_flock nf;
        if ((long)fl->l_start != fl->l_start || (long)fl->l_len != fl->l_len) {
            errno = EOVERFLOW;
            return -1;
        }
        nf.l_type = fl->l_type == F_RDLCK ? 1 : fl->l_type == F_WRLCK ? 2 : 3;
        nf.l_whence = fl->l_whence;
        nf.l_start = (long)fl->l_start;
        nf.l_len = (long)fl->l_len;
        nf.l_pid = 0;
        nf.l_xxx = 0;
        int nc = cmd == F_GETLK ? 7 : cmd == F_SETLK ? 8 : 9;
        if (NX3(NX_SYS_fcntl, fd, nc, &nf) < 0)
            return -1;
        if (cmd == F_GETLK) {
            fl->l_type = nf.l_type == 1 ? F_RDLCK : nf.l_type == 2 ? F_WRLCK : F_UNLCK;
            fl->l_whence = nf.l_whence;
            fl->l_start = nf.l_start;
            fl->l_len = nf.l_len;
            fl->l_pid = nf.l_pid;
        }
        return 0;
    }
    default:
        /* F_DUPFD, F_GETFD, F_SETFD, F_GETOWN and F_SETOWN have the
         * 4.3BSD numbers in picolibc too. */
        return (int)NX3(NX_SYS_fcntl, fd, cmd, arg);
    }
}

/* Do the device control operation op on fd. */
int
ioctl(int fd, unsigned long op, void *param)
{
    /* picolibc's struct winsize is smaller than the kernel's. */
    if (op == TIOCGWINSZ)
        return tcgetwinsize(fd, param);
    if (op == TIOCSWINSZ)
        return tcsetwinsize(fd, param);
    return (int)NX3(NX_SYS_ioctl, fd, op, param);
}

/* Read into the n buffers in iov. Return the number of bytes. */
ssize_t
readv(int fd, const struct iovec *iov, int n)
{
    return (ssize_t)NX3(NX_SYS_readv, fd, iov, n);
}

/* Write the n buffers in iov. Return the number of bytes. */
ssize_t
writev(int fd, const struct iovec *iov, int n)
{
    return (ssize_t)NX3(NX_SYS_writev, fd, iov, n);
}

/* Read directory entries of the open directory fd into buf, in the
 * 4.3BSD format. Put the position of the block in *basep. */
int
getdirentries(int fd, char *buf, int n, long *basep)
{
    return (int)NX4(NX_SYS_getdirentries, fd, buf, n, basep);
}

/* Mount a file system of type type at dir (the NeXTSTEP call). */
int
mount(int type, const char *dir, int flags, void *data)
{
    return (int)NX4(NX_SYS_mount, type, dir, flags, data);
}

/* Unmount the file system at dir. */
int
unmount(const char *dir)
{
    return (int)NX1(NX_SYS_unmount, dir);
}

/* Lock, unlock or test (cmd F_LOCK, F_TLOCK, F_ULOCK, F_TEST) len bytes
 * of fd from the current position. A length of 0 is to the end of the
 * file and past it. */
int
lockf(int fd, int cmd, off_t len)
{
    struct flock fl;

    fl.l_whence = SEEK_CUR;
    fl.l_start = len < 0 ? len : 0;
    fl.l_len = len < 0 ? -len : len;
    fl.l_pid = 0;
    switch (cmd) {
    case F_ULOCK:
        fl.l_type = F_UNLCK;
        return fcntl(fd, F_SETLK, &fl);
    case F_LOCK:
        fl.l_type = F_WRLCK;
        return fcntl(fd, F_SETLKW, &fl);
    case F_TLOCK:
        fl.l_type = F_WRLCK;
        if (fcntl(fd, F_SETLK, &fl) < 0) {
            if (errno == EAGAIN)
                errno = EACCES;
            return -1;
        }
        return 0;
    case F_TEST:
        fl.l_type = F_WRLCK;
        if (fcntl(fd, F_GETLK, &fl) < 0)
            return -1;
        if (fl.l_type == F_UNLCK || fl.l_pid == getpid())
            return 0;
        errno = EACCES;
        return -1;
    default:
        errno = EINVAL;
        return -1;
    }
}
