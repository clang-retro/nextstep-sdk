/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Streams: buffered input and output on files and memory (NeXTSTEP
 * SDK). */
#ifndef STREAMS_H
#define STREAMS_H

#include <objc/error.h>
#include <stdarg.h>

struct stream_functions;

/* A stream. Use only pointers to streams. */
typedef struct _NXStream {
    unsigned int magic_number;
    unsigned char *buf_base;
    unsigned char *buf_ptr;
    int buf_size;
    int buf_left;
    long offset;
    int flags;
    int eof;
    const struct stream_functions *functions;
    void *info;
} NXStream;

/* The functions of a type of stream. */
struct stream_functions {
    int (*read_bytes)(NXStream *s, void *buf, int count);
    int (*write_bytes)(NXStream *s, const void *buf, int count);
    int (*flush_buffer)(NXStream *s);
    int (*fill_buffer)(NXStream *s);
    void (*change_buffer)(NXStream *s);
    void (*seek)(NXStream *s, long offset);
    void (*destroy)(NXStream *s);
};

#define NX_READONLY  1
#define NX_WRITEONLY 2
#define NX_READWRITE 4

#define NX_FROMSTART   0
#define NX_FROMCURRENT 1
#define NX_FROMEND     2

#define NX_READFLAG      1
#define NX_WRITEFLAG     (1 << 1)
#define NX_USER_OWNS_BUF (1 << 2)
#define NX_EOS           (1 << 3)
#define NX_NOBUF         (1 << 4)
#define NX_CANWRITE      (1 << 5)
#define NX_CANREAD       (1 << 6)
#define NX_CANSEEK       (1 << 7)

#ifdef __cplusplus
extern "C" {
#endif
int _NXStreamFillBuffer(NXStream *s);
int _NXStreamFlushBuffer(NXStream *s, unsigned char c);
int _NXStreamChangeBuffer(NXStream *s, unsigned char ch);
#ifdef __cplusplus
}
#endif

#define NXPutc(s, c)                                                                    \
    (((s)->flags & NX_WRITEFLAG)                                                        \
         ? (--((s)->buf_left) >= 0 ? (*(s)->buf_ptr++ = (unsigned char)(c))             \
                                   : (_NXStreamFlushBuffer((s), (unsigned char)(c)),    \
                                      (unsigned char)0))                                \
         : _NXStreamChangeBuffer((s), (unsigned char)(c)))

#define NXGetc(s)                                                                       \
    (((s)->flags & NX_READFLAG)                                                         \
         ? (--((s)->buf_left) >= 0 ? ((int)(*(s)->buf_ptr++)) : _NXStreamFillBuffer((s))) \
         : _NXStreamChangeBuffer((s), (unsigned char)0))

#define NXAtEOS(s) ((s)->flags & NX_EOS)

#define NXRead(s, buf, count)  ((*(s)->functions->read_bytes)((s), (buf), (count)))
#define NXWrite(s, buf, count) ((*(s)->functions->write_bytes)((s), (buf), (count)))

#define NX_FREEBUFFER     0
#define NX_TRUNCATEBUFFER 1
#define NX_SAVEBUFFER     2

typedef void NXPrintfProc(NXStream *stream, void *item, void *procData);

#define NX_STREAMERRBASE 2000

/* The exceptions of the stream functions. data1 is the stream and data2
 * is the system error number. */
typedef enum _NXStreamErrors {
    NX_illegalWrite = NX_STREAMERRBASE,
    NX_illegalRead,
    NX_illegalSeek,
    NX_illegalStream,
    NX_streamVMError
} NXStreamErrors;

#ifdef __cplusplus
extern "C" {
#endif
int NXFlush(NXStream *s);
void NXSeek(NXStream *s, long offset, int mode);
long NXTell(NXStream *s);
void NXPrintf(NXStream *s, const char *format, ...);
void NXVPrintf(NXStream *s, const char *format, va_list argList);
int NXScanf(NXStream *s, const char *format, ...);
int NXVScanf(NXStream *s, const char *format, va_list argList);
void NXUngetc(NXStream *s);
void NXClose(NXStream *s);
NXStream *NXOpenFile(int fd, int mode);
NXStream *NXOpenMemory(const char *addr, int size, int mode);
NXStream *NXMapFile(const char *name, int mode);
NXStream *NXGetStreamOnSection(const char *fileName, const char *segmentName,
                               const char *sectionName);
int NXSaveToFile(NXStream *s, const char *name);
void NXGetMemoryBuffer(NXStream *s, char **addr, int *len, int *maxlen);
void NXCloseMemory(NXStream *s, int option);
void NXRegisterPrintfProc(char formatChar, NXPrintfProc *proc, void *procData);
#ifdef __cplusplus
}
#endif

#endif /* STREAMS_H */
