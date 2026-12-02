/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * NXStringTable: a HashTable of strings with string keys. The table owns
 * copies of its keys and values. The file format is a sequence of
 * entries "key" = "value"; or "key"; (the value is the key). Comments
 * are C comments. In strings, \n, \t, \", \\ and \ooo (octal) are
 * escapes.
 */
#include <objc/NXStringTable.h>
#include <stdlib.h>
#include <string.h>

/* Return a copy of s in malloc memory. */
static char *
copy_string(const char *s)
{
    size_t n = strlen(s) + 1;
    char *p = malloc(n);

    if (p)
        memcpy(p, s, n);
    return p;
}

/* Skip white space and comments. Return the next character, or -1. */
static int
skip_space(NXStream *s)
{
    int c;

    for (;;) {
        c = NXGetc(s);
        if (c == -1)
            return -1;
        if (c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f')
            continue;
        if (c == '/') {
            int d = NXGetc(s);

            if (d == '*') {
                int prev = 0;

                while ((c = NXGetc(s)) != -1 && !(prev == '*' && c == '/'))
                    prev = c;
                if (c == -1)
                    return -1;
                continue;
            }
            if (d == '/') {
                while ((c = NXGetc(s)) != -1 && c != '\n')
                    ;
                continue;
            }
            if (d != -1)
                NXUngetc(s);
        }
        return c;
    }
}

/* Read a quoted string after its first quote into buf. Return 0, or -1
 * at the end of the stream. */
static int
read_string(NXStream *s, char *buf)
{
    int n = 0, c;

    while ((c = NXGetc(s)) != -1 && c != '"') {
        if (c == '\\') {
            c = NXGetc(s);
            if (c == -1)
                return -1;
            switch (c) {
            case 'n':
                c = '\n';
                break;
            case 't':
                c = '\t';
                break;
            case 'r':
                c = '\r';
                break;
            default:
                if (c >= '0' && c <= '7') {
                    int v = c - '0', i;

                    for (i = 0; i < 2; i++) {
                        c = NXGetc(s);
                        if (c < '0' || c > '7') {
                            if (c != -1)
                                NXUngetc(s);
                            break;
                        }
                        v = v * 8 + c - '0';
                    }
                    c = v;
                }
                break;
            }
        }
        if (n < MAX_NXSTRINGTABLE_LENGTH - 1)
            buf[n++] = (char)c;
    }
    buf[n] = 0;
    return c == -1 ? -1 : 0;
}

/* Write str to s in quotes, with escapes. */
static void
write_string(NXStream *s, const char *str)
{
    NXPutc(s, '"');
    for (; *str; str++) {
        switch (*str) {
        case '"':
        case '\\':
            NXPutc(s, '\\');
            NXPutc(s, *str);
            break;
        case '\n':
            NXPutc(s, '\\');
            NXPutc(s, 'n');
            break;
        case '\t':
            NXPutc(s, '\\');
            NXPutc(s, 't');
            break;
        default:
            NXPutc(s, *str);
            break;
        }
    }
    NXPutc(s, '"');
}

@implementation NXStringTable

/* Initialize an empty table of strings. */
- init
{
    return [super initKeyDesc:"*" valueDesc:"*"];
}

/* Release the table and its strings. */
- free
{
    [self freeKeys:free values:free];
    return [super free];
}

/* Return the value of the string aString, or NULL. */
- (const char *)valueForStringKey:(const char *)aString
{
    return [self valueForKey:aString];
}

/* Set the value of aKey to a copy of aValue. Release the old value. */
- (void *)insertKey:(const void *)aKey value:(void *)aValue
{
    void *old;
    char *v = copy_string(aValue);

    if (v == NULL)
        return NULL;
    if ([self isKey:aKey]) {
        old = [super insertKey:aKey value:v];
        free(old);
    } else {
        char *k = copy_string(aKey);

        if (k == NULL) {
            free(v);
            return NULL;
        }
        [super insertKey:k value:v];
    }
    return NULL;
}

/* Remove aKey and release its strings. Return NULL. */
- (void *)removeKey:(const void *)aKey
{
    NXHashState st = [self initState];
    const void *k;
    void *v;

    while ([self nextState:&st key:&k value:&v])
        if (strcmp(k, aKey) == 0) {
            [super removeKey:k];
            free((void *)k);
            free(v);
            break;
        }
    return NULL;
}

/* Add the entries of stream to the table. Return self, or nil if the
 * stream has a syntax error. */
- readFromStream:(NXStream *)stream
{
    char *key = malloc(MAX_NXSTRINGTABLE_LENGTH), *value = malloc(MAX_NXSTRINGTABLE_LENGTH);
    id result = self;
    int c;

    if (key == NULL || value == NULL) {
        free(key);
        free(value);
        return nil;
    }
    while ((c = skip_space(stream)) != -1) {
        if (c != '"' || read_string(stream, key) < 0) {
            result = nil;
            break;
        }
        c = skip_space(stream);
        if (c == '=') {
            if (skip_space(stream) != '"' || read_string(stream, value) < 0) {
                result = nil;
                break;
            }
            c = skip_space(stream);
        } else {
            strcpy(value, key);
        }
        if (c != ';') {
            result = nil;
            break;
        }
        [self insertKey:key value:value];
    }
    free(key);
    free(value);
    return result;
}

/* Add the entries of the file fileName to the table. Return self, or nil
 * if the file cannot be read or has a syntax error. */
- readFromFile:(const char *)fileName
{
    NXStream *s = NXMapFile(fileName, NX_READONLY);
    id r;

    if (s == NULL)
        return nil;
    r = [self readFromStream:s];
    NXCloseMemory(s, NX_FREEBUFFER);
    return r;
}

/* Write all the entries to stream. */
- writeToStream:(NXStream *)stream
{
    NXHashState st = [self initState];
    const void *k;
    void *v;

    while ([self nextState:&st key:&k value:&v]) {
        write_string(stream, k);
        NXPrintf(stream, " = ");
        write_string(stream, v);
        NXPrintf(stream, ";\n");
    }
    return self;
}

/* Write all the entries to the file fileName. Return self, or nil if the
 * file cannot be written. */
- writeToFile:(const char *)fileName
{
    NXStream *s = NXOpenMemory(NULL, 0, NX_WRITEONLY);
    id r = self;

    if (s == NULL)
        return nil;
    [self writeToStream:s];
    NXFlush(s);
    if (NXSaveToFile(s, fileName) != 0)
        r = nil;
    NXCloseMemory(s, NX_FREEBUFFER);
    return r;
}

@end
