/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Directory functions on top of the getdirentries call of the NeXTSTEP
 * kernel. The kernel gives the 4.3BSD directory entries.
 */
#include "../libsys.h"
#include <dirent.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

int getdirentries(int fd, char *buf, int n, long *basep);

/* A 4.3BSD directory entry, as getdirentries gives it. */
struct nx_direct {
    unsigned long d_fileno;
    unsigned short d_reclen;
    unsigned short d_namlen;
    char d_name[1];
};

#define NX_DIRBUF 4096

/* A position that telldir gave: the block and the offset in it. */
struct nx_dirpos {
    long base;
    long offset;
};

/* The directory stream. The picolibc DIR is the first member, so that a
 * DIR pointer can point to it. The other members are private. */
struct nx_dir {
    DIR d;
    long base;            /* the position of the block in buf */
    long next;            /* the position of the next block */
    int len;              /* the number of bytes in buf */
    int off;              /* the offset of the next entry in buf */
    struct nx_dirpos *pos;
    int npos;
    char buf[NX_DIRBUF];
};

/* Open the directory fd as a directory stream. */
DIR *
fdopendir(int fd)
{
    struct stat st;
    if (fstat(fd, &st) < 0)
        return NULL;
    if (!S_ISDIR(st.st_mode)) {
        errno = ENOTDIR;
        return NULL;
    }
    struct nx_dir *d = calloc(1, sizeof *d);
    if (!d)
        return NULL;
    d->d.fd = fd;
    return &d->d;
}

/* Open the directory at path as a directory stream. */
DIR *
opendir(const char *path)
{
    int fd = open(path, O_RDONLY);
    if (fd < 0)
        return NULL;
    DIR *d = fdopendir(fd);
    if (!d)
        close(fd);
    return d;
}

/* Close the directory stream d. */
int
closedir(DIR *dir)
{
    struct nx_dir *d = (struct nx_dir *)dir;
    int r = close(d->d.fd);
    free(d->pos);
    free(d);
    return r;
}

/* Return the descriptor of the directory stream d. */
int
dirfd(DIR *dir)
{
    return dir->fd;
}

/* Read the next block of entries. Return 0 at the end of the directory,
 * -1 on an error, and 1 on success. */
static int
fill(struct nx_dir *d)
{
    long base = 0;
    int n = getdirentries(d->d.fd, d->buf, NX_DIRBUF, &base);
    if (n <= 0)
        return n;
    d->base = base;
    d->len = n;
    d->off = 0;
    return 1;
}

/* Return the next entry of the directory stream d, or a null pointer at
 * the end of the directory. */
struct dirent *
readdir(DIR *dir)
{
    struct nx_dir *d = (struct nx_dir *)dir;
    for (;;) {
        if (d->off >= d->len) {
            if (fill(d) <= 0)
                return NULL;
        }
        struct nx_direct *e = (struct nx_direct *)(d->buf + d->off);
        if (e->d_reclen == 0 || d->off + e->d_reclen > d->len) {
            d->len = 0;
            errno = EIO;
            return NULL;
        }
        d->off += e->d_reclen;
        if (e->d_fileno == 0)
            continue;
        size_t n = e->d_namlen;
        if (n > sizeof d->d.dirent.d_name - 1)
            n = sizeof d->d.dirent.d_name - 1;
        d->d.dirent.d_ino = e->d_fileno;
        d->d.dirent.d_type = DT_UNKNOWN;
        memcpy(d->d.dirent.d_name, e->d_name, n);
        d->d.dirent.d_name[n] = '\0';
        return &d->d.dirent;
    }
}

/* Go back to the first entry of the directory stream d. */
void
rewinddir(DIR *dir)
{
    struct nx_dir *d = (struct nx_dir *)dir;
    lseek(d->d.fd, 0, SEEK_SET);
    d->len = d->off = 0;
}

/* Return the current position in the directory stream d, for seekdir. */
long
telldir(DIR *dir)
{
    struct nx_dir *d = (struct nx_dir *)dir;
    long base = d->len ? d->base : lseek(d->d.fd, 0, SEEK_CUR);
    long off = d->len ? d->off : 0;
    for (int i = 0; i < d->npos; i++)
        if (d->pos[i].base == base && d->pos[i].offset == off)
            return i;
    struct nx_dirpos *p = realloc(d->pos, (d->npos + 1) * sizeof *p);
    if (!p)
        return -1;
    d->pos = p;
    p[d->npos].base = base;
    p[d->npos].offset = off;
    return d->npos++;
}

/* Go to the position loc that telldir gave for the directory stream d. */
void
seekdir(DIR *dir, long loc)
{
    struct nx_dir *d = (struct nx_dir *)dir;
    if (loc < 0 || loc >= d->npos)
        return;
    lseek(d->d.fd, d->pos[loc].base, SEEK_SET);
    d->len = d->off = 0;
    if (d->pos[loc].offset && fill(d) > 0)
        d->off = (int)d->pos[loc].offset;
}

/* Compare two directory entries by name, for scandir. */
int
alphasort(const struct dirent **a, const struct dirent **b)
{
    return strcmp((*a)->d_name, (*b)->d_name);
}

/* Read the directory at path. Keep the entries that select accepts (all
 * entries if select is null), sort them with compar (if it is not null)
 * and put the array in *list. Return the number of entries. */
int
scandir(const char *path, struct dirent ***list, int (*select)(const struct dirent *),
        int (*compar)(const struct dirent **, const struct dirent **))
{
    DIR *dir = opendir(path);
    if (!dir)
        return -1;
    struct dirent **v = NULL, *e;
    int n = 0, cap = 0;
    while ((e = readdir(dir))) {
        if (select && !select(e))
            continue;
        if (n == cap) {
            cap = cap ? cap * 2 : 16;
            struct dirent **nv = realloc(v, cap * sizeof *v);
            if (!nv)
                goto fail;
            v = nv;
        }
        if (!(v[n] = malloc(sizeof *e)))
            goto fail;
        memcpy(v[n++], e, sizeof *e);
    }
    closedir(dir);
    if (compar && n > 1)
        qsort(v, n, sizeof *v, (int (*)(const void *, const void *))compar);
    *list = v;
    return n;
fail:
    while (n > 0)
        free(v[--n]);
    free(v);
    closedir(dir);
    errno = ENOMEM;
    return -1;
}
