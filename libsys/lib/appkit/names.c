/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Named objects: a list of (name, owner, object) entries. */
#include <appkit/Application.h>
#include <stdlib.h>
#include <string.h>

/* One named object. */
typedef struct named {
    struct named *next;
    char *name;
    id owner;
    id object;
} named;

static named *names;

/* Find the entry for name and owner. If any is YES, a nil owner finds
 * the name for each owner. */
static named **
find(const char *name, id owner, BOOL any)
{
    named **p;

    for (p = &names; *p; p = &(*p)->next)
        if (strcmp((*p)->name, name) == 0 && ((any && owner == nil) || (*p)->owner == owner))
            return p;
    return NULL;
}

/* Find the object that has the name for the owner. */
id
NXGetNamedObject(const char *name, id owner)
{
    named **p = name ? find(name, owner, YES) : NULL;

    return p ? (*p)->object : (id)(long)NXNullObject;
}

/* Get the name of an object, or NULL. */
const char *
NXGetObjectName(id theObject)
{
    named *n;

    for (n = names; n; n = n->next)
        if (n->object == theObject)
            return n->name;
    return NULL;
}

/* Give a name to an object. Return 0, or -1 if the name is used. */
int
NXNameObject(const char *name, id theObject, id owner)
{
    named *n;

    if (!name || find(name, owner, NO))
        return -1;
    n = malloc(sizeof(*n));
    if (!n)
        return -1;
    n->name = strdup(name);
    if (!n->name) {
        free(n);
        return -1;
    }
    n->owner = owner;
    n->object = theObject;
    n->next = names;
    names = n;
    return 0;
}

/* Remove a name. Return 0, or -1 if the name is not known. */
int
NXUnnameObject(const char *name, id owner)
{
    named **p = name ? find(name, owner, NO) : NULL;
    named *n;

    if (!p)
        return -1;
    n = *p;
    *p = n->next;
    free(n->name);
    free(n);
    return 0;
}
