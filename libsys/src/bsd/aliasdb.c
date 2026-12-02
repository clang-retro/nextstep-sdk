/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The mail alias data base, from the file /etc/aliases (NetInfo is not
 * read). Each entry is "name: address, address, ...". A line that
 * starts with white space continues the entry. A '#' at the start of a
 * line makes a comment.
 */
#include <aliasdb.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#ifndef ALIASES
#define ALIASES "/etc/aliases"
#endif
#define MAXMEMBERS 256

static FILE *alias_file;
static char *entry;   /* the text of the current entry */
static char *pending; /* the line read after the entry */
static char *members[MAXMEMBERS];
static aliasent alias;

/* Read one line of f into a new string, without the new line. Return
 * null at the end of the file. */
static char *
read_line(FILE *f)
{
    char *s = NULL;
    size_t len = 0, cap = 0;
    int c;
    while ((c = getc(f)) != EOF && c != '\n') {
        if (len + 2 > cap) {
            char *t = realloc(s, cap = cap ? cap * 2 : 128);
            if (!t) {
                free(s);
                return NULL;
            }
            s = t;
        }
        s[len++] = (char)c;
    }
    if (c == EOF && len == 0) {
        free(s);
        return NULL;
    }
    if (!s && !(s = malloc(1)))
        return NULL;
    s[len] = 0;
    return s;
}

/* Open the alias file again at the start. */
void
alias_setent(void)
{
    if (alias_file)
        rewind(alias_file);
    else
        alias_file = fopen(ALIASES, "r");
    free(pending);
    pending = NULL;
}

/* Close the alias file. */
void
alias_endent(void)
{
    if (alias_file)
        fclose(alias_file);
    alias_file = NULL;
    free(pending);
    pending = NULL;
}

/* Return the next alias, or null at the end. The entry is static: the
 * next call changes it. */
aliasent *
alias_getent(void)
{
    char *s, *p, *colon;
    unsigned n = 0;
    if (!alias_file)
        alias_setent();
    if (!alias_file)
        return NULL;
    /* Find the first line of an entry. */
    for (;;) {
        s = pending ? pending : read_line(alias_file);
        pending = NULL;
        if (!s)
            return NULL;
        if (*s && *s != '#' && !isspace((unsigned char)*s) && strchr(s, ':'))
            break;
        free(s);
    }
    /* Join the continuation lines. */
    for (;;) {
        char *t = read_line(alias_file), *u;
        if (!t)
            break;
        if (!isspace((unsigned char)*t) || *t == '\0') {
            pending = t;
            break;
        }
        u = realloc(s, strlen(s) + strlen(t) + 2);
        if (!u) {
            free(t);
            break;
        }
        s = u;
        strcat(s, " ");
        strcat(s, t);
        free(t);
    }
    free(entry);
    entry = s;
    colon = strchr(s, ':');
    *colon = 0;
    for (p = colon - 1; p >= s && isspace((unsigned char)*p); p--)
        *p = 0;
    alias.alias_name = s;
    for (p = strtok(colon + 1, ", \t"); p && n < MAXMEMBERS; p = strtok(NULL, ", \t"))
        members[n++] = p;
    alias.alias_members = members;
    alias.alias_members_len = n;
    alias.alias_local = 1;
    return &alias;
}

/* Return the alias name (the case is not important), or null. */
aliasent *
alias_getbyname(char *name)
{
    aliasent *a;
    alias_setent();
    while ((a = alias_getent()) != NULL)
        if (!strcasecmp(a->alias_name, name))
            break;
    return a;
}
