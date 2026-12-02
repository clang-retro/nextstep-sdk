/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Memory streams. The buffer holds all of the data; buf_size is its
 * capacity and eof is the length of the data. offset is always 0.
 */
#include <errno.h>
#include <fcntl.h>
#include <stdlib.h>
#include <streams/streamsimpl.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

/* Make the data length at least the current position. */
static void
update_eof(NXStream *s)
{
    int pos = (int)(s->buf_ptr - s->buf_base);
    if ((s->flags & NX_WRITEFLAG) && pos > s->eof)
        s->eof = pos;
}

/* Make the buffer hold at least need bytes. */
static void
grow(NXStream *s, int need)
{
    if (need <= s->buf_size)
        return;
    if (s->flags & NX_USER_OWNS_BUF)
        NX_RAISE(NX_illegalWrite, s, 0);
    int n = s->buf_size ? s->buf_size : 1024;
    while (n < need)
        n *= 2;
    int pos = (int)(s->buf_ptr - s->buf_base);
    unsigned char *b = realloc(s->buf_base, n);
    if (!b)
        NX_RAISE(NX_streamVMError, s, (void *)(long)ENOMEM);
    s->buf_base = b;
    s->buf_ptr = b + pos;
    s->buf_size = n;
}

/* The buffer is full: make it larger. */
static int
memory_flush(NXStream *s)
{
    int pos = (int)(s->buf_ptr - s->buf_base);
    update_eof(s);
    if (s->buf_left <= 0)
        grow(s, s->buf_size + 1);
    s->buf_left = s->buf_size - pos;
    return 0;
}

/* There is no more data after the end of the buffer. */
static int
memory_fill(NXStream *s)
{
    int pos = (int)(s->buf_ptr - s->buf_base);
    s->buf_left = s->eof - pos > 0 ? s->eof - pos : 0;
    return s->buf_left;
}

/* Prepare the buffer for the other mode. */
static void
memory_change(NXStream *s)
{
    int pos = (int)(s->buf_ptr - s->buf_base);
    if (s->flags & NX_WRITEFLAG) {
        update_eof(s);
        s->buf_left = s->eof - pos;
    } else {
        s->buf_left = s->buf_size - pos;
    }
}

/* Go to position pos. A negative pos puts the data length in s->eof. */
static void
memory_seek(NXStream *s, long pos)
{
    update_eof(s);
    if (pos < 0)
        return;
    if (s->flags & NX_WRITEFLAG) {
        grow(s, (int)pos);
        s->buf_ptr = s->buf_base + pos;
        s->buf_left = s->buf_size - (int)pos;
    } else {
        if (pos > s->eof)
            pos = s->eof;
        s->buf_ptr = s->buf_base + pos;
        s->buf_left = s->eof - (int)pos;
    }
}

/* Release the stream, but not the buffer. */
static void
memory_destroy(NXStream *s)
{
    s->flags |= NX_USER_OWNS_BUF;
    NXStreamDestroy(s);
}

static const struct stream_functions memory_functions = {
    NXDefaultRead, NXDefaultWrite, memory_flush, memory_fill,
    memory_change, memory_seek,    memory_destroy,
};

/* Open a stream on memory. A read-only stream reads size bytes at addr
 * directly. A stream that can write gets its own buffer with a copy of
 * the data at addr (if addr is not null). */
NXStream *
NXOpenMemory(const char *addr, int size, int mode)
{
    NXStream *s = NXStreamCreate(mode, 0);
    s->flags = (s->flags & ~NX_NOBUF) | NX_CANSEEK;
    s->functions = &memory_functions;
    if (mode == NX_READONLY) {
        s->buf_base = (unsigned char *)addr;
        s->buf_size = s->eof = addr ? size : 0;
        s->flags |= NX_USER_OWNS_BUF;
    } else {
        int cap = size > 1024 ? size : 1024;
        s->buf_base = malloc(cap);
        if (!s->buf_base)
            NX_RAISE(NX_streamVMError, s, (void *)(long)ENOMEM);
        s->buf_size = cap;
        if (addr && size > 0) {
            memcpy(s->buf_base, addr, size);
            s->eof = size;
        }
    }
    s->buf_ptr = s->buf_base;
    s->buf_left = (s->flags & NX_WRITEFLAG) ? s->buf_size : s->eof;
    return s;
}

/* Open a memory stream with a copy of the file name. */
NXStream *
NXMapFile(const char *name, int mode)
{
    int fd = open(name, O_RDONLY);
    if (fd < 0)
        return NULL;
    struct stat st;
    if (fstat(fd, &st) < 0) {
        close(fd);
        return NULL;
    }
    int size = (int)st.st_size;
    char *data = malloc(size > 0 ? size : 1);
    int got = 0;
    while (data && got < size) {
        ssize_t n = read(fd, data + got, size - got);
        if (n <= 0)
            break;
        got += (int)n;
    }
    close(fd);
    if (!data)
        return NULL;
    NXStream *s;
    if (mode == NX_READONLY) {
        s = NXOpenMemory(data, got, NX_READONLY);
        /* The stream owns this copy, so NXCloseMemory can release it. */
        s->flags &= ~NX_USER_OWNS_BUF;
    } else {
        s = NXOpenMemory(data, got, mode);
        free(data);
    }
    return s;
}

/* Write the data of the memory stream s to the file name. Return 0 on
 * success and -1 on an error. */
int
NXSaveToFile(NXStream *s, const char *name)
{
    char *addr;
    int len, max;
    NXGetMemoryBuffer(s, &addr, &len, &max);
    int fd = open(name, O_WRONLY | O_CREAT | O_TRUNC, 0666);
    if (fd < 0)
        return -1;
    int done = 0;
    while (done < len) {
        ssize_t n = write(fd, addr + done, len - done);
        if (n <= 0) {
            close(fd);
            return -1;
        }
        done += (int)n;
    }
    return close(fd);
}

/* Give the buffer of the memory stream s, the length of its data and its
 * capacity. */
void
NXGetMemoryBuffer(NXStream *s, char **addr, int *len, int *maxlen)
{
    update_eof(s);
    *addr = (char *)s->buf_base;
    *len = s->eof;
    *maxlen = s->buf_size;
}

/* Close the memory stream s. NX_FREEBUFFER releases the buffer,
 * NX_TRUNCATEBUFFER makes it as small as the data, and NX_SAVEBUFFER
 * keeps it. */
void
NXCloseMemory(NXStream *s, int option)
{
    update_eof(s);
    int owned = !(s->flags & NX_USER_OWNS_BUF);
    if (owned && option == NX_FREEBUFFER)
        free(s->buf_base);
    else if (owned && option == NX_TRUNCATEBUFFER && s->eof > 0)
        s->buf_base = realloc(s->buf_base, s->eof);
    memory_destroy(s);
}
