/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The pasteboard types for file names and file contents. A type is a
 * prefix and the file type. */
#include <appkit/Pasteboard.h>
#include <stdlib.h>
#include <string.h>

static const char filename_prefix[] = "NXTypedFilenamePboardType:";
static const char contents_prefix[] = "NXTypedFileContentsPboardType:";

/* Return the unique string of prefix followed by fileType. */
static NXAtom
make_type(const char *prefix, const char *fileType)
{
    size_t n = strlen(prefix), m = fileType ? strlen(fileType) : 0;
    char *buf = malloc(n + m + 1);
    NXAtom atom;

    if (!buf)
        return NULL;
    memcpy(buf, prefix, n);
    memcpy(buf + n, fileType ? fileType : "", m + 1);
    atom = NXUniqueString(buf);
    free(buf);
    return atom;
}

/* Make the pasteboard type for a file name of the type fileType. */
NXAtom
NXCreateFilenamePboardType(const char *fileType)
{
    return make_type(filename_prefix, fileType);
}

/* Make the pasteboard type for the contents of a file of type fileType. */
NXAtom
NXCreateFileContentsPboardType(const char *fileType)
{
    return make_type(contents_prefix, fileType);
}

/* Get the file type of a pasteboard type, or NULL. */
const char *
NXGetFileType(const char *pboardType)
{
    size_t n;

    if (!pboardType)
        return NULL;
    n = sizeof(filename_prefix) - 1;
    if (strncmp(pboardType, filename_prefix, n) == 0)
        return NXUniqueString(pboardType + n);
    n = sizeof(contents_prefix) - 1;
    if (strncmp(pboardType, contents_prefix, n) == 0)
        return NXUniqueString(pboardType + n);
    return NULL;
}

/* Get the file types of a NULL-terminated list of pasteboard types, with
 * no duplicates. */
const char **
NXGetFileTypes(const char *const *pboardTypes)
{
    const char **out;
    int n = 0, count = 0, i, j;

    if (!pboardTypes)
        return NULL;
    while (pboardTypes[n])
        n++;
    out = malloc((n + 1) * sizeof(*out));
    if (!out)
        return NULL;
    for (i = 0; i < n; i++) {
        const char *t = NXGetFileType(pboardTypes[i]);
        if (!t)
            continue;
        for (j = 0; j < count && out[j] != t; j++)
            ;
        if (j == count)
            out[count++] = t;
    }
    if (count == 0) {
        free(out);
        return NULL;
    }
    out[count] = NULL;
    return out;
}
