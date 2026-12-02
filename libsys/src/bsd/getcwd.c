/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The current directory. The NeXTSTEP kernel has no getcwd call, so these
 * functions find the path: they go up with ".." and look for the name of
 * each directory in its parent.
 */
#include "../libsys.h"
#include <dirent.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#define NX_MAXPATHLEN 1024

/* Put the absolute path of the current directory in buf (size bytes). If
 * buf is null, allocate a buffer. Return buf, or null on an error. */
char *
getcwd(char *buf, size_t size)
{
    char up[NX_MAXPATHLEN + 4];
    char path[NX_MAXPATHLEN];
    struct stat cur, root, parent;
    size_t plen = 0; /* the path is built at the end of path[] */
    size_t ulen = 0;

    if (buf && size == 0) {
        errno = EINVAL;
        return NULL;
    }
    if (stat("/", &root) < 0 || stat(".", &cur) < 0)
        return NULL;
    path[sizeof path - 1] = '\0';
    while (cur.st_ino != root.st_ino || cur.st_dev != root.st_dev) {
        if (ulen + 3 >= sizeof up - 1) {
            errno = ENAMETOOLONG;
            return NULL;
        }
        memcpy(up + ulen, ulen ? "/.." : "..", ulen ? 3 : 2);
        ulen += ulen ? 3 : 2;
        up[ulen] = '\0';
        if (stat(up, &parent) < 0)
            return NULL;
        DIR *d = opendir(up);
        if (!d)
            return NULL;
        struct dirent *e;
        int found = 0;
        while ((e = readdir(d))) {
            if (!strcmp(e->d_name, ".") || !strcmp(e->d_name, ".."))
                continue;
            if (parent.st_dev == cur.st_dev && e->d_ino != cur.st_ino)
                continue;
            /* Across a mount point the inode numbers of the entries are
             * those of the covered directories: examine each one. */
            char full[NX_MAXPATHLEN + 4 + NAME_MAX + 2];
            struct stat st;
            snprintf(full, sizeof full, "%s/%s", up, e->d_name);
            if (lstat(full, &st) < 0)
                continue;
            if (st.st_ino == cur.st_ino && st.st_dev == cur.st_dev) {
                size_t n = strlen(e->d_name);
                if (plen + n + 1 >= sizeof path - 1) {
                    closedir(d);
                    errno = ENAMETOOLONG;
                    return NULL;
                }
                plen += n + 1;
                char *p = path + sizeof path - 1 - plen;
                p[0] = '/';
                memcpy(p + 1, e->d_name, n);
                found = 1;
                break;
            }
        }
        closedir(d);
        if (!found) {
            errno = ENOENT;
            return NULL;
        }
        cur = parent;
    }
    if (plen == 0) {
        plen = 1;
        path[sizeof path - 2] = '/';
    }
    const char *res = path + sizeof path - 1 - plen;
    if (!buf) {
        size = size > plen ? size : plen + 1;
        if (!(buf = malloc(size)))
            return NULL;
    } else if (size < plen + 1) {
        errno = ERANGE;
        return NULL;
    }
    memcpy(buf, res, plen + 1);
    return buf;
}

/* Put the absolute path of the current directory in buf, which must have
 * room for MAXPATHLEN (1024) bytes. On an error, put a message in buf and
 * return null. */
char *
getwd(char *buf)
{
    if (getcwd(buf, NX_MAXPATHLEN))
        return buf;
    strncpy(buf, strerror(errno), NX_MAXPATHLEN - 1);
    buf[NX_MAXPATHLEN - 1] = '\0';
    return NULL;
}
