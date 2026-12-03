/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Stream contexts. A stream context writes its PostScript language to
 * an NXStream. In the dps_ascii encoding, the context changes binary
 * object sequences, typed object arrays and number strings to text. In
 * the other encodings, it writes binary object sequences unchanged.
 *
 * A sequence can arrive in more than one part: the header and the
 * top-level objects from BinObjSeqWrite, then the arrays and the
 * strings from WriteTypedObjectArray and WriteStringChars. The context
 * keeps the parts until it has the full length from the header.
 *
 * A stream context has no interpreter, so it cannot get results.
 * AwaitReturnValues sets each result to zero (an empty string for a
 * string result).
 */
#include "dpsprivate.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PRIV(ctxt) ((_DPSPrivContext *)(ctxt))

/* Writes count bytes to the stream of ctxt. */
static void
put_bytes(DPSContext ctxt, const void *buf, unsigned int count)
{
    NXStream *st = PRIV(ctxt)->stream;
    if (st && count)
        NXWrite(st, buf, count);
}

/* Writes a complete sequence in the encoding of ctxt. */
static void
put_sequence(DPSContext ctxt, const unsigned char *buf, unsigned int count)
{
    if (ctxt->programEncoding == dps_binObjSeq) {
        put_bytes(ctxt, buf, count);
    } else {
        _DPSBuffer text = {0, 0, 0};
        if (_DPSBinObjSeqToText(buf, count, &text) < 0)
            _DPSError(ctxt, dps_err_resultTypeCheck, (unsigned long)buf, count);
        else
            put_bytes(ctxt, text.data, text.length);
        _DPSBufferFree(&text);
    }
}

/* Adds bytes to the pending sequence and writes it when it is complete. */
static void
add_pending(DPSContext ctxt, const void *buf, unsigned int count)
{
    _DPSPrivContext *p = PRIV(ctxt);
    _DPSBuffer b = {p->pending, p->pendingLength, p->pendingSize};
    unsigned int total;

    if (_DPSBufferAppend(&b, buf, count) < 0) {
        _DPSError(ctxt, dps_err_outOfMemory, count, 0);
        return;
    }
    p->pending = b.data;
    p->pendingLength = b.length;
    p->pendingSize = b.size;
    total = _DPSBinObjSeqLength(p->pending, p->pendingLength);
    if (total && p->pendingLength >= total) {
        unsigned int extra = p->pendingLength - total;
        p->pendingLength = 0;
        put_sequence(ctxt, p->pending, total);
        if (extra)
            put_bytes(ctxt, p->pending + total, extra);
    }
}

/* Sends the call to the next context on the chain. */
#define CHAIN(ctxt, call)                                                                          \
    do {                                                                                           \
        DPSContext child_ = (ctxt)->chainChild;                                                    \
        if (child_)                                                                                \
            child_->procs->call;                                                                   \
    } while (0)

/* Writes the start of a binary object sequence. */
static void
s_binObjSeqWrite(DPSContext ctxt, const void *buf, unsigned int count)
{
    add_pending(ctxt, buf, count);
    CHAIN(ctxt, BinObjSeqWrite(child_, buf, count));
}

/* Writes the elements of an array of a sequence. */
static void
s_writeTypedObjectArray(DPSContext ctxt, DPSDefinedType type, const void *array,
                        unsigned int length)
{
    unsigned int i;
    for (i = 0; i < length; i++) {
        DPSBinObjRec o;
        double v = 0;
        int isReal = 0;
        switch (type) {
        case dps_tBoolean:
            v = ((const int *)array)[i] != 0;
            break;
        case dps_tChar:
            v = ((const signed char *)array)[i];
            break;
        case dps_tUChar:
            v = ((const unsigned char *)array)[i];
            break;
        case dps_tFloat:
            v = ((const float *)array)[i];
            isReal = 1;
            break;
        case dps_tDouble:
            v = ((const double *)array)[i];
            isReal = 1;
            break;
        case dps_tShort:
            v = ((const short *)array)[i];
            break;
        case dps_tUShort:
            v = ((const unsigned short *)array)[i];
            break;
        case dps_tInt:
            v = ((const int *)array)[i];
            break;
        case dps_tUInt:
            v = ((const unsigned int *)array)[i];
            break;
        case dps_tLong:
            v = ((const long *)array)[i];
            break;
        case dps_tULong:
            v = ((const unsigned long *)array)[i];
            break;
        }
        o.tag = 0;
        o.length = 0;
        if (type == dps_tBoolean) {
            o.attributedType = DPS_BOOL;
            o.val.booleanVal = (long)v;
        } else if (isReal) {
            o.attributedType = DPS_REAL;
            o.val.realVal = (float)v;
        } else {
            o.attributedType = DPS_INT;
            o.val.integerVal = (long)v;
        }
        if (PRIV(ctxt)->pendingLength) {
            add_pending(ctxt, &o, sizeof(o));
        } else {
            _DPSBuffer t = {0, 0, 0};
            unsigned char seq[4 + sizeof(o)];
            unsigned short len = sizeof(seq);
            seq[0] = DPS_DEF_TOKENTYPE;
            seq[1] = 1;
            memcpy(seq + 2, &len, 2);
            memcpy(seq + 4, &o, sizeof(o));
            if (_DPSBinObjSeqToText(seq, sizeof(seq), &t) == 0 && t.length) {
                t.data[t.length - 1] = ' ';
                put_bytes(ctxt, t.data, t.length);
            }
            _DPSBufferFree(&t);
        }
    }
    CHAIN(ctxt, WriteTypedObjectArray(child_, type, array, length));
}

/* Writes the characters of a string of a sequence. */
static void
s_writeStringChars(DPSContext ctxt, const char *buf, unsigned int count)
{
    if (PRIV(ctxt)->pendingLength)
        add_pending(ctxt, buf, count);
    else
        put_bytes(ctxt, buf, count);
    CHAIN(ctxt, WriteStringChars(child_, buf, count));
}

/* Writes data without a change. */
static void
s_writeData(DPSContext ctxt, const void *buf, unsigned int count)
{
    if (PRIV(ctxt)->pendingLength)
        add_pending(ctxt, buf, count);
    else
        put_bytes(ctxt, buf, count);
    CHAIN(ctxt, WriteData(child_, buf, count));
}

/* Writes PostScript language in one of the three encodings. */
static void
s_writePostScript(DPSContext ctxt, const void *buf, unsigned int count)
{
    const unsigned char *b = buf;
    if (PRIV(ctxt)->pendingLength || (count > 0 && b[0] >= DPS_HI_IEEE && b[0] <= DPS_LO_NATIVE))
        add_pending(ctxt, buf, count);
    else
        put_bytes(ctxt, buf, count);
    CHAIN(ctxt, WritePostScript(child_, buf, count));
}

/* Flushes the stream. */
static void
s_flushContext(DPSContext ctxt)
{
    if (PRIV(ctxt)->stream)
        NXFlush(PRIV(ctxt)->stream);
    CHAIN(ctxt, FlushContext(child_));
}

/* Discards an incomplete sequence. */
static void
s_resetContext(DPSContext ctxt)
{
    PRIV(ctxt)->pendingLength = 0;
    CHAIN(ctxt, ResetContext(child_));
}

/* A stream context has no name map to update. */
static void
s_updateNameMap(DPSContext ctxt)
{
    CHAIN(ctxt, UpdateNameMap(child_));
}

/* Sets each result of the result table to zero. */
static void
s_awaitReturnValues(DPSContext ctxt)
{
    unsigned int i;
    s_flushContext(ctxt);
    for (i = 0; i < ctxt->resultTableLength; i++) {
        DPSResultsRec *r = &ctxt->resultTable[i];
        unsigned int size = 0;
        int n = r->count < 0 ? 1 : r->count;
        if (!r->value)
            continue;
        switch (r->type) {
        case dps_tChar:
        case dps_tUChar:
            if (r->count != 0)
                r->value[0] = 0;
            continue;
        case dps_tBoolean:
            size = sizeof(int);
            break;
        case dps_tFloat:
            size = sizeof(float);
            break;
        case dps_tDouble:
            size = sizeof(double);
            break;
        case dps_tShort:
        case dps_tUShort:
            size = sizeof(short);
            break;
        case dps_tInt:
        case dps_tUInt:
            size = sizeof(int);
            break;
        case dps_tLong:
        case dps_tULong:
            size = sizeof(long);
            break;
        }
        memset(r->value, 0, size * n);
    }
}

/* A stream context cannot be interrupted. */
static void
s_interrupt(DPSContext ctxt)
{
    (void)ctxt;
}

/* Flushes, removes the context from its chain and releases it. */
static void
s_destroyContext(DPSContext ctxt)
{
    _DPSPrivContext *p = PRIV(ctxt);
    s_flushContext(ctxt);
    if (p->trace) {
        DPSContext t = p->trace;
        p->trace = NULL;
        DPSUnchainContext(t);
        DPSDestroyContext(t);
    }
    DPSUnchainContext(ctxt);
    _DPSUnregisterContext(ctxt);
    if (DPSGetCurrentContext() == ctxt)
        DPSSetContext(NULL);
    free(p->pending);
    free(p);
}

/* A stream context completes its code immediately. */
static void
s_waitContext(DPSContext ctxt)
{
    s_flushContext(ctxt);
}

/* Writes formatted text. */
static void
s_printf(DPSContext ctxt, const char *fmt, va_list argList)
{
    char small[256];
    char *buf = small;
    va_list copy;
    int n;

    va_copy(copy, argList);
    n = vsnprintf(small, sizeof(small), fmt, copy);
    va_end(copy);
    if (n < 0)
        return;
    if ((unsigned)n >= sizeof(small)) {
        buf = malloc(n + 1);
        if (!buf) {
            _DPSError(ctxt, dps_err_outOfMemory, n + 1, 0);
            return;
        }
        vsnprintf(buf, n + 1, fmt, argList);
    }
    DPSWritePostScript(ctxt, buf, n);
    if (buf != small)
        free(buf);
}

/*
 * Writes an encoded number string: in text, a hexadecimal string with
 * the header byte 149, the representation, the count and the numbers.
 */
static void
s_writeNumString(DPSContext ctxt, DPSDefinedType type, const void *array, unsigned int count,
                 int scale)
{
    _DPSBuffer b = {0, 0, 0};
    unsigned char hdr[4];
    unsigned short n = count;
    unsigned int i, size;
    int rep;
    static const char hex[] = "0123456789abcdef";
#if DPS_DEF_TOKENTYPE == DPS_HI_IEEE
    int low = 0;
#else
    int low = 128;
#endif

    switch (type) {
    case dps_tFloat:
    case dps_tDouble:
        rep = 48;
        size = 4;
        break;
    case dps_tShort:
    case dps_tUShort:
    case dps_tChar:
    case dps_tUChar:
    case dps_tBoolean:
        rep = 32 + scale;
        size = 2;
        break;
    default:
        rep = scale;
        size = 4;
        break;
    }
    hdr[0] = 149;
    hdr[1] = rep + low;
    memcpy(hdr + 2, &n, 2);
    _DPSBufferAppend(&b, hdr, 4);
    for (i = 0; i < count; i++) {
        float f;
        short s;
        long l;
        double v = 0;
        switch (type) {
        case dps_tBoolean:
            v = ((const int *)array)[i] != 0;
            break;
        case dps_tChar:
            v = ((const signed char *)array)[i];
            break;
        case dps_tUChar:
            v = ((const unsigned char *)array)[i];
            break;
        case dps_tFloat:
            v = ((const float *)array)[i];
            break;
        case dps_tDouble:
            v = ((const double *)array)[i];
            break;
        case dps_tShort:
            v = ((const short *)array)[i];
            break;
        case dps_tUShort:
            v = ((const unsigned short *)array)[i];
            break;
        case dps_tInt:
            v = ((const int *)array)[i];
            break;
        case dps_tUInt:
            v = ((const unsigned int *)array)[i];
            break;
        case dps_tLong:
            v = ((const long *)array)[i];
            break;
        case dps_tULong:
            v = ((const unsigned long *)array)[i];
            break;
        }
        if (rep == 48) {
            f = (float)v;
            _DPSBufferAppend(&b, &f, 4);
        } else if (size == 2) {
            s = (short)v;
            _DPSBufferAppend(&b, &s, 2);
        } else {
            l = (long)v;
            _DPSBufferAppend(&b, &l, 4);
        }
    }
    if (ctxt->programEncoding == dps_binObjSeq) {
        if (PRIV(ctxt)->pendingLength)
            add_pending(ctxt, b.data, b.length);
        else
            put_bytes(ctxt, b.data, b.length);
    } else {
        char *t = malloc(b.length * 2 + 3);
        if (t) {
            t[0] = '<';
            for (i = 0; i < b.length; i++) {
                t[1 + 2 * i] = hex[b.data[i] >> 4];
                t[2 + 2 * i] = hex[b.data[i] & 15];
            }
            t[1 + 2 * b.length] = '>';
            t[2 + 2 * b.length] = ' ';
            put_bytes(ctxt, t, b.length * 2 + 3);
            free(t);
        }
    }
    CHAIN(ctxt, WriteNumString(child_, type, array, count, scale));
    _DPSBufferFree(&b);
}

/* The procedures of a stream context. */
static const DPSProcsRec stream_procs = {
    s_binObjSeqWrite, s_writeTypedObjectArray, s_writeStringChars,
    s_writeData,      s_writePostScript,       s_flushContext,
    s_resetContext,   s_updateNameMap,         s_awaitReturnValues,
    s_interrupt,      s_destroyContext,        s_waitContext,
    s_printf,         s_writeNumString,
};

/* Releases a space. A stream context has its own space. */
static void
destroy_space(DPSSpace space)
{
    (void)space;
}

static const DPSSpaceProcsRec space_procs = {destroy_space};
static DPSSpaceRec stream_space = {0, &space_procs};

/*
 * Makes a context that writes its PostScript language to the stream
 * st. The dps_encodedTokens encoding gives text.
 */
DPSContext
DPSCreateStreamContext(NXStream *st, int debugging, DPSProgramEncoding progEnc,
                       DPSNameEncoding nameEnc, DPSErrorProc errorProc)
{
    _DPSPrivContext *p = calloc(1, sizeof(*p));
    (void)debugging;
    if (!p) {
        _DPSError(NULL, dps_err_outOfMemory, sizeof(*p), 0);
        return NULL;
    }
    p->stream = st;
    p->pub.space = &stream_space;
    p->pub.programEncoding = progEnc == dps_binObjSeq ? dps_binObjSeq : dps_ascii;
    p->pub.nameEncoding = nameEnc;
    p->pub.procs = &stream_procs;
    p->pub.errorProc = (void (*)())errorProc;
    p->pub.type = dps_stream;
    _DPSRegisterContext(&p->pub);
    return &p->pub;
}
