/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Formatted output and input on streams. NXVPrintf divides the format
 * into conversions. A conversion with a character that
 * NXRegisterPrintfProc registered calls that function with the next
 * argument. Each other conversion goes to vsnprintf with its own
 * argument. NXVScanf reads through a picolibc FILE whose get function
 * reads the stream.
 */
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <streams/streams.h>
#include <string.h>

/* A registered format character. */
struct proc {
    char c;
    NXPrintfProc *proc;
    void *data;
};
static struct proc procs[32];
static int nprocs;

/* Register proc for the format character c. procData goes to proc with
 * each item. */
void
NXRegisterPrintfProc(char c, NXPrintfProc *proc, void *procData)
{
    for (int i = 0; i < nprocs; i++)
        if (procs[i].c == c) {
            procs[i].proc = proc;
            procs[i].data = procData;
            return;
        }
    if (nprocs < (int)(sizeof procs / sizeof procs[0])) {
        procs[nprocs].c = c;
        procs[nprocs].proc = proc;
        procs[nprocs].data = procData;
        nprocs++;
    }
}

/* Return the registered function for c, or null. */
static struct proc *
find_proc(char c)
{
    for (int i = 0; i < nprocs; i++)
        if (procs[i].c == c)
            return &procs[i];
    return NULL;
}

/* Format one conversion spec (with its argument) and write it to s. */
#define EMIT(...)                                                   \
    do {                                                            \
        char small[256];                                            \
        int n = snprintf(small, sizeof small, __VA_ARGS__);         \
        if (n < (int)sizeof small) {                                \
            NXWrite(s, small, n);                                   \
        } else {                                                    \
            char big[n + 1];                                        \
            snprintf(big, sizeof big, __VA_ARGS__);                 \
            NXWrite(s, big, n);                                     \
        }                                                           \
    } while (0)

/* Write the arguments to s as format tells. */
void
NXVPrintf(NXStream *s, const char *format, va_list ap)
{
    va_list args;
    va_copy(args, ap);
    const char *f = format;
    while (*f) {
        if (*f != '%') {
            const char *e = strchr(f, '%');
            int n = e ? (int)(e - f) : (int)strlen(f);
            NXWrite(s, f, n);
            f += n;
            continue;
        }
        /* Copy the conversion spec: flags, width, precision, length and
         * the conversion character. */
        char spec[32];
        int k = 0;
        spec[k++] = *f++;
        while (*f && strchr("-+ #0'", *f) && k < 20)
            spec[k++] = *f++;
        int star[2] = { 0, 0 }, nstar = 0;
        if (*f == '*') {
            star[nstar++] = va_arg(args, int);
            spec[k++] = *f++;
        }
        while (*f >= '0' && *f <= '9' && k < 24)
            spec[k++] = *f++;
        if (*f == '.') {
            spec[k++] = *f++;
            if (*f == '*') {
                star[nstar++] = va_arg(args, int);
                spec[k++] = *f++;
            }
            while (*f >= '0' && *f <= '9' && k < 26)
                spec[k++] = *f++;
        }
        int len = 0; /* 1 = l, 2 = ll, 3 = h, 4 = hh, 5 = L, 6 = z, 7 = j, 8 = t */
        while (*f && strchr("hlLqjzt", *f) && k < 29) {
            char c = *f;
            if (c == 'l')
                len = len == 1 ? 2 : 1;
            else if (c == 'h')
                len = len == 3 ? 4 : 3;
            else if (c == 'L' || c == 'q')
                len = c == 'q' ? 2 : 5;
            else if (c == 'z')
                len = 6;
            else if (c == 'j')
                len = 7;
            else
                len = 8;
            spec[k++] = *f++;
        }
        char conv = *f;
        if (!conv)
            break;
        f++;
        spec[k++] = conv;
        spec[k] = '\0';
        struct proc *p = find_proc(conv);
        if (p) {
            p->proc(s, va_arg(args, void *), p->data);
            continue;
        }
#define EMIT_ARG(T)                                                     \
    do {                                                                \
        T v = va_arg(args, T);                                          \
        if (nstar == 2)                                                 \
            EMIT(spec, star[0], star[1], v);                            \
        else if (nstar == 1)                                            \
            EMIT(spec, star[0], v);                                     \
        else                                                            \
            EMIT(spec, v);                                              \
    } while (0)
        switch (conv) {
        case '%':
            NXWrite(s, "%", 1);
            break;
        case 'd':
        case 'i':
        case 'o':
        case 'u':
        case 'x':
        case 'X':
        case 'c':
            if (len == 2)
                EMIT_ARG(long long);
            else if (len == 1)
                EMIT_ARG(long);
            else if (len == 6)
                EMIT_ARG(size_t);
            else if (len == 7)
                EMIT_ARG(intmax_t);
            else if (len == 8)
                EMIT_ARG(ptrdiff_t);
            else
                EMIT_ARG(int);
            break;
        case 'e':
        case 'E':
        case 'f':
        case 'F':
        case 'g':
        case 'G':
        case 'a':
        case 'A':
            if (len == 5)
                EMIT_ARG(long double);
            else
                EMIT_ARG(double);
            break;
        case 's':
        case 'p':
            EMIT_ARG(void *);
            break;
        case 'n': {
            void *v = va_arg(args, void *);
            (void)v;
            break;
        }
        default:
            NXWrite(s, spec, k);
            break;
        }
#undef EMIT_ARG
    }
    va_end(args);
}

/* Write the arguments to s as format tells. */
void
NXPrintf(NXStream *s, const char *format, ...)
{
    va_list ap;
    va_start(ap, format);
    NXVPrintf(s, format, ap);
    va_end(ap);
}

/* A picolibc FILE that reads from a stream. */
struct stream_file {
    FILE file;
    NXStream *s;
};

/* Read one byte from the stream of the FILE. */
static int
stream_get(FILE *f)
{
    struct stream_file *sf = (struct stream_file *)f;
    int c = NXGetc(sf->s);
    return c < 0 ? EOF : c;
}

/* Read the values that format tells from s. Return the number of values
 * that were assigned, or EOF. */
int
NXVScanf(NXStream *s, const char *format, va_list ap)
{
    struct stream_file sf = { FDEV_SETUP_STREAM(NULL, stream_get, NULL, _FDEV_SETUP_READ), s };
    int r = vfscanf(&sf.file, format, ap);
    /* vfscanf keeps the byte that it read too far in the FILE. Give it
     * back to the stream. */
    if (sf.file.unget)
        NXUngetc(s);
    return r;
}

/* Read the values that format tells from s. */
int
NXScanf(NXStream *s, const char *format, ...)
{
    va_list ap;
    va_start(ap, format);
    int r = NXVScanf(s, format, ap);
    va_end(ap);
    return r;
}
