/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * NeXT's additions to the C library: old string functions, malloc
 * information and the BSD form of sprintf.
 */
#include <malloc.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Copy at most n bytes of src to dst (the old name of strncpy). */
char *
strcpyn(char *dst, const char *src, int n)
{
    return strncpy(dst, src, n);
}

/* Compare at most n bytes of a and b (the old name of strncmp). */
int
strcmpn(const char *a, const char *b, int n)
{
    return strncmp(a, b, n);
}

/* Append at most n bytes of src to dst (the old name of strncat). */
char *
strcatn(char *dst, const char *src, int n)
{
    return strncat(dst, src, n);
}

/* Return the number of bytes that the allocated block ptr can hold. */
size_t
malloc_size(void *ptr)
{
    return ptr ? malloc_usable_size(ptr) : 0;
}

/* Return the size of the block that malloc gives for a request of size
 * bytes. */
size_t
malloc_good_size(size_t size)
{
    void *p = malloc(size ? size : 1);
    size_t n = malloc_size(p);
    free(p);
    return n ? n : size;
}

/* Release the allocated block ptr (the old name of free). */
void
vfree(void *ptr)
{
    free(ptr);
}

/* The function that malloc_error set. */
static void (*malloc_error_func)(int);

/* Set the function to call when the heap is damaged. Return the old
 * function. picolibc's malloc does not call it. */
void (*malloc_error(void (*func)(int)))(int)
{
    void (*old)(int) = malloc_error_func;
    malloc_error_func = func;
    return old;
}

/* Set the level of the heap checks. Return the old level. picolibc's
 * malloc has no levels, so the level is only kept. */
int
malloc_debug(int level)
{
    static int current;
    int old = current;
    current = level;
    return old;
}

/* Write statistics of the heap to the standard error. */
void
mstats(void)
{
    struct mallinfo mi = mallinfo();
    fprintf(stderr, "heap: %lu bytes from the system, %lu bytes in use, %lu bytes free\n",
            (unsigned long)mi.arena, (unsigned long)mi.uordblks, (unsigned long)mi.fordblks);
}

/* Write the formatted output to s and return s (the 4.2BSD form of
 * sprintf). */
char *
bsd_vsprintf(char *s, const char *fmt, va_list ap)
{
    vsprintf(s, fmt, ap);
    return s;
}

/* Write the formatted output to s and return s (the 4.2BSD form of
 * sprintf). */
char *
bsd_sprintf(char *s, const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    vsprintf(s, fmt, ap);
    va_end(ap);
    return s;
}

/* Put the path of the controlling terminal in s (or in a static buffer if
 * s is null) and return it. */
char *
ctermid(char *s)
{
    static char buf[16];
    if (!s)
        s = buf;
    strcpy(s, "/dev/tty");
    return s;
}
