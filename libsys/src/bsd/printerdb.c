/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The printer data base, from the file /etc/printcap (NetInfo is not
 * read). An entry is "name|name|...:key=value:key#number:flag:". A '\'
 * at the end of a line continues the entry on the next line. A '#' at
 * the start of a line makes a comment.
 */
#include <printerdb.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef PRINTCAP
#define PRINTCAP "/etc/printcap"
#endif
#define MAXNAMES 16
#define MAXPROPS 128

static FILE *pr_file;
static char *entry;
static char *names[MAXNAMES + 1];
static prdb_property props[MAXPROPS];
static prdb_ent ent;

/* Open the printer data base at the start. The argument (a NetInfo
 * domain) is not used. */
void
prdb_set(const char *domain)
{
    (void)domain;
    if (pr_file)
        rewind(pr_file);
    else
        pr_file = fopen(PRINTCAP, "r");
}

/* Close the printer data base. */
void
prdb_end(void)
{
    if (pr_file)
        fclose(pr_file);
    pr_file = NULL;
}

/* Read the next entry of f into a new string, with the continuation
 * lines joined. Return null at the end of the file. */
static char *
read_entry(FILE *f)
{
    char buf[1024], *s = NULL;
    size_t len = 0;
    while (fgets(buf, sizeof buf, f)) {
        size_t n = strlen(buf);
        int more;
        char *t;
        if (!s && (buf[0] == '#' || buf[0] == '\n'))
            continue;
        while (n && (buf[n - 1] == '\n' || buf[n - 1] == '\r'))
            buf[--n] = 0;
        more = n && buf[n - 1] == '\\';
        if (more)
            buf[--n] = 0;
        t = realloc(s, len + n + 1);
        if (!t) {
            free(s);
            return NULL;
        }
        s = t;
        memcpy(s + len, buf, n + 1);
        len += n;
        if (!more)
            return s;
    }
    return s;
}

/* Return the next printer, or null at the end. The entry is static: the
 * next call changes it. */
const prdb_ent *
prdb_get(void)
{
    char *s, *p, *field;
    unsigned nn = 0, np = 0;
    if (!pr_file)
        prdb_set(NULL);
    if (!pr_file || !(s = read_entry(pr_file)))
        return NULL;
    free(entry);
    entry = s;
    p = s;
    field = strsep(&p, ":");
    for (char *n = strsep(&field, "|"); n && nn < MAXNAMES; n = strsep(&field, "|"))
        names[nn++] = n;
    names[nn] = NULL;
    while (p && np < MAXPROPS) {
        char *f = strsep(&p, ":"), *v;
        f += strspn(f, " \t");
        if (!*f)
            continue;
        v = f + strcspn(f, "=#");
        props[np].pp_key = f;
        if (*v) {
            *v = 0;
            props[np].pp_value = v + 1;
        } else {
            props[np].pp_value = v;
        }
        np++;
    }
    ent.pe_name = names;
    ent.pe_nprops = np;
    ent.pe_prop = props;
    return &ent;
}

/* Return the printer with the name, or null. */
const prdb_ent *
prdb_getbyname(const char *name)
{
    const prdb_ent *e;
    prdb_set(NULL);
    while ((e = prdb_get()) != NULL) {
        char **n;
        for (n = e->pe_name; *n; n++)
            if (!strcmp(*n, name))
                return e;
    }
    return NULL;
}
