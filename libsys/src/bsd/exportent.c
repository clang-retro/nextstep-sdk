/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The functions of the exported file system table (/etc/xtab). Each line
 * has a directory, white space, and the options (with or without a '-'
 * before them). A '#' starts a comment.
 */
#include <exportent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static char line[1024];
static char optbuf[256];
static struct exportent ent;

/* Open the table for reading and writing. Make it if it does not
 * exist. Return the stream, or null. */
FILE *
setexportent(void)
{
    FILE *f = fopen(TABFILE, "r+");
    if (!f)
        f = fopen(TABFILE, "w+");
    return f;
}

/* Close the table. */
void
endexportent(FILE *filep)
{
    if (filep)
        fclose(filep);
}

/* Return the next entry of the table, or null at the end. The entry is
 * static: the next call changes it. */
struct exportent *
getexportent(FILE *filep)
{
    while (filep && fgets(line, sizeof line, filep)) {
        char *p = line, *dir, *opt;
        line[strcspn(line, "#\n")] = 0;
        p += strspn(p, " \t");
        if (!*p)
            continue;
        dir = p;
        p += strcspn(p, " \t");
        if (*p)
            *p++ = 0;
        p += strspn(p, " \t");
        if (*p == '-')
            p++;
        opt = p;
        p += strcspn(p, " \t");
        *p = 0;
        ent.xent_dirname = dir;
        ent.xent_options = opt;
        return &ent;
    }
    return NULL;
}

/* Return the value of the option opt of xent: the text after '=', or
 * an empty string if the option has no value. Return null if xent does
 * not have the option. The value is static. */
char *
getexportopt(struct exportent *xent, char *opt)
{
    const char *p = xent ? xent->xent_options : NULL;
    size_t n = strlen(opt);
    while (p && *p) {
        size_t len = strcspn(p, ",");
        if (len >= n && !strncmp(p, opt, n) && (len == n || p[n] == '=')) {
            size_t v = len > n ? len - n - 1 : 0;
            if (v >= sizeof optbuf)
                v = sizeof optbuf - 1;
            memcpy(optbuf, p + n + 1, len > n ? v : 0);
            optbuf[v] = 0;
            return optbuf;
        }
        p += len;
        if (*p == ',')
            p++;
    }
    return NULL;
}

/* Add the directory dirname with the options to the end of the table.
 * Return 0, or -1 on an error. */
int
addexportent(FILE *filep, char *dirname, char *options)
{
    if (!filep || fseek(filep, 0L, SEEK_END) < 0)
        return -1;
    if (options && *options)
        fprintf(filep, "%s -%s\n", dirname, options);
    else
        fprintf(filep, "%s\n", dirname);
    return fflush(filep) == 0 ? 0 : -1;
}

/* Remove the entries of the directory dirname from the table. Return 0
 * if an entry was removed, or -1. */
int
remexportent(FILE *filep, char *dirname)
{
    char buf[1024], *out = NULL;
    size_t len = 0, cap = 0;
    int found = 0;
    if (!filep)
        return -1;
    rewind(filep);
    while (fgets(buf, sizeof buf, filep)) {
        size_t n = strlen(buf), d = strspn(buf, " \t");
        size_t w = strcspn(buf + d, " \t\n#");
        if (w == strlen(dirname) && !strncmp(buf + d, dirname, w)) {
            found = 1;
            continue;
        }
        if (len + n + 1 > cap) {
            char *o = realloc(out, cap = (len + n + 1) * 2);
            if (!o) {
                free(out);
                return -1;
            }
            out = o;
        }
        memcpy(out + len, buf, n);
        len += n;
    }
    if (found) {
        rewind(filep);
        if (len)
            fwrite(out, 1, len, filep);
        fflush(filep);
        ftruncate(fileno(filep), (off_t)len);
    }
    free(out);
    rewind(filep);
    return found ? 0 : -1;
}
