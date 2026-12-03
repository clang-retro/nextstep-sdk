/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Binary object sequences: the wrap builder and the conversion to text.
 *
 * A wrap keeps three buffers: the top-level objects, the objects of
 * arrays and the characters of strings and names. While the wrap
 * builds the sequence, the value of an array object is an index in the
 * array buffer and the value of a string or name object is an index in
 * the character buffer. _DPSWrapEnd puts the buffers one after the
 * other and changes the indices to offsets from the first object.
 */
#include "dpsprivate.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Appends count bytes to b. Returns 0, or -1 if there is no memory. */
int
_DPSBufferAppend(_DPSBuffer *b, const void *data, unsigned int count)
{
    if (b->length + count > b->size) {
        unsigned int size = b->size ? b->size : 64;
        unsigned char *p;
        while (size < b->length + count)
            size *= 2;
        p = realloc(b->data, size);
        if (!p)
            return -1;
        b->data = p;
        b->size = size;
    }
    if (count)
        memcpy(b->data + b->length, data, count);
    b->length += count;
    return 0;
}

/* Releases the memory of b. */
void
_DPSBufferFree(_DPSBuffer *b)
{
    free(b->data);
    b->data = NULL;
    b->length = b->size = 0;
}

/* Appends a text string to b. */
static void
append_text(_DPSBuffer *b, const char *s)
{
    _DPSBufferAppend(b, s, strlen(s));
}

/* Starts a wrap for ctxt. Returns 0 if ctxt is NULL. */
int
_DPSWrapBegin(_DPSWrap *w, DPSContext ctxt)
{
    memset(w, 0, sizeof(*w));
    w->ctxt = ctxt;
    return ctxt != NULL;
}

/* Appends one object to the top-level objects of w. */
static void
put_object(_DPSWrap *w, int type, int length, long value)
{
    DPSBinObjRec o;
    o.attributedType = type;
    o.tag = 0;
    o.length = length;
    o.val.integerVal = value;
    if (_DPSBufferAppend(&w->top, &o, sizeof(o)) < 0)
        w->failed = 1;
    w->nTop++;
}

/* Adds an integer. */
void
_DPSWrapInt(_DPSWrap *w, int value)
{
    put_object(w, DPS_INT, 0, value);
}

/* Adds a real number. */
void
_DPSWrapReal(_DPSWrap *w, double value)
{
    DPSBinObjRec o;
    o.attributedType = DPS_REAL;
    o.tag = 0;
    o.length = 0;
    o.val.realVal = (float)value;
    if (_DPSBufferAppend(&w->top, &o, sizeof(o)) < 0)
        w->failed = 1;
    w->nTop++;
}

/* Adds a boolean. */
void
_DPSWrapBool(_DPSWrap *w, int value)
{
    put_object(w, DPS_BOOL, 0, value != 0);
}

/* Adds characters to the character buffer. Returns their index. */
static long
put_chars(_DPSWrap *w, const char *s, int length)
{
    long at = w->chars.length;
    if (_DPSBufferAppend(&w->chars, s, length) < 0)
        w->failed = 1;
    return at;
}

/* Adds an executable name. */
void
_DPSWrapName(_DPSWrap *w, const char *name)
{
    int n = strlen(name);
    put_object(w, DPS_NAME | DPS_EXEC, n, put_chars(w, name, n));
}

/* Adds a literal name. */
void
_DPSWrapLitName(_DPSWrap *w, const char *name)
{
    int n = name ? strlen(name) : 0;
    put_object(w, DPS_NAME, n, put_chars(w, name ? name : "", n));
}

/* Adds a string of length characters. */
void
_DPSWrapString(_DPSWrap *w, const char *s, int length)
{
    if (!s || length < 0)
        length = 0;
    put_object(w, DPS_STRING, length, put_chars(w, s ? s : "", length));
}

/* Adds a string that ends with a NUL character. */
void
_DPSWrapCString(_DPSWrap *w, const char *s)
{
    _DPSWrapString(w, s, s ? (int)strlen(s) : 0);
}

/* Adds a literal array of count real numbers. */
void
_DPSWrapFloatArray(_DPSWrap *w, const float *a, int count)
{
    long at = w->elems.length / sizeof(DPSBinObjRec);
    int i;
    if (!a || count < 0)
        count = 0;
    for (i = 0; i < count; i++) {
        DPSBinObjRec o;
        o.attributedType = DPS_REAL;
        o.tag = 0;
        o.length = 0;
        o.val.realVal = a[i];
        if (_DPSBufferAppend(&w->elems, &o, sizeof(o)) < 0)
            w->failed = 1;
    }
    put_object(w, DPS_ARRAY, count, at);
}

/* Adds a literal array of count integers. */
void
_DPSWrapIntArray(_DPSWrap *w, const int *a, int count)
{
    long at = w->elems.length / sizeof(DPSBinObjRec);
    int i;
    if (!a || count < 0)
        count = 0;
    for (i = 0; i < count; i++) {
        DPSBinObjRec o;
        o.attributedType = DPS_INT;
        o.tag = 0;
        o.length = 0;
        o.val.integerVal = a[i];
        if (_DPSBufferAppend(&w->elems, &o, sizeof(o)) < 0)
            w->failed = 1;
    }
    put_object(w, DPS_ARRAY, count, at);
}

/*
 * Moves the last count top-level objects into a new executable array,
 * and adds the array as a top-level object.
 */
void
_DPSWrapProc(_DPSWrap *w, int count)
{
    long at = w->elems.length / sizeof(DPSBinObjRec);
    unsigned int bytes = count * sizeof(DPSBinObjRec);
    if (count < 0 || (unsigned)count > w->nTop)
        count = 0, bytes = 0;
    if (_DPSBufferAppend(&w->elems, w->top.data + w->top.length - bytes, bytes) < 0)
        w->failed = 1;
    w->top.length -= bytes;
    w->nTop -= count;
    put_object(w, DPS_ARRAY | DPS_EXEC, count, at);
}

/*
 * Sets entry tag of the result table, and adds "tag printobject": the
 * interpreter sends the top of the operand stack as result tag.
 */
void
_DPSWrapResult(_DPSWrap *w, DPSResultsRec *results, int tag, DPSDefinedType type, int count,
               void *value)
{
    results[tag].type = type;
    results[tag].count = count;
    results[tag].value = value;
    _DPSWrapInt(w, tag);
    _DPSWrapName(w, "printobject");
}

/* Changes the indices of the objects in buf to offsets. */
static void
fix_offsets(unsigned char *buf, unsigned int n, unsigned long elemBase, unsigned long charBase)
{
    unsigned int i;
    for (i = 0; i < n; i++) {
        DPSBinObjRec *o = (DPSBinObjRec *)(buf + i * sizeof(DPSBinObjRec));
        int type = o->attributedType & 0x7f;
        if (type == DPS_ARRAY)
            o->val.arrayVal = elemBase + o->val.arrayVal * sizeof(DPSBinObjRec);
        else if (type == DPS_STRING || type == DPS_NAME)
            o->val.stringVal += charBase;
    }
}

/*
 * Completes the sequence, sends it to the context and waits for the
 * results. Releases the memory of the wrap.
 */
void
_DPSWrapEnd(_DPSWrap *w, DPSResultsRec *results, int nResults)
{
    DPSContext ctxt = w->ctxt;
    _DPSBuffer seq = {0, 0, 0};
    unsigned int nElems = w->elems.length / sizeof(DPSBinObjRec);
    unsigned long body = w->top.length + w->elems.length + w->chars.length;
    unsigned long elemBase = w->top.length, charBase = w->top.length + w->elems.length;

    if (w->failed) {
        _DPSError(ctxt, dps_err_outOfMemory, body, 0);
        goto done;
    }
    fix_offsets(w->top.data, w->nTop, elemBase, charBase);
    fix_offsets(w->elems.data, nElems, elemBase, charBase);
    if (w->nTop <= 255 && body + DPS_HEADER_SIZE <= 0xffff) {
        unsigned char h[4];
        unsigned short len = body + DPS_HEADER_SIZE;
        h[0] = DPS_DEF_TOKENTYPE;
        h[1] = w->nTop;
        memcpy(h + 2, &len, 2);
        _DPSBufferAppend(&seq, h, 4);
    } else {
        unsigned char h[8];
        unsigned short n = w->nTop;
        unsigned long len = body + DPS_EXT_HEADER_SIZE;
        h[0] = DPS_DEF_TOKENTYPE;
        h[1] = 0;
        memcpy(h + 2, &n, 2);
        memcpy(h + 4, &len, 4);
        _DPSBufferAppend(&seq, h, 8);
    }
    _DPSBufferAppend(&seq, w->top.data, w->top.length);
    _DPSBufferAppend(&seq, w->elems.data, w->elems.length);
    if (_DPSBufferAppend(&seq, w->chars.data, w->chars.length) < 0) {
        _DPSError(ctxt, dps_err_outOfMemory, body, 0);
        goto done;
    }
    if (nResults > 0) {
        DPSSetResultTable(ctxt, results, nResults);
    }
    DPSBinObjSeqWrite(ctxt, seq.data, seq.length);
    if (nResults > 0) {
        DPSAwaitReturnValues(ctxt);
        DPSSetResultTable(ctxt, NULL, 0);
    }
    if (((_DPSPrivContext *)ctxt)->synchronize)
        DPSWaitContext(ctxt);
done:
    _DPSBufferFree(&seq);
    _DPSBufferFree(&w->top);
    _DPSBufferFree(&w->elems);
    _DPSBufferFree(&w->chars);
}

/* The system names that this library knows, with their indices. */
static const struct {
    int index;
    const char *name;
} system_names[] = {
    {51, "def"},      {92, "inueofill"}, {93, "inufill"},  {120, "put"},       {176, "uappend"},
    {178, "ueofill"}, {179, "ufill"},    {183, "ustroke"}, {312, "inustroke"}, {364, "ustrokepath"},
};

/* Returns the system name of a system name index, or NULL. */
const char *
_DPSSystemName(int index)
{
    unsigned int i;
    for (i = 0; i < sizeof(system_names) / sizeof(system_names[0]); i++)
        if (system_names[i].index == index)
            return system_names[i].name;
    return NULL;
}

/* Reads a 16-bit value in the byte order of the sequence. */
static unsigned int
get16(const unsigned char *p, int big)
{
    return big ? (p[0] << 8) | p[1] : (p[1] << 8) | p[0];
}

/* Reads a 32-bit value in the byte order of the sequence. */
static unsigned long
get32(const unsigned char *p, int big)
{
    return big ? ((unsigned long)p[0] << 24) | ((unsigned long)p[1] << 16) | (p[2] << 8) | p[3]
               : ((unsigned long)p[3] << 24) | ((unsigned long)p[2] << 16) | (p[1] << 8) | p[0];
}

/* Returns the length of the sequence in its header, or 0. */
unsigned int
_DPSBinObjSeqLength(const unsigned char *buf, unsigned int count)
{
    int big;
    if (count < DPS_HEADER_SIZE || buf[0] < DPS_HI_IEEE || buf[0] > DPS_LO_NATIVE)
        return 0;
    big = buf[0] == DPS_HI_IEEE || buf[0] == DPS_HI_NATIVE;
    if (buf[1] != 0)
        return get16(buf + 2, big);
    if (count < DPS_EXT_HEADER_SIZE)
        return 0;
    return get32(buf + 4, big);
}

/* Appends a string to out, with escapes for the special characters. */
static void
append_string(_DPSBuffer *out, const unsigned char *s, unsigned int n)
{
    unsigned int i;
    _DPSBufferAppend(out, "(", 1);
    for (i = 0; i < n; i++) {
        char tmp[8];
        unsigned char c = s[i];
        if (c == '(' || c == ')' || c == '\\') {
            tmp[0] = '\\';
            tmp[1] = c;
            _DPSBufferAppend(out, tmp, 2);
        } else if (c == '\n') {
            _DPSBufferAppend(out, "\\n", 2);
        } else if (c < 32 || c >= 127) {
            snprintf(tmp, sizeof(tmp), "\\%03o", c);
            _DPSBufferAppend(out, tmp, 4);
        } else {
            _DPSBufferAppend(out, &c, 1);
        }
    }
    _DPSBufferAppend(out, ")", 1);
}

/* The state of one conversion. */
typedef struct {
    const unsigned char *objs; /* the first object */
    unsigned long size;        /* bytes from the first object to the end */
    int big;                   /* the sequence is big-endian */
    _DPSBuffer *out;
} conv_t;

/* Appends a real number to out. */
static void
append_real(_DPSBuffer *out, float f)
{
    char tmp[32];
    snprintf(tmp, sizeof(tmp), "%g", (double)f);
    if (!strpbrk(tmp, ".eEni"))
        strcat(tmp, ".0");
    append_text(out, tmp);
}

/* Converts the object at offset off. Returns -1 if it is not correct. */
static int
convert_object(conv_t *c, unsigned long off, int depth)
{
    const unsigned char *o;
    int type, exec;
    unsigned int len;
    unsigned long val;
    char tmp[32];

    if (off + 8 > c->size || depth > 32)
        return -1;
    o = c->objs + off;
    type = o[0] & 0x7f;
    exec = (o[0] & DPS_EXEC) != 0;
    len = get16(o + 2, c->big);
    val = get32(o + 4, c->big);
    switch (type) {
    case DPS_NULL:
        append_text(c->out, "null");
        break;
    case DPS_INT:
        snprintf(tmp, sizeof(tmp), "%ld", (long)val);
        append_text(c->out, tmp);
        break;
    case DPS_REAL: {
        union {
            unsigned long u;
            float f;
        } r;
        r.u = val;
        append_real(c->out, r.f);
        break;
    }
    case DPS_BOOL:
        append_text(c->out, val ? "true" : "false");
        break;
    case DPS_MARK:
        append_text(c->out, "mark");
        break;
    case DPS_NAME:
    case DPS_IMMEDIATE: {
        const char *prefix = type == DPS_IMMEDIATE ? "//" : exec ? "" : "/";
        append_text(c->out, prefix);
        if (len == 0 || len == DPSSYSNAME) {
            const char *name = DPSNameFromTypeAndIndex(len ? -1 : 0, (int)val);
            if (!name)
                return -1;
            append_text(c->out, name);
        } else {
            if (val + len > c->size)
                return -1;
            _DPSBufferAppend(c->out, c->objs + val, len);
        }
        break;
    }
    case DPS_STRING:
        if (val + len > c->size)
            return -1;
        append_string(c->out, c->objs + val, len);
        break;
    case DPS_ARRAY: {
        unsigned int i;
        append_text(c->out, exec ? "{" : "[");
        for (i = 0; i < len; i++) {
            append_text(c->out, " ");
            if (convert_object(c, val + i * 8, depth + 1) < 0)
                return -1;
        }
        append_text(c->out, exec ? " }" : " ]");
        break;
    }
    default:
        return -1;
    }
    return 0;
}

/*
 * Converts a complete binary object sequence to text and appends the
 * text to out. Returns 0, or -1 if the sequence is not correct.
 */
int
_DPSBinObjSeqToText(const unsigned char *buf, unsigned int count, _DPSBuffer *out)
{
    conv_t c;
    unsigned int n, hdr, i, total = _DPSBinObjSeqLength(buf, count);

    if (total == 0 || total > count)
        return -1;
    c.big = buf[0] == DPS_HI_IEEE || buf[0] == DPS_HI_NATIVE;
    if (buf[1] != 0) {
        n = buf[1];
        hdr = DPS_HEADER_SIZE;
    } else {
        n = get16(buf + 2, c.big);
        hdr = DPS_EXT_HEADER_SIZE;
    }
    c.objs = buf + hdr;
    c.size = total - hdr;
    c.out = out;
    for (i = 0; i < n; i++) {
        if (i)
            append_text(out, " ");
        if (convert_object(&c, i * 8, 0) < 0)
            return -1;
    }
    append_text(out, "\n");
    return 0;
}

/* Copies the text of one object to dst, without a leading slash. */
static int
object_text(conv_t *c, unsigned long off, char *dst, int size)
{
    _DPSBuffer t = {0, 0, 0};
    _DPSBuffer *old = c->out;
    int r;
    c->out = &t;
    r = convert_object(c, off, 0);
    c->out = old;
    if (r == 0) {
        const char *s = (const char *)t.data;
        int n = t.length;
        while (n > 0 && *s == '/')
            s++, n--;
        snprintf(dst, size, "%.*s", n, s);
    }
    _DPSBufferFree(&t);
    return r;
}

/*
 * Gets the error name and the command from an error sequence. The
 * sequence has one array: /Error, the name, the command and a boolean.
 */
int
_DPSErrorNames(const unsigned char *buf, char *name, char *command, int size)
{
    conv_t c;
    unsigned int total = _DPSBinObjSeqLength(buf, DPS_EXT_HEADER_SIZE);
    unsigned int hdr;
    const unsigned char *o;

    name[0] = command[0] = 0;
    if (total == 0)
        return -1;
    c.big = buf[0] == DPS_HI_IEEE || buf[0] == DPS_HI_NATIVE;
    hdr = buf[1] != 0 ? DPS_HEADER_SIZE : DPS_EXT_HEADER_SIZE;
    c.objs = buf + hdr;
    c.size = total - hdr;
    c.out = NULL;
    if (c.size < 8)
        return -1;
    o = c.objs;
    if ((o[0] & 0x7f) != DPS_ARRAY || get16(o + 2, c.big) < 3)
        return -1;
    if (object_text(&c, get32(o + 4, c.big) + 8, name, size) < 0 ||
        object_text(&c, get32(o + 4, c.big) + 16, command, size) < 0)
        return -1;
    return 0;
}
