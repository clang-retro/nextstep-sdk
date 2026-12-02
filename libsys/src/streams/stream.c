/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The common stream functions. A stream has a buffer. In read mode,
 * buf_left is the number of bytes that remain in the buffer. In write
 * mode, buf_left is the free space in the buffer. offset is the stream
 * position of buf_base. The functions of each stream type move data
 * between the buffer and the device.
 */
#include <errno.h>
#include <stdlib.h>
#include <streams/streamsimpl.h>
#include <string.h>

#define NX_STREAM_MAGIC 0xfeed1234u

/* Raise NX_illegalStream if s is not a valid stream. */
static void
check(NXStream *s)
{
    if (!s || s->magic_number != NX_STREAM_MAGIC)
        NX_RAISE(NX_illegalStream, s, 0);
}

/* Make a stream with mode NX_READONLY, NX_WRITEONLY or NX_READWRITE. If
 * createBuf is nonzero, allocate a buffer of NX_DEFAULTBUFSIZE bytes. */
NXStream *
NXStreamCreate(int mode, int createBuf)
{
    NXStream *s = calloc(1, sizeof *s);
    if (!s)
        NX_RAISE(NX_streamVMError, NULL, (void *)(long)ENOMEM);
    s->magic_number = NX_STREAM_MAGIC;
    switch (mode) {
    case NX_READONLY:
        s->flags = NX_READFLAG | NX_CANREAD;
        break;
    case NX_WRITEONLY:
        s->flags = NX_WRITEFLAG | NX_CANWRITE;
        break;
    default:
        s->flags = NX_READFLAG | NX_CANREAD | NX_CANWRITE;
        break;
    }
    if (createBuf) {
        s->buf_base = malloc(NX_DEFAULTBUFSIZE);
        if (!s->buf_base) {
            free(s);
            NX_RAISE(NX_streamVMError, NULL, (void *)(long)ENOMEM);
        }
        s->buf_size = NX_DEFAULTBUFSIZE;
    } else {
        s->flags |= NX_NOBUF;
    }
    s->buf_ptr = s->buf_base;
    s->buf_left = (s->flags & NX_WRITEFLAG) ? s->buf_size : 0;
    return s;
}

/* Make a stream in zone. The zone is not used: the stream comes from
 * malloc. */
NXStream *
NXStreamCreateFromZone(int mode, int createBuf, NXZone *zone)
{
    (void)zone;
    return NXStreamCreate(mode, createBuf);
}

/* Release the stream and the buffer that NXStreamCreate allocated. */
void
NXStreamDestroy(NXStream *s)
{
    check(s);
    if (!(s->flags & (NX_NOBUF | NX_USER_OWNS_BUF)))
        free(s->buf_base);
    s->magic_number = 0;
    free(s);
}

/* Change the stream from read mode to write mode, or from write mode to
 * read mode. */
void
NXChangeBuffer(NXStream *s)
{
    check(s);
    if (s->flags & NX_WRITEFLAG) {
        if (!(s->flags & NX_CANREAD))
            NX_RAISE(NX_illegalRead, s, 0);
    } else if (!(s->flags & NX_CANWRITE)) {
        NX_RAISE(NX_illegalWrite, s, 0);
    }
    s->functions->change_buffer(s);
    s->flags ^= NX_READFLAG | NX_WRITEFLAG;
}

/* Fill the empty buffer from the device. Return the number of bytes. */
int
NXFill(NXStream *s)
{
    int n = s->functions->fill_buffer(s);
    if (n < 0)
        NX_RAISE(NX_illegalRead, s, (void *)(long)errno);
    if (n == 0)
        s->flags |= NX_EOS;
    return n;
}

/* Called by NXGetc when the buffer is empty: fill it and return the next
 * byte, or -1 at the end of the stream. */
int
_NXStreamFillBuffer(NXStream *s)
{
    s->buf_left = 0;
    if (NXFill(s) <= 0) {
        s->buf_left = 0;
        return -1;
    }
    s->buf_left--;
    return *s->buf_ptr++;
}

/* Called by NXPutc when the buffer is full: write it to the device and
 * put c in the buffer. */
int
_NXStreamFlushBuffer(NXStream *s, unsigned char c)
{
    s->buf_left = 0;
    if (s->functions->flush_buffer(s) < 0)
        NX_RAISE(NX_illegalWrite, s, (void *)(long)errno);
    if (--s->buf_left < 0) {
        s->buf_left = 0;
        NX_RAISE(NX_illegalWrite, s, 0);
    }
    *s->buf_ptr++ = c;
    return c;
}

/* Called by NXPutc and NXGetc when the stream has the wrong mode: change
 * the mode and do the operation. */
int
_NXStreamChangeBuffer(NXStream *s, unsigned char ch)
{
    NXChangeBuffer(s);
    if (s->flags & NX_WRITEFLAG)
        return NXPutc(s, ch);
    return NXGetc(s);
}

/* Write the buffer to the device. Return the number of bytes. */
int
NXFlush(NXStream *s)
{
    check(s);
    if (!(s->flags & NX_WRITEFLAG))
        return 0;
    int n = (int)(s->buf_ptr - s->buf_base);
    if (s->functions->flush_buffer(s) < 0)
        NX_RAISE(NX_illegalWrite, s, (void *)(long)errno);
    return n;
}

/* Return the current position of the stream. */
long
NXTell(NXStream *s)
{
    check(s);
    return s->offset + (long)(s->buf_ptr - s->buf_base);
}

/* Set the current position of the stream. mode is NX_FROMSTART,
 * NX_FROMCURRENT or NX_FROMEND. */
void
NXSeek(NXStream *s, long off, int mode)
{
    check(s);
    if (!(s->flags & NX_CANSEEK))
        NX_RAISE(NX_illegalSeek, s, 0);
    long pos = off;
    if (mode == NX_FROMCURRENT) {
        pos += NXTell(s);
    } else if (mode == NX_FROMEND) {
        /* The device gives the end in s->eof when it gets a negative
         * position. */
        s->functions->seek(s, -1);
        pos += s->eof;
    }
    if (pos < 0)
        NX_RAISE(NX_illegalSeek, s, 0);
    s->flags &= ~NX_EOS;
    s->functions->seek(s, pos);
}

/* Put back the last byte that NXGetc read. */
void
NXUngetc(NXStream *s)
{
    check(s);
    if ((s->flags & NX_READFLAG) && s->buf_ptr > s->buf_base) {
        s->buf_ptr--;
        s->buf_left++;
        s->flags &= ~NX_EOS;
    }
}

/* Write the buffer (in write mode) and close the stream. */
void
NXClose(NXStream *s)
{
    check(s);
    if (s->flags & NX_WRITEFLAG)
        NXFlush(s);
    s->functions->destroy(s);
}

/* Read up to count bytes into buf. Return the number of bytes. */
int
NXDefaultRead(NXStream *s, void *buf, int count)
{
    unsigned char *p = buf;
    int done = 0;
    if (!(s->flags & NX_READFLAG))
        NXChangeBuffer(s);
    while (done < count) {
        if (s->buf_left <= 0) {
            s->buf_left = 0;
            if (NXFill(s) <= 0)
                break;
        }
        int n = s->buf_left < count - done ? s->buf_left : count - done;
        memcpy(p + done, s->buf_ptr, n);
        s->buf_ptr += n;
        s->buf_left -= n;
        done += n;
    }
    return done;
}

/* Write count bytes from buf. Return the number of bytes. */
int
NXDefaultWrite(NXStream *s, const void *buf, int count)
{
    const unsigned char *p = buf;
    int done = 0;
    if (!(s->flags & NX_WRITEFLAG))
        NXChangeBuffer(s);
    while (done < count) {
        if (s->buf_left <= 0) {
            s->buf_left = 0;
            if (s->functions->flush_buffer(s) < 0)
                NX_RAISE(NX_illegalWrite, s, (void *)(long)errno);
            if (s->buf_left <= 0)
                NX_RAISE(NX_illegalWrite, s, 0);
        }
        int n = s->buf_left < count - done ? s->buf_left : count - done;
        memcpy(s->buf_ptr, p + done, n);
        s->buf_ptr += n;
        s->buf_left -= n;
        done += n;
    }
    return done;
}
