/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* User names, user objects and user paths. */
#include "dpsprivate.h"

#include <stdlib.h>
#include <string.h>

/* The user names. The index of a name is its position plus 1. */
static char **user_names;
static int n_user_names, max_user_names;

/* The last user object index that DPSDefineUserObject selected. */
static int last_user_object;

/* Returns the index of name, or 0 if it has no index. */
static int
find_name(const char *name)
{
    int i;
    for (i = 0; i < n_user_names; i++)
        if (strcmp(user_names[i], name) == 0)
            return i + 1;
    return 0;
}

/* Gives a new index to name. Returns the index, or 0. */
static int
add_name(const char *name)
{
    char *copy;
    if (n_user_names == max_user_names) {
        int n = max_user_names ? max_user_names * 2 : 32;
        char **p = realloc(user_names, n * sizeof(*p));
        if (!p)
            return 0;
        user_names = p;
        max_user_names = n;
    }
    copy = malloc(strlen(name) + 1);
    if (!copy)
        return 0;
    strcpy(copy, name);
    user_names[n_user_names++] = copy;
    return n_user_names;
}

/*
 * Gives a user name index to each name. If ctxt uses user name indices,
 * the function sends "index /name defineusername" for each new name.
 */
void
DPSMapNames(DPSContext ctxt, unsigned int nNames, const char *const *names,
            long int *const *indices)
{
    const char *name = NULL;
    unsigned int i;
    for (i = 0; i < nNames; i++) {
        int index;
        if (names[i])
            name = names[i];
        if (!name)
            continue;
        if (strlen(name) > 128) {
            _DPSError(ctxt, dps_err_nameTooLong, (unsigned long)name, strlen(name));
            continue;
        }
        index = find_name(name);
        if (!index) {
            index = add_name(name);
            if (!index) {
                _DPSError(ctxt, dps_err_outOfMemory, strlen(name) + 1, 0);
                continue;
            }
            if (ctxt && ctxt->nameEncoding == dps_indexed) {
                _DPSWrap w;
                if (_DPSWrapBegin(&w, ctxt)) {
                    _DPSWrapInt(&w, index);
                    _DPSWrapLitName(&w, name);
                    _DPSWrapName(&w, "defineusername");
                    _DPSWrapEnd(&w, NULL, 0);
                }
            }
        }
        if (indices[i])
            *indices[i] = index;
    }
}

/* Returns the user name that has the index, or NULL. */
const char *
DPSNameFromIndex(int index)
{
    if (index < 1 || index > n_user_names)
        return NULL;
    return user_names[index - 1];
}

/* Returns a user name (type 0) or a system name (type -1), or NULL. */
const char *
DPSNameFromTypeAndIndex(short type, int index)
{
    if (type == 0)
        return DPSNameFromIndex(index);
    if (type == -1)
        return _DPSSystemName(index);
    return NULL;
}

/*
 * Gives a user object index to the object on the operand stack: sends
 * "index exch defineuserobject" to the current context.
 */
int
DPSDefineUserObject(int index)
{
    _DPSWrap w;
    if (index <= 0)
        index = ++last_user_object;
    else if (index > last_user_object)
        last_user_object = index;
    if (_DPSWrapBegin(&w, DPSGetCurrentContext())) {
        _DPSWrapInt(&w, index);
        _DPSWrapName(&w, "exch");
        _DPSWrapName(&w, "defineuserobject");
        _DPSWrapEnd(&w, NULL, 0);
    }
    return index;
}

/* Removes a user object: sends "index undefineuserobject". */
void
DPSUndefineUserObject(int index)
{
    _DPSWrap w;
    if (_DPSWrapBegin(&w, DPSGetCurrentContext())) {
        _DPSWrapInt(&w, index);
        _DPSWrapName(&w, "undefineuserobject");
        _DPSWrapEnd(&w, NULL, 0);
    }
}

/* The number of operands of each user path operator. */
static const unsigned char path_operands[] = {4, 2, 2, 2, 2, 6, 6, 5, 5, 5, 0, 0};

/* The names of the user path operators. */
static const char *const path_names[] = {
    "setbbox",  "moveto", "rmoveto", "lineto", "rlineto",   "curveto",
    "rcurveto", "arc",    "arcn",    "arct",   "closepath", "ucache",
};

/* Reads number i of an array in the format numType. */
static void
put_number(_DPSWrap *w, const void *array, int i, int numType)
{
    int base = numType & 0x7f;
    int big = !(numType & 0x80);
    const unsigned char *p;
    unsigned char tmp[4];
    int size = base == 48 ? 4 : base >= 32 ? 2 : 4;
    int scale = base == 48 ? 0 : base >= 32 ? base - 32 : base;
#if DPS_DEF_TOKENTYPE == DPS_HI_IEEE
    int host_big = 1;
#else
    int host_big = 0;
#endif
    int k;

    p = (const unsigned char *)array + i * size;
    for (k = 0; k < size; k++)
        tmp[k] = big == host_big ? p[k] : p[size - 1 - k];
    if (base == 48) {
        float f;
        memcpy(&f, tmp, 4);
        _DPSWrapReal(w, f);
    } else {
        long v;
        if (size == 2) {
            short s;
            memcpy(&s, tmp, 2);
            v = s;
        } else {
            memcpy(&v, tmp, 4);
        }
        if (scale == 0)
            _DPSWrapInt(w, (int)v);
        else
            _DPSWrapReal(w, (double)v / (double)(1L << scale));
    }
}

/*
 * Sends a user path as an executable array, then the matrix (if there
 * is one) and the operator that has the system name index action.
 * If the library does not know the name of action, it sends only the
 * user path and the matrix.
 */
void
DPSDoUserPathWithMatrix(void *coords, int numCoords, DPSNumberFormat numType, unsigned char *ops,
                        int numOps, void *bbox, int action, float matrix[6])
{
    _DPSWrap w;
    int i, c = 0, count = 0, hasBBox = 0;
    const char *actionName = _DPSSystemName(action);

    if (!_DPSWrapBegin(&w, DPSGetCurrentContext()))
        return;
    for (i = 0; i < numOps; i++)
        if (ops[i] == dps_setbbox)
            hasBBox = 1;
    i = 0;
    if (numOps > 0 && ops[0] == dps_ucache) {
        _DPSWrapName(&w, "ucache");
        count++;
        i = 1;
    }
    if (!hasBBox && bbox) {
        int k;
        for (k = 0; k < 4; k++)
            put_number(&w, bbox, k, numType);
        _DPSWrapName(&w, "setbbox");
        count += 5;
    }
    for (; i < numOps; i++) {
        int op = ops[i], k;
        if (op > dps_ucache)
            continue;
        for (k = 0; k < path_operands[op] && c < numCoords; k++, c++)
            put_number(&w, coords, c, numType);
        _DPSWrapName(&w, path_names[op]);
        count += k + 1;
    }
    _DPSWrapProc(&w, count);
    if (matrix)
        _DPSWrapFloatArray(&w, matrix, 6);
    if (actionName)
        _DPSWrapName(&w, actionName);
    _DPSWrapEnd(&w, NULL, 0);
}

/* Sends a user path and the operator that has the system name index action. */
void
DPSDoUserPath(void *coords, int numCoords, DPSNumberFormat numType, unsigned char *ops, int numOps,
              void *bbox, int action)
{
    DPSDoUserPathWithMatrix(coords, numCoords, numType, ops, numOps, bbox, action, NULL);
}
