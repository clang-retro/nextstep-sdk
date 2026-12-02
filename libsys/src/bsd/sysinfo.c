/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * System name and file system information calls of the NeXTSTEP kernel.
 */
#include "../libsys.h"
#include <string.h>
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
