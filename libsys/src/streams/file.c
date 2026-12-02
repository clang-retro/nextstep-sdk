/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * File streams: a stream on an open file descriptor.
 */
#include <errno.h>
#include <streams/streamsimpl.h>
#include <sys/stat.h>
#include <unistd.h>

/* Return the descriptor of a file stream. */
static int
fd_of(NXStream *s)
{
    return (int)(long)s->info;
}

/* Write the buffer to the file. */
static int
file_flush(NXStream *s)
{
    unsigned char *p = s->buf_base;
    int n = (int)(s->buf_ptr - s->buf_base);
    while (n > 0) {
        ssize_t w = write(fd_of(s), p, n);
        if (w < 0) {
            if (errno == EINTR)
                continue;
            return -1;
        }
        p += w;
        n -= (int)w;
    }
    s->offset += (long)(s->buf_ptr - s->buf_base);
    s->buf_ptr = s->buf_base;
    s->buf_left = s->buf_size;
    return 0;
}

/* Read the next block of the file into the buffer. */
static int
file_fill(NXStream *s)
{
    s->offset += (long)(s->buf_ptr - s->buf_base);
    s->buf_ptr = s->buf_base;
    ssize_t n;
    do
        n = read(fd_of(s), s->buf_base, s->buf_size);
    while (n < 0 && errno == EINTR);
    s->buf_left = n > 0 ? (int)n : 0;
    return (int)n;
}

/* Prepare the buffer for the other mode. */
static void
file_change(NXStream *s)
{
    if (s->flags & NX_WRITEFLAG) {
        /* Write mode to read mode: write the buffer. */
        if (file_flush(s) < 0)
            NX_RAISE(NX_illegalWrite, s, (void *)(long)errno);
        s->buf_left = 0;
    } else {
        /* Read mode to write mode: go back to the read position. */
        long pos = NXTell(s);
        if (s->flags & NX_CANSEEK)
            lseek(fd_of(s), pos, SEEK_SET);
        s->offset = pos;
        s->buf_ptr = s->buf_base;
        s->buf_left = s->buf_size;
    }
}

/* Go to position pos. A negative pos puts the file size in s->eof. */
static void
file_seek(NXStream *s, long pos)
{
    if (pos < 0) {
        struct stat st;
        if (s->flags & NX_WRITEFLAG)
            file_flush(s);
        s->eof = fstat(fd_of(s), &st) == 0 ? (int)st.st_size : 0;
        return;
    }
    if (s->flags & NX_WRITEFLAG) {
        if (file_flush(s) < 0)
            NX_RAISE(NX_illegalWrite, s, (void *)(long)errno);
    }
    if (lseek(fd_of(s), pos, SEEK_SET) < 0)
        NX_RAISE(NX_illegalSeek, s, (void *)(long)errno);
    s->offset = pos;
    s->buf_ptr = s->buf_base;
    s->buf_left = (s->flags & NX_WRITEFLAG) ? s->buf_size : 0;
}

/* Release the stream. The descriptor stays open. */
static void
file_destroy(NXStream *s)
{
    NXStreamDestroy(s);
}

static const struct stream_functions file_functions = {
    NXDefaultRead, NXDefaultWrite, file_flush, file_fill, file_change, file_seek, file_destroy,
};

/* Open a stream on the open file fd with mode NX_READONLY, NX_WRITEONLY
 * or NX_READWRITE. NXClose does not close fd. */
NXStream *
NXOpenFile(int fd, int mode)
{
    NXStream *s = NXStreamCreate(mode, 1);
    s->functions = &file_functions;
    s->info = (void *)(long)fd;
    off_t pos = lseek(fd, 0, SEEK_CUR);
    if (pos >= 0) {
        s->flags |= NX_CANSEEK;
        s->offset = (long)pos;
    }
    return s;
}
