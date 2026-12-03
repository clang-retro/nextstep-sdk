/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Private interface of the Display PostScript client library.
 *
 * A wrap builds one binary object sequence with a _DPSWrap, and sends
 * it to the context with the BinObjSeqWrite procedure. Names in the
 * sequence are strings (not user name indices).
 */
#ifndef _DPSPRIVATE_H_
#define _DPSPRIVATE_H_

#include <dpsclient/dpsNeXT.h>
#include <dpsclient/dpsclient.h>

/* A context and its private members. */
typedef struct _DPSPrivContext {
    DPSContextRec pub;
    NXStream *stream;          /* the output of a stream context */
    int synchronize;           /* wait after each wrap */
    int deadKeys;              /* dead keys are enabled */
    int traceEvents;           /* write the events to the standard error */
    DPSContext trace;          /* the trace context on the chain, or NULL */
    DPSEventFilterFunc filter; /* the event filter */
    unsigned char *pending;    /* an incomplete binary object sequence */
    unsigned int pendingLength, pendingSize;
} _DPSPrivContext;

/* A growing buffer of bytes. */
typedef struct {
    unsigned char *data;
    unsigned int length, size;
} _DPSBuffer;

/* A binary object sequence that a wrap builds. */
typedef struct {
    DPSContext ctxt;
    _DPSBuffer top;   /* the top-level objects, 8 bytes each */
    _DPSBuffer elems; /* the objects of the arrays, 8 bytes each */
    _DPSBuffer chars; /* the characters of strings and names */
    unsigned int nTop;
    int failed;
} _DPSWrap;

/* Wrap functions (dpsbos.c). */
int _DPSWrapBegin(_DPSWrap *w, DPSContext ctxt);
void _DPSWrapInt(_DPSWrap *w, int value);
void _DPSWrapReal(_DPSWrap *w, double value);
void _DPSWrapBool(_DPSWrap *w, int value);
void _DPSWrapName(_DPSWrap *w, const char *name);
void _DPSWrapLitName(_DPSWrap *w, const char *name);
void _DPSWrapString(_DPSWrap *w, const char *s, int length);
void _DPSWrapCString(_DPSWrap *w, const char *s);
void _DPSWrapFloatArray(_DPSWrap *w, const float *a, int count);
void _DPSWrapIntArray(_DPSWrap *w, const int *a, int count);
void _DPSWrapProc(_DPSWrap *w, int count);
void _DPSWrapResult(_DPSWrap *w, DPSResultsRec *results, int tag, DPSDefinedType type, int count,
                    void *value);
void _DPSWrapEnd(_DPSWrap *w, DPSResultsRec *results, int nResults);

/* Buffer functions (dpsbos.c). */
int _DPSBufferAppend(_DPSBuffer *b, const void *data, unsigned int count);
void _DPSBufferFree(_DPSBuffer *b);

/*
 * Converts a complete binary object sequence to text and appends the
 * text to out. Returns 0, or -1 if the sequence is not correct.
 */
int _DPSBinObjSeqToText(const unsigned char *buf, unsigned int count, _DPSBuffer *out);

/* Returns the length of the sequence in its header, or 0. */
unsigned int _DPSBinObjSeqLength(const unsigned char *buf, unsigned int count);

/* Gets the error name and the command of an error sequence. */
int _DPSErrorNames(const unsigned char *buf, char *name, char *command, int size);

/* Returns the system name of a system name index, or NULL. */
const char *_DPSSystemName(int index);

/* Reports an error to the error procedure of ctxt, or to the backstop. */
void _DPSError(DPSContext ctxt, DPSErrorCode code, unsigned long arg1, unsigned long arg2);

/* Gives the text to the text procedure of ctxt, or to the backstop. */
void _DPSText(DPSContext ctxt, const char *buf, unsigned long count);

/* Puts a context in the list of contexts, and removes it (dpscontext.c). */
void _DPSRegisterContext(DPSContext ctxt);
void _DPSUnregisterContext(DPSContext ctxt);

/* Calls fn for each context. */
void _DPSForEachContext(void (*fn)(DPSContext ctxt, void *arg), void *arg);

/* Returns the time in seconds (dpsevent.c). */
double _DPSNow(void);

#endif /* _DPSPRIVATE_H_ */
