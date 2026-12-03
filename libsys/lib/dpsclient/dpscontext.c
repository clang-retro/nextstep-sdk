/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Contexts: the current context, the list of contexts, errors, text,
 * chains, tracing and the window server functions.
 *
 * This SDK has no connection to a window server. The functions that
 * make a window server context report dps_err_cantConnect.
 */
#include "dpsprivate.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PRIV(ctxt) ((_DPSPrivContext *)(ctxt))

static DPSContext current_context;
static DPSTextProc text_backstop;
static DPSErrorProc error_backstop = DPSDefaultErrorProc;

/* The list of contexts. */
static DPSContext *contexts;
static int n_contexts, max_contexts;

/* Makes ctxt the current context. */
void
DPSSetContext(DPSContext ctxt)
{
    current_context = ctxt;
}

/* Returns the current context, or NULL. */
DPSContext
DPSGetCurrentContext(void)
{
    return current_context;
}

/* Puts ctxt in the list of contexts. */
void
_DPSRegisterContext(DPSContext ctxt)
{
    if (n_contexts == max_contexts) {
        int n = max_contexts ? max_contexts * 2 : 8;
        DPSContext *p = realloc(contexts, n * sizeof(*p));
        if (!p)
            return;
        contexts = p;
        max_contexts = n;
    }
    contexts[n_contexts++] = ctxt;
}

/* Removes ctxt from the list of contexts. */
void
_DPSUnregisterContext(DPSContext ctxt)
{
    int i;
    for (i = 0; i < n_contexts; i++)
        if (contexts[i] == ctxt) {
            contexts[i] = contexts[--n_contexts];
            return;
        }
}

/* Calls fn for each context. */
void
_DPSForEachContext(void (*fn)(DPSContext ctxt, void *arg), void *arg)
{
    int i;
    for (i = n_contexts - 1; i >= 0; i--)
        fn(contexts[i], arg);
}

/* The default error procedure: it raises the error as an exception. */
void
DPSDefaultErrorProc(DPSContext ctxt, DPSErrorCode errorCode, long unsigned int arg1,
                    long unsigned int arg2)
{
    (void)arg2;
    NX_RAISE(errorCode, ctxt, (const void *)arg1);
}

/* Sets the text backstop procedure. */
void
DPSSetTextBackstop(DPSTextProc textProc)
{
    text_backstop = textProc;
}

/* Returns the text backstop procedure. */
DPSTextProc
DPSGetCurrentTextBackstop(void)
{
    return text_backstop;
}

/* Sets the error backstop procedure. */
void
DPSSetErrorBackstop(DPSErrorProc errorProc)
{
    error_backstop = errorProc;
}

/* Returns the error backstop procedure. */
DPSErrorProc
DPSGetCurrentErrorBackstop(void)
{
    return error_backstop;
}

/* Reports an error to the error procedure of ctxt, or to the backstop. */
void
_DPSError(DPSContext ctxt, DPSErrorCode code, unsigned long arg1, unsigned long arg2)
{
    DPSErrorProc proc = ctxt && ctxt->errorProc ? (DPSErrorProc)ctxt->errorProc : error_backstop;
    if (proc)
        proc(ctxt, code, arg1, arg2);
}

/* Gives text to the text procedure of ctxt, or to the backstop. */
void
_DPSText(DPSContext ctxt, const char *buf, unsigned long count)
{
    DPSTextProc proc = ctxt && ctxt->textProc ? (DPSTextProc)ctxt->textProc : text_backstop;
    if (proc)
        proc(ctxt, buf, count);
}

/* Writes formatted text to ctxt. */
void
DPSPrintf(DPSContext ctxt, const char *fmt, ...)
{
    va_list ap;
    if (!ctxt)
        return;
    va_start(ap, fmt);
    (*ctxt->procs->Printf)(ctxt, fmt, ap);
    va_end(ap);
}

/* Puts child and its chain on the chain of parent. */
int
DPSChainContext(DPSContext parent, DPSContext child)
{
    DPSContext last;
    if (!parent || !child || child->chainParent || child == parent)
        return -1;
    for (last = child; last->chainChild; last = last->chainChild)
        if (last->chainChild == parent)
            return -1;
    last->chainChild = parent->chainChild;
    if (parent->chainChild)
        parent->chainChild->chainParent = last;
    parent->chainChild = child;
    child->chainParent = parent;
    return 0;
}

/* Removes ctxt from its chain. */
void
DPSUnchainContext(DPSContext ctxt)
{
    DPSContext parent = ctxt->chainParent, child = ctxt->chainChild;
    if (parent)
        parent->chainChild = child;
    if (child)
        child->chainParent = parent;
    ctxt->chainParent = ctxt->chainChild = NULL;
}

/* Sets the synchronize flag of ctxt. Returns the old value. */
int
DPSSynchronizeContext(DPSContext ctxt, int flag)
{
    int old;
    if (!ctxt)
        return 0;
    old = PRIV(ctxt)->synchronize;
    PRIV(ctxt)->synchronize = flag != 0;
    return old;
}

/* Sets tracing for one context. Returns 0, or -1 if it cannot. */
static int
trace_one(DPSContext ctxt, int flag)
{
    _DPSPrivContext *p = PRIV(ctxt);
    static NXStream *err;
    if (flag && !p->trace) {
        if (!err)
            err = NXOpenFile(2, NX_WRITEONLY);
        if (!err)
            return -1;
        p->trace = DPSCreateStreamContext(err, 0, dps_ascii, dps_strings, NULL);
        if (!p->trace)
            return -1;
        if (DPSChainContext(ctxt, p->trace) < 0) {
            DPSDestroyContext(p->trace);
            p->trace = NULL;
            return -1;
        }
    } else if (!flag && p->trace) {
        DPSContext t = p->trace;
        p->trace = NULL;
        DPSUnchainContext(t);
        DPSDestroyContext(t);
    }
    return 0;
}

/* Collects the contexts that are not trace contexts. */
static void
collect(DPSContext ctxt, void *arg)
{
    DPSContext **pp = arg;
    *(*pp)++ = ctxt;
}

/* Returns 1 if ctxt is the trace context of a context. */
static int
is_trace(DPSContext ctxt)
{
    int i;
    for (i = 0; i < n_contexts; i++)
        if (PRIV(contexts[i])->trace == ctxt)
            return 1;
    return 0;
}

/* Copies the PostScript language of ctxt (or of all contexts) to stderr. */
int
DPSTraceContext(DPSContext ctxt, int flag)
{
    if (ctxt == DPS_ALLCONTEXTS) {
        int i, n = n_contexts, r = 0;
        DPSContext *list = malloc((n ? n : 1) * sizeof(*list)), *p = list;
        if (!list)
            return -1;
        _DPSForEachContext(collect, &p);
        for (i = 0; i < n; i++)
            if (!is_trace(list[i]) && trace_one(list[i], flag) < 0)
                r = -1;
        free(list);
        return r;
    }
    return ctxt ? trace_one(ctxt, flag) : -1;
}

/* Sets the trace events flag of one context. */
static void
trace_events_one(DPSContext ctxt, void *arg)
{
    PRIV(ctxt)->traceEvents = *(int *)arg;
}

/* Writes the events of ctxt (or of all contexts) to stderr. */
void
DPSTraceEvents(DPSContext ctxt, int flag)
{
    flag = flag != 0;
    if (ctxt == DPS_ALLCONTEXTS)
        _DPSForEachContext(trace_events_one, &flag);
    else if (ctxt)
        trace_events_one(ctxt, &flag);
}

/* Sets dead keys on or off for ctxt. */
void
DPSSetDeadKeysEnabled(DPSContext ctxt, int flag)
{
    if (ctxt && ctxt != DPS_ALLCONTEXTS)
        PRIV(ctxt)->deadKeys = flag != 0;
}

/* Sets the event filter of ctxt. Returns the old filter. */
DPSEventFilterFunc
DPSSetEventFunc(DPSContext ctxt, DPSEventFilterFunc func)
{
    DPSEventFilterFunc old;
    if (!ctxt || ctxt == DPS_ALLCONTEXTS)
        return NULL;
    old = PRIV(ctxt)->filter;
    PRIV(ctxt)->filter = func;
    return old;
}

/* Calls handler when ctxt completes its code. */
void
DPSAsynchronousWaitContext(DPSContext ctxt, DPSPingProc handler, void *userData)
{
    if (!ctxt)
        return;
    DPSWaitContext(ctxt);
    if (handler)
        handler(ctxt, userData);
}

/* Reports that there is no window server. */
static DPSContext
no_server(const char *hostName, DPSErrorProc errorProc)
{
    DPSErrorProc proc = errorProc ? errorProc : error_backstop;
    if (proc)
        proc(NULL, dps_err_cantConnect, (unsigned long)(hostName ? hostName : "localhost"), 0);
    return NULL;
}

/* Makes a window server context (not available in this SDK). */
DPSContext
DPSCreateContext(const char *hostName, const char *serverName, DPSTextProc textProc,
                 DPSErrorProc errorProc)
{
    (void)serverName;
    (void)textProc;
    return no_server(hostName, errorProc);
}

/* Makes a window server context (not available in this SDK). */
DPSContext
DPSCreateContextWithTimeoutFromZone(const char *hostName, const char *serverName,
                                    DPSTextProc textProc, DPSErrorProc errorProc, int timeout,
                                    NXZone *zone)
{
    (void)serverName;
    (void)textProc;
    (void)timeout;
    (void)zone;
    return no_server(hostName, errorProc);
}

/* Makes a window server context (not available in this SDK). */
DPSContext
DPSCreateNonsecureContext(const char *hostName, const char *serverName, DPSTextProc textProc,
                          DPSErrorProc errorProc, int timeout, NXZone *zone)
{
    (void)serverName;
    (void)textProc;
    (void)timeout;
    (void)zone;
    return no_server(hostName, errorProc);
}

/* A stream context has no interpreter to send a message to. */
int
DPSSendTaggedMsg(DPSContext ctxt, DPSTaggedMsg *msg)
{
    (void)ctxt;
    (void)msg;
    return -1;
}

/* A stream context has no interpreter to send a port to. */
int
DPSSendPort(DPSContext ctxt, port_t port, int sendAllRights)
{
    (void)ctxt;
    (void)port;
    (void)sendAllRights;
    return -1;
}

/* Sends an end of file: a stream context flushes its stream. */
void
DPSSendEOF(DPSContext ctxtArg)
{
    if (ctxtArg)
        DPSFlushContext(ctxtArg);
}

/* Event coalescing flag. */
static int tracking = 1;

/* Sets event coalescing on or off. Returns the old value. */
int
DPSSetTracking(int flag)
{
    int old = tracking;
    tracking = flag != 0;
    return old;
}

/* There is no wait cursor without a window server. */
void
DPSStartWaitCursorTimer(void)
{
}

/* Writes an interpreter error to fp. */
void
DPSPrintError(FILE *fp, const DPSBinObjSeqRec *error)
{
    char name[128], command[128];
    if (_DPSErrorNames((const unsigned char *)error, name, command, sizeof(name)) < 0)
        fprintf(fp, "%%%%[ Error: unknown ]%%%%\n");
    else
        fprintf(fp, "%%%%[ Error: %s; OffendingCommand: %s ]%%%%\n", name, command);
}

/* Writes an interpreter error to the stream st. */
void
DPSPrintErrorToStream(NXStream *st, const DPSBinObjSeqRec *error)
{
    char name[128], command[128];
    if (_DPSErrorNames((const unsigned char *)error, name, command, sizeof(name)) < 0)
        NXPrintf(st, "%%%%[ Error: unknown ]%%%%\n");
    else
        NXPrintf(st, "%%%%[ Error: %s; OffendingCommand: %s ]%%%%\n", name, command);
}
