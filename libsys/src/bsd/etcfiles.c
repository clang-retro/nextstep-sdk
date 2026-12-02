/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Functions that read the system files /etc/shells, /etc/ttys and
 * /etc/fstab.
 */
#include <ctype.h>
#include <fstab.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ttyent.h>
#include <unistd.h>

/* /etc/shells */

static FILE *shells;
static char shell_line[1024];
static int shell_default; /* index in the built-in list, if no file */
static const char *const builtin_shells[] = { "/bin/sh", "/bin/csh", NULL };

/* Go back to the first shell. */
void
setusershell(void)
{
    if (shells)
        rewind(shells);
    else
        shells = fopen("/etc/shells", "r");
    shell_default = 0;
}

/* Close /etc/shells. */
void
endusershell(void)
{
    if (shells)
        fclose(shells);
    shells = NULL;
    shell_default = 0;
}

/* Return the next valid login shell. If /etc/shells is not there, the
 * shells are /bin/sh and /bin/csh. */
char *
getusershell(void)
{
    if (!shells && !shell_default)
        shells = fopen("/etc/shells", "r");
    if (!shells) {
        const char *s = builtin_shells[shell_default];
        if (s)
            shell_default++;
        return (char *)s;
    }
    while (fgets(shell_line, sizeof shell_line, shells)) {
        char *p = shell_line, *q;
        while (isspace((unsigned char)*p))
            p++;
        if (*p != '/')
            continue;
        for (q = p; *q && !isspace((unsigned char)*q) && *q != '#'; q++)
            ;
        *q = '\0';
        return p;
    }
    return NULL;
}

/* /etc/ttys */

static FILE *ttys;
static char tty_line[1024];
static struct ttyent tty;

/* Get the next field of a line of /etc/ttys: a word, or a quoted string.
 * Advance *pp past it. */
static char *
tty_field(char **pp)
{
    char *p = *pp, *start;
    while (*p == ' ' || *p == '\t')
        p++;
    if (!*p || *p == '#' || *p == '\n')
        return NULL;
    if (*p == '"') {
        start = ++p;
        while (*p && *p != '"')
            p++;
    } else {
        start = p;
        while (*p && *p != ' ' && *p != '\t' && *p != '\n' && *p != '#')
            p++;
    }
    if (*p == '#') {
        *p = '\0';
        *pp = p;
    } else {
        if (*p)
            *p++ = '\0';
        *pp = p;
    }
    return start;
}

/* Open /etc/ttys, or go back to its start. Return 1 on success. */
int
setttyent(void)
{
    if (ttys) {
        rewind(ttys);
        return 1;
    }
    ttys = fopen("/etc/ttys", "r");
    return ttys != NULL;
}

/* Close /etc/ttys. Return 1. */
int
endttyent(void)
{
    if (ttys)
        fclose(ttys);
    ttys = NULL;
    return 1;
}

/* Return the next terminal of /etc/ttys. */
struct ttyent *
getttyent(void)
{
    if (!ttys && !setttyent())
        return NULL;
    while (fgets(tty_line, sizeof tty_line, ttys)) {
        char *p = tty_line, *f;
        if (!(tty.ty_name = tty_field(&p)))
            continue;
        tty.ty_getty = tty_field(&p);
        tty.ty_type = tty_field(&p);
        tty.ty_status = 0;
        tty.ty_window = NULL;
        tty.ty_comment = NULL;
        while ((f = tty_field(&p))) {
            if (!strcmp(f, "on"))
                tty.ty_status |= TTY_ON;
            else if (!strcmp(f, "off"))
                tty.ty_status &= ~TTY_ON;
            else if (!strcmp(f, "secure"))
                tty.ty_status |= TTY_SECURE;
            else if (!strncmp(f, "window=", 7))
                tty.ty_window = f + 7;
        }
        char *c = strchr(p, '#');
        if (c) {
            c++;
            while (*c == ' ' || *c == '\t')
                c++;
            c[strcspn(c, "\n")] = '\0';
            tty.ty_comment = c;
        }
        return &tty;
    }
    return NULL;
}

/* Find the terminal name in /etc/ttys. */
struct ttyent *
getttynam(const char *name)
{
    struct ttyent *t;
    setttyent();
    while ((t = getttyent()))
        if (!strcmp(t->ty_name, name))
            break;
    endttyent();
    return t;
}

/* /etc/fstab */

static FILE *fstab;
static char fs_line[1024];
static struct fstab fs;

/* Open /etc/fstab, or go back to its start. Return 1 on success. */
int
setfsent(void)
{
    if (fstab) {
        rewind(fstab);
        return 1;
    }
    fstab = fopen("/etc/fstab", "r");
    return fstab != NULL;
}

/* Close /etc/fstab. */
void
endfsent(void)
{
    if (fstab)
        fclose(fstab);
    fstab = NULL;
}

/* Return the next file system of /etc/fstab. The fields are: the device,
 * the mount point, the type, the options, the dump frequency and the
 * pass number. The type is "rw", "ro", "rq", "sw" or "xx" in the old
 * format, or comes from the options. */
struct fstab *
getfsent(void)
{
    if (!fstab && !setfsent())
        return NULL;
    while (fgets(fs_line, sizeof fs_line, fstab)) {
        char *w[6] = { 0 };
        int n = 0;
        char *p = strtok(fs_line, " \t\n");
        if (!p || *p == '#')
            continue;
        for (; p && n < 6; p = strtok(NULL, " \t\n"))
            w[n++] = p;
        if (n < 2)
            continue;
        fs.fs_spec = w[0];
        fs.fs_file = w[1];
        fs.fs_vfstype = w[2] ? w[2] : "";
        fs.fs_mntops = w[3] ? w[3] : "";
        fs.fs_freq = w[4] ? atoi(w[4]) : 0;
        fs.fs_passno = w[5] ? atoi(w[5]) : 0;
        fs.fs_type = FSTAB_XX;
        static const char *const types[] = { FSTAB_RW, FSTAB_RQ, FSTAB_RO, FSTAB_SW,
                                             FSTAB_XX };
        for (int i = 0; i < 5; i++) {
            const char *opt = fs.fs_mntops;
            size_t l = strlen(types[i]);
            while (*opt) {
                if (!strncmp(opt, types[i], l) && (opt[l] == ',' || !opt[l])) {
                    fs.fs_type = (char *)types[i];
                    goto found;
                }
                opt += strcspn(opt, ",");
                if (*opt)
                    opt++;
            }
        }
    found:
        return &fs;
    }
    return NULL;
}

/* Find the file system for the device spec in /etc/fstab. */
struct fstab *
getfsspec(const char *spec)
{
    struct fstab *f;
    setfsent();
    while ((f = getfsent()))
        if (!strcmp(f->fs_spec, spec))
            break;
    return f;
}

/* Find the file system mounted at file in /etc/fstab. */
struct fstab *
getfsfile(const char *file)
{
    struct fstab *f;
    setfsent();
    while ((f = getfsent()))
        if (!strcmp(f->fs_file, file))
            break;
    return f;
}

/* Find the first file system of type type ("rw", "ro" and so on) in
 * /etc/fstab. */
struct fstab *
getfstype(const char *type)
{
    struct fstab *f;
    setfsent();
    while ((f = getfsent()))
        if (!strcmp(f->fs_type, type))
            break;
    return f;
}
