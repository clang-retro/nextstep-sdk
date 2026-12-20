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

/* Put the absolute path of path in resolved, with no ".", ".." or
 * symbolic links. If resolved is null, allocate it with malloc. Otherwise
 * it must have room for PATH_MAX bytes. Each part of the path must exist. */
char *
realpath(const char *restrict path, char *restrict resolved)
{
    /* rest holds the parts that are still to be resolved, out the result. */
    char rest[NX_MAXPATHLEN], out[NX_MAXPATHLEN], link[NX_MAXPATHLEN];
    size_t olen, rlen;
    int links = 0;

    if (!path) {
        errno = EINVAL;
        return NULL;
    }
    if (!*path) {
        errno = ENOENT;
        return NULL;
    }
    if (strlen(path) >= sizeof rest) {
        errno = ENAMETOOLONG;
        return NULL;
    }
    strcpy(rest, path);
    if (rest[0] == '/') {
        strcpy(out, "/");
    } else if (!getcwd(out, sizeof out)) {
        return NULL;
    }
    olen = strlen(out);
    rlen = strlen(rest);

    while (rlen) {
        /* Take the first part of rest. */
        char *p = rest;
        while (*p == '/')
            p++;
        char *e = p;
        while (*e && *e != '/')
            e++;
        size_t n = (size_t)(e - p);
        char part[NAME_MAX + 1];
        if (n > NAME_MAX) {
            errno = ENAMETOOLONG;
            return NULL;
        }
        memcpy(part, p, n);
        part[n] = '\0';
        memmove(rest, e, strlen(e) + 1);
        rlen = strlen(rest);
        if (n == 0 || !strcmp(part, "."))
            continue;
        if (!strcmp(part, "..")) {
            /* Remove the last part of out, but not the root. */
            while (olen > 1 && out[olen - 1] != '/')
                olen--;
            if (olen > 1)
                olen--;
            out[olen] = '\0';
            continue;
        }
        size_t base = olen;
        if (olen + (olen > 1) + n >= sizeof out) {
            errno = ENAMETOOLONG;
            return NULL;
        }
        if (olen > 1)
            out[olen++] = '/';
        memcpy(out + olen, part, n + 1);
        olen += n;

        struct stat st;
        if (lstat(out, &st) < 0)
            return NULL;
        if (S_ISLNK(st.st_mode)) {
            if (++links > 32) {
                errno = ELOOP;
                return NULL;
            }
            ssize_t ln = readlink(out, link, sizeof link - 1);
            if (ln < 0)
                return NULL;
            link[ln] = '\0';
            /* Put the target of the link in front of the rest. */
            if ((size_t)ln + 1 + rlen >= sizeof rest) {
                errno = ENAMETOOLONG;
                return NULL;
            }
            memmove(rest + ln + 1, rest, rlen + 1);
            memcpy(rest, link, (size_t)ln);
            rest[ln] = '/';
            rlen = strlen(rest);
            /* An absolute target starts again at the root. Otherwise it
             * replaces the last part. */
            if (link[0] == '/')
                olen = 1;
            else
                olen = base;
            out[olen] = '\0';
        } else if (rlen && !S_ISDIR(st.st_mode)) {
            /* Only a directory can have more parts after it. Trailing
             * slashes are also parts. */
            errno = ENOTDIR;
            return NULL;
        }
    }

    if (!resolved) {
        resolved = malloc(olen + 1);
        if (!resolved)
            return NULL;
    }
    memcpy(resolved, out, olen + 1);
    return resolved;
}
