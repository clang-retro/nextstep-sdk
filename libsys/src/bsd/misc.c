/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Small 4.3BSD library functions: queues, terminal names, error messages,
 * the mount table, the old regular expression and dbm interfaces, and
 * user data base functions.
 */
#include <dirent.h>
#include <grp.h>
#include <mntent.h>
#include <ndbm.h>
#include <pwd.h>
#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <ttyent.h>
#include <unistd.h>

/* An element of a doubly linked queue, for insque and remque. */
struct qelem {
    struct qelem *q_forw;
    struct qelem *q_back;
};

/* Put elem in a queue after pred. */
void
insque(void *elem, void *pred)
{
    struct qelem *e = elem, *p = pred;
    if (!p) {
        e->q_forw = e->q_back = NULL;
        return;
    }
    e->q_forw = p->q_forw;
    e->q_back = p;
    if (p->q_forw)
        p->q_forw->q_back = e;
    p->q_forw = e;
}

/* Remove elem from its queue. */
void
remque(void *elem)
{
    struct qelem *e = elem;
    if (e->q_forw)
        e->q_forw->q_back = e->q_back;
    if (e->q_back)
        e->q_back->q_forw = e->q_forw;
}

/* Find the name of the terminal fd in /dev. Return a static buffer, or
 * null if fd is not a terminal. */
char *
ttyname(int fd)
{
    static char buf[64];
    struct stat fst, st;
    if (!isatty(fd) || fstat(fd, &fst) < 0)
        return NULL;
    DIR *d = opendir("/dev");
    if (!d)
        return NULL;
    struct dirent *e;
    char *res = NULL;
    while ((e = readdir(d))) {
        if (e->d_ino != fst.st_ino)
            continue;
        snprintf(buf, sizeof buf, "/dev/%s", e->d_name);
        if (stat(buf, &st) == 0 && st.st_dev == fst.st_dev && st.st_ino == fst.st_ino) {
            res = buf;
            break;
        }
    }
    closedir(d);
    return res;
}

/* Return the line number in /etc/ttys of the terminal of the process (on
 * the standard input, output or error), or 0 if it is not there. */
int
ttyslot(void)
{
    char *name = NULL;
    for (int fd = 0; fd < 3 && !name; fd++)
        name = ttyname(fd);
    if (!name)
        return 0;
    char *base = strrchr(name, '/');
    base = base ? base + 1 : name;
    struct ttyent *t;
    int slot = 1;
    setttyent();
    while ((t = getttyent())) {
        if (!strcmp(t->ty_name, base)) {
            endttyent();
            return slot;
        }
        slot++;
    }
    endttyent();
    return 0;
}

/* The error messages, indexed by the error number. A constructor fills
 * the table from strerror. */
#define NX_NERR 135
const char *sys_errlist[NX_NERR];
int sys_nerr = NX_NERR;

/* Fill sys_errlist. */
__attribute__((constructor)) static void
fill_errlist(void)
{
    for (int i = 0; i < NX_NERR; i++)
        sys_errlist[i] = strerror(i);
}

/* The mount table (Sun style). */

/* Open the file system table path with the fopen mode type. */
FILE *
setmntent(const char *path, const char *type)
{
    return fopen(path, type);
}

/* Close the file system table fp. Return 1. */
int
endmntent(FILE *fp)
{
    if (fp)
        fclose(fp);
    return 1;
}

/* Return the next entry of the file system table fp. */
struct mntent *
getmntent(FILE *fp)
{
    static char line[1024];
    static struct mntent m;
    while (fgets(line, sizeof line, fp)) {
        char *w[6] = { 0 };
        int n = 0;
        char *p = strtok(line, " \t\n");
        if (!p || *p == '#')
            continue;
        for (; p && n < 6; p = strtok(NULL, " \t\n"))
            w[n++] = p;
        if (n < 4)
            continue;
        m.mnt_fsname = w[0];
        m.mnt_dir = w[1];
        m.mnt_type = w[2];
        m.mnt_opts = w[3];
        m.mnt_freq = w[4] ? atoi(w[4]) : 0;
        m.mnt_passno = w[5] ? atoi(w[5]) : 0;
        return &m;
    }
    return NULL;
}

/* Write the entry m at the end of the file system table fp. Return 0 on
 * success and 1 on an error. */
int
addmntent(FILE *fp, const struct mntent *m)
{
    if (fseek(fp, 0, SEEK_END) < 0)
        return 1;
    if (fprintf(fp, "%s %s %s %s %d %d\n", m->mnt_fsname, m->mnt_dir, m->mnt_type, m->mnt_opts,
                m->mnt_freq, m->mnt_passno) < 0)
        return 1;
    return fflush(fp) ? 1 : 0;
}

/* Find the option opt in the options of m. Return a pointer to it, or
 * null. */
char *
hasmntopt(const struct mntent *m, const char *opt)
{
    size_t l = strlen(opt);
    char *p = m->mnt_opts;
    while (p && *p) {
        if (!strncmp(p, opt, l) && (p[l] == ',' || p[l] == '=' || !p[l]))
            return p;
        p = strchr(p, ',');
        if (p)
            p++;
    }
    return NULL;
}

/* The old (4.2BSD) regular expression interface. */

static regex_t re_current;
static int re_valid;

/* Compile the regular expression s for re_exec. A null or empty s keeps
 * the last expression. Return null on success, or an error message. */
char *
re_comp(const char *s)
{
    if (!s || !*s)
        return re_valid ? NULL : "No previous regular expression";
    if (re_valid)
        regfree(&re_current);
    re_valid = regcomp(&re_current, s, REG_NOSUB) == 0;
    return re_valid ? NULL : "Invalid regular expression";
}

/* Match s against the expression of re_comp. Return 1 on a match, 0 if
 * there is no match and -1 if there is no expression. */
int
re_exec(const char *s)
{
    if (!re_valid)
        return -1;
    return regexec(&re_current, s, 0, NULL, 0) == 0;
}

/* The old dbm interface: one data base, on top of ndbm. */

typedef struct {
    char *dptr;
    int dsize;
} nx_datum;

static DBM *dbm_current;

/* Change an old datum to an ndbm datum. */
static datum
to_datum(nx_datum d)
{
    datum r;
    r.dptr = d.dptr;
    r.dsize = d.dsize;
    return r;
}

/* Change an ndbm datum to an old datum. */
static nx_datum
from_datum(datum d)
{
    nx_datum r;
    r.dptr = d.dptr;
    r.dsize = (int)d.dsize;
    return r;
}

/* Open the data base file (file.dir and file.pag). Return 0 on success
 * and -1 on an error. */
int
dbminit(const char *file)
{
    if (dbm_current)
        dbm_close(dbm_current);
    dbm_current = dbm_open(file, 2, 0);
    if (!dbm_current)
        dbm_current = dbm_open(file, 0, 0);
    return dbm_current ? 0 : -1;
}

/* Close the data base. */
int
dbmclose(void)
{
    if (dbm_current)
        dbm_close(dbm_current);
    dbm_current = NULL;
    return 0;
}

/* Return the content for key, or a null pointer if there is none. */
nx_datum
fetch(nx_datum key)
{
    datum none = { 0 };
    return from_datum(dbm_current ? dbm_fetch(dbm_current, to_datum(key)) : none);
}

/* Store content under key (replace an old content). Return 0 on
 * success. */
int
store(nx_datum key, nx_datum content)
{
    if (!dbm_current)
        return -1;
    return dbm_store(dbm_current, to_datum(key), to_datum(content), DBM_REPLACE);
}

/* Remove key and its content. Return 0 on success. */
int
delete(nx_datum key)
{
    if (!dbm_current)
        return -1;
    return dbm_delete(dbm_current, to_datum(key));
}

/* Return the first key of the data base. */
nx_datum
firstkey(void)
{
    datum none = { 0 };
    return from_datum(dbm_current ? dbm_firstkey(dbm_current) : none);
}

/* Return the key after key. */
nx_datum
nextkey(nx_datum key)
{
    datum none = { 0 };
    (void)key;
    return from_datum(dbm_current ? dbm_nextkey(dbm_current) : none);
}

/* User data base functions. */

/* Put the /etc/passwd line of user uid (without the newline) in buf.
 * Return 0 on success and nonzero on an error. */
int
getpw(int uid, char *buf)
{
    char line[1024];
    FILE *f = fopen("/etc/passwd", "r");
    if (!f)
        return 1;
    while (fgets(line, sizeof line, f)) {
        char *p = strchr(line, ':');
        if (!p || !(p = strchr(p + 1, ':')))
            continue;
        if (atoi(p + 1) == uid && p[1] != ':') {
            line[strcspn(line, "\n")] = '\0';
            strcpy(buf, line);
            fclose(f);
            return 0;
        }
    }
    fclose(f);
    return 1;
}

/* Set the supplementary groups of the process to the groups of user
 * name in /etc/group, and group. */
int
initgroups(const char *name, gid_t group)
{
    gid_t list[16];
    int n = 0;
    struct group *g;
    list[n++] = group;
    setgrent();
    while ((g = getgrent()) && n < 16) {
        if (g->gr_gid == group)
            continue;
        for (char **m = g->gr_mem; m && *m; m++)
            if (!strcmp(*m, name)) {
                list[n++] = g->gr_gid;
                break;
            }
    }
    endgrent();
    return setgroups(n, list);
}
