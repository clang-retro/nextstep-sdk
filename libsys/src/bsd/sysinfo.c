/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * System name and file system information calls of the NeXTSTEP kernel.
 */
#include "../libsys.h"
#include <string.h>
#include <sys/statvfs.h>
#include <sys/utsname.h>
#include <sys/vfs.h>
#include <unistd.h>

/* Get the name of the host into name (at most len bytes). */
int
gethostname(char *name, size_t len)
{
    return (int)NX2(NX_SYS_gethostname, name, len);
}

/* Set the name of the host. */
int
sethostname(const char *name, size_t len)
{
    return (int)NX2(NX_SYS_sethostname, name, len);
}

/* Get the name of the NIS domain into name (at most len bytes). */
int
getdomainname(char *name, size_t len)
{
    return (int)NX2(NX_SYS_getdomainname, name, len);
}

/* Set the name of the NIS domain. */
int
setdomainname(const char *name, size_t len)
{
    return (int)NX2(NX_SYS_setdomainname, name, len);
}

/* Return the 32-bit identifier of the host. */
long
gethostid(void)
{
    return NX0(NX_SYS_gethostid);
}

/* Set the 32-bit identifier of the host. */
int
sethostid(long id)
{
    return (int)NX1(NX_SYS_sethostid, id);
}

/* Get the names of the system. */
int
uname(struct utsname *u)
{
    return (int)NX1(NX_SYS_uname, u);
}

/* Get the statistics of the file system that contains path. */
int
statfs(const char *path, struct statfs *buf)
{
    return (int)NX2(NX_SYS_statfs, path, buf);
}

/* Get the statistics of the file system that contains the open file
 * fd. */
int
fstatfs(int fd, struct statfs *buf)
{
    return (int)NX2(NX_SYS_fstatfs, fd, buf);
}

/* Copy the 4.3BSD statistics in sf to the POSIX statistics in buf. */
static void
statfs_to_statvfs(const struct statfs *sf, struct statvfs *buf)
{
    memset(buf, 0, sizeof *buf);
    buf->f_bsize = (unsigned long)sf->f_bsize;
    buf->f_frsize = (unsigned long)sf->f_bsize;
    buf->f_blocks = (fsblkcnt_t)sf->f_blocks;
    buf->f_bfree = (fsblkcnt_t)sf->f_bfree;
    buf->f_bavail = (fsblkcnt_t)sf->f_bavail;
    buf->f_files = (fsfilcnt_t)sf->f_files;
    buf->f_ffree = (fsfilcnt_t)sf->f_ffree;
    buf->f_favail = (fsfilcnt_t)sf->f_ffree;
    buf->f_fsid = (unsigned long)sf->f_fsid.val[0];
    /* The 4.3BSD file system of NeXTSTEP keeps names of 255 bytes. */
    buf->f_namemax = 255;
}

/* Get the POSIX statistics of the file system that contains path. */
int
statvfs(const char *restrict path, struct statvfs *restrict buf)
{
    struct statfs sf;
    if (statfs(path, &sf) < 0)
        return -1;
    statfs_to_statvfs(&sf, buf);
    return 0;
}

/* Get the POSIX statistics of the file system that contains the open
 * file fd. */
int
fstatvfs(int fd, struct statvfs *buf)
{
    struct statfs sf;
    if (fstatfs(fd, &sf) < 0)
        return -1;
    statfs_to_statvfs(&sf, buf);
    return 0;
}
