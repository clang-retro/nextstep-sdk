/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Typed streams. A typed stream writes typed values and objects to an
 * NXStream and reads them again. The format is the "typedstream" format:
 *
 *   header: the streamer version (one byte, 4), the signature (a length
 *           and the characters "typedstream" for big-endian data or
 *           "streamtyped" for little-endian data), the system version
 *           (an integer).
 *   integer: one signed byte from -110 to 127, or 0x81 and 2 bytes, or
 *           0x82 and 4 bytes.
 *   real:   an integer if the value has no fraction, else 0x83 and the
 *           4 or 8 bytes of the float or the double.
 *   tags:   0x84 a new item, 0x85 nil, 0x86 the end of an object.
 *   reference: the integer index - 110 of an item that is already in
 *           the stream. Shared strings have one table. Objects, classes
 *           and C strings have a second table.
 *
 * Each call of NXWriteTypes writes its type string as a shared string,
 * then the values. A new object is 0x84, its class, the data that its
 * write: method writes, and 0x86. A new class is 0x84, its name (a shared
 * string), its version and its superclass.
 */
#include <objc/Object.h>
#include <objc/error.h>
#include <objc/typedstream.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAG_INT2 0x81
#define TAG_INT4 0x82
#define TAG_REAL 0x83
#define TAG_NEW 0x84
#define TAG_NIL 0x85
#define TAG_END 0x86
#define REF_BASE (-110)

#define STREAMER_VERSION 4

/* A table of pointers in insertion order, with a hash index from a
 * pointer to its position. */
struct ptable {
    const void **items;
    unsigned int count, max;
    int *slots; /* position + 1, or 0 for an empty slot */
    unsigned int nslots;
};

struct _NXTypedStream {
    NXStream *phys;
    int mode;               /* NX_READONLY or NX_WRITEONLY */
    int closePhys;          /* close phys in NXCloseTypedStream */
    int bigEndian;          /* the byte order of the data */
    int sysVersion;         /* the system version of the stream */
    int noOutput;           /* the first pass of NXWriteRootObject */
    int inRoot;             /* in NXWriteRootObject */
    NXZone *zone;           /* the zone of objects that are read */
    struct ptable strs;     /* shared strings */
    struct ptable objs;     /* objects, classes and C strings */
    struct ptable written;  /* objects written in the first root pass */
    struct ptable versions; /* read: pairs of class name and version */
    NXAtom fileName;        /* the file of NXOpenTypedStreamForFile (output) */
};

/* Raise the error code for stream s. */
static void __attribute__((noreturn))
ts_error(NXTypedStream *s, int code, const char *msg)
{
    NX_RAISE(code, s, msg);
}

/* Return the hash slot of p in a table of n slots. */
static unsigned int
ptr_hash(const void *p, unsigned int n)
{
    unsigned long v = (unsigned long)p;

    return (unsigned int)((v >> 2) ^ (v >> 11)) & (n - 1);
}

/* Rebuild the hash index of t for its first count items. */
static void
pt_rehash(struct ptable *t)
{
    unsigned int i;

    memset(t->slots, 0, t->nslots * sizeof(int));
    for (i = 0; i < t->count; i++) {
        unsigned int h = ptr_hash(t->items[i], t->nslots);

        while (t->slots[h])
            h = (h + 1) & (t->nslots - 1);
        t->slots[h] = (int)i + 1;
    }
}

/* Return the position of p in t, or -1. */
static int
pt_find(struct ptable *t, const void *p)
{
    unsigned int h;

    if (t->nslots == 0)
        return -1;
    for (h = ptr_hash(p, t->nslots); t->slots[h]; h = (h + 1) & (t->nslots - 1))
        if (t->items[t->slots[h] - 1] == p)
            return t->slots[h] - 1;
    return -1;
}

/* Add p at the end of t and return its position. */
static int
pt_add(NXTypedStream *s, struct ptable *t, const void *p)
{
    if (t->count == t->max) {
        unsigned int m = t->max ? 2 * t->max : 32;
        const void **items = realloc(t->items, m * sizeof(*items));

        if (items == NULL)
            ts_error(s, TYPEDSTREAM_INTERNAL_ERROR, "no memory");
        t->items = items;
        t->max = m;
    }
    t->items[t->count++] = p;
    if (2 * t->count > t->nslots) {
        unsigned int n = t->nslots ? 2 * t->nslots : 64;
        int *slots = realloc(t->slots, n * sizeof(int));

        if (slots == NULL)
            ts_error(s, TYPEDSTREAM_INTERNAL_ERROR, "no memory");
        t->slots = slots;
        t->nslots = n;
        pt_rehash(t);
    } else {
        unsigned int h = ptr_hash(p, t->nslots);

        while (t->slots[h])
            h = (h + 1) & (t->nslots - 1);
        t->slots[h] = (int)t->count;
    }
    return (int)t->count - 1;
}

/* Remove all items after the first count items of t. */
static void
pt_truncate(struct ptable *t, unsigned int count)
{
    if (count < t->count) {
        t->count = count;
        pt_rehash(t);
    }
}

/* Release the memory of t. */
static void
pt_free(struct ptable *t)
{
    free(t->items);
    free(t->slots);
    memset(t, 0, sizeof(*t));
}

/* Return 1 if this processor stores the most significant byte first. */
static int
host_big_endian(void)
{
    const unsigned short one = 1;

    return *(const unsigned char *)&one == 0;
}

/* ---- Output ---- */

/* Write the byte c. */
static void
put_byte(NXTypedStream *s, int c)
{
    if (!s->noOutput)
        NXPutc(s->phys, c);
}

/* Write the n bytes at p in the byte order of the stream. p is in the
 * byte order of this processor. */
static void
put_bytes_ordered(NXTypedStream *s, const void *p, int n)
{
    const unsigned char *b = p;
    int i;

    if (s->bigEndian == host_big_endian())
        for (i = 0; i < n; i++)
            put_byte(s, b[i]);
    else
        for (i = n - 1; i >= 0; i--)
            put_byte(s, b[i]);
}

/* Write the integer v. */
static void
put_int(NXTypedStream *s, long v)
{
    if (v >= REF_BASE && v <= 127) {
        put_byte(s, (int)(v & 0xff));
    } else if (v >= -32768 && v <= 32767) {
        short h = (short)v;

        put_byte(s, TAG_INT2);
        put_bytes_ordered(s, &h, 2);
    } else {
        int w = (int)v;

        put_byte(s, TAG_INT4);
        put_bytes_ordered(s, &w, 4);
    }
}

/* Write the shared string str (NULL is nil). */
static void
put_shared_string(NXTypedStream *s, const char *str)
{
    NXAtom a;
    int i;

    if (str == NULL) {
        put_byte(s, TAG_NIL);
        return;
    }
    a = NXUniqueString(str);
    i = pt_find(&s->strs, a);
    if (i >= 0) {
        put_int(s, i + REF_BASE);
        return;
    }
    pt_add(s, &s->strs, a);
    put_byte(s, TAG_NEW);
    put_int(s, (long)strlen(a));
    for (; *a; a++)
        put_byte(s, (unsigned char)*a);
}

/* Write the C string str. Equal strings share one item. */
static void
put_c_string(NXTypedStream *s, const char *str)
{
    NXAtom a;
    int i;

    if (str == NULL) {
        put_byte(s, TAG_NIL);
        return;
    }
    a = NXUniqueString(str);
    i = pt_find(&s->objs, a);
    if (i >= 0) {
        put_int(s, i + REF_BASE);
        return;
    }
    pt_add(s, &s->objs, a);
    put_byte(s, TAG_NEW);
    put_shared_string(s, a);
}

/* Write the class cls and its superclasses. */
static void
put_class(NXTypedStream *s, Class cls)
{
    int i;

    if (cls == Nil) {
        put_byte(s, TAG_NIL);
        return;
    }
    i = pt_find(&s->objs, cls);
    if (i >= 0) {
        put_int(s, i + REF_BASE);
        return;
    }
    pt_add(s, &s->objs, cls);
    put_byte(s, TAG_NEW);
    put_shared_string(s, cls->name);
    put_int(s, cls->version);
    put_class(s, cls->super_class);
}

/* Write the object obj: a reference if it is already in the stream. */
static void
put_object(NXTypedStream *s, id obj)
{
    int i;

    if (obj == nil) {
        put_byte(s, TAG_NIL);
        return;
    }
    i = pt_find(&s->objs, obj);
    if (i >= 0) {
        put_int(s, i + REF_BASE);
        return;
    }
    if (s->noOutput && pt_find(&s->written, obj) < 0)
        pt_add(s, &s->written, obj);
    pt_add(s, &s->objs, obj);
    put_byte(s, TAG_NEW);
    put_class(s, [obj class]);
    [obj write:s];
    put_byte(s, TAG_END);
}

/* ---- Input ---- */

/* Read one byte. Raise an error at the end of the stream. */
static int
get_byte(NXTypedStream *s)
{
    int c = NXGetc(s->phys);

    if (c == -1 || NXAtEOS(s->phys))
        ts_error(s, TYPEDSTREAM_FILE_INCONSISTENCY, "unexpected end of stream");
    return c & 0xff;
}

/* Read n bytes into p in the byte order of this processor. */
static void
get_bytes_ordered(NXTypedStream *s, void *p, int n)
{
    unsigned char *b = p;
    int i;

    if (s->bigEndian == host_big_endian())
        for (i = 0; i < n; i++)
            b[i] = (unsigned char)get_byte(s);
    else
        for (i = n - 1; i >= 0; i--)
            b[i] = (unsigned char)get_byte(s);
}

/* Read the rest of an integer whose first byte is c. */
static long
get_int_after(NXTypedStream *s, int c)
{
    if (c == TAG_INT2) {
        short h;

        get_bytes_ordered(s, &h, 2);
        return h;
    }
    if (c == TAG_INT4) {
        int w;

        get_bytes_ordered(s, &w, 4);
        return w;
    }
    if (c >= 0x80 && c < 0x92)
        ts_error(s, TYPEDSTREAM_FILE_INCONSISTENCY, "integer expected");
    return (signed char)c;
}

/* Read an integer. */
static long
get_int(NXTypedStream *s)
{
    return get_int_after(s, get_byte(s));
}

/* Return item i of the table t after the reference whose first byte is
 * c. */
static const void *
get_ref(NXTypedStream *s, struct ptable *t, int c)
{
    long i = get_int_after(s, c) - REF_BASE;

    if (i < 0 || (unsigned long)i >= t->count)
        ts_error(s, TYPEDSTREAM_FILE_INCONSISTENCY, "bad reference");
    return t->items[i];
}

/* Read a shared string. Return a unique string, or NULL for nil. */
static NXAtom
get_shared_string(NXTypedStream *s)
{
    int c = get_byte(s);
    long n, i;
    char *buf;
    NXAtom a;

    if (c == TAG_NIL)
        return NULL;
    if (c != TAG_NEW)
        return get_ref(s, &s->strs, c);
    n = get_int(s);
    if (n < 0)
        ts_error(s, TYPEDSTREAM_FILE_INCONSISTENCY, "bad string length");
    buf = malloc((size_t)n + 1);
    if (buf == NULL)
        ts_error(s, TYPEDSTREAM_INTERNAL_ERROR, "no memory");
    for (i = 0; i < n; i++)
        buf[i] = (char)get_byte(s);
    a = NXUniqueStringWithLength(buf, (int)n);
    free(buf);
    pt_add(s, &s->strs, a);
    return a;
}

/* Read a C string. Return a unique string, or NULL for nil. */
static NXAtom
get_c_string(NXTypedStream *s)
{
    int c = get_byte(s);
    int i;
    NXAtom a;

    if (c == TAG_NIL)
        return NULL;
    if (c != TAG_NEW)
        return get_ref(s, &s->objs, c);
    i = pt_add(s, &s->objs, NULL);
    a = get_shared_string(s);
    s->objs.items[i] = a;
    return a;
}

/* Read a class and its superclasses. Record the version of each class. */
static Class
get_class(NXTypedStream *s)
{
    int c = get_byte(s);
    int i;
    NXAtom name;
    long version;
    Class cls;

    if (c == TAG_NIL)
        return Nil;
    if (c != TAG_NEW)
        return (Class)get_ref(s, &s->objs, c);
    i = pt_add(s, &s->objs, NULL);
    name = get_shared_string(s);
    version = get_int(s);
    if (name == NULL)
        ts_error(s, TYPEDSTREAM_FILE_INCONSISTENCY, "class without a name");
    if (pt_find(&s->versions, name) < 0) {
        pt_add(s, &s->versions, name);
        pt_add(s, &s->versions, (const void *)version);
    }
    cls = objc_getClass(name);
    if (cls == Nil)
        ts_error(s, TYPEDSTREAM_CLASS_ERROR, name);
    s->objs.items[i] = cls;
    (void)get_class(s);
    return cls;
}

/* Read an object. */
static id
get_object(NXTypedStream *s)
{
    int c = get_byte(s);
    int i;
    Class cls;
    id obj, repl;

    if (c == TAG_NIL)
        return nil;
    if (c != TAG_NEW)
        return (id)get_ref(s, &s->objs, c);
    i = pt_add(s, &s->objs, NULL);
    cls = get_class(s);
    obj = class_createInstanceFromZone(cls, 0, s->zone);
    if (obj == nil)
        ts_error(s, TYPEDSTREAM_INTERNAL_ERROR, "no memory");
    s->objs.items[i] = obj;
    obj = [obj read:s];
    if (get_byte(s) != TAG_END)
        ts_error(s, TYPEDSTREAM_FILE_INCONSISTENCY, "end of object expected");
    obj = [obj awake];
    repl = [obj finishUnarchiving];
    if (repl != nil)
        obj = repl;
    s->objs.items[i] = obj;
    return obj;
}

/* ---- Types ---- */

/* Return the address after the type at t. */
static const char *
skip_type(NXTypedStream *s, const char *t)
{
    int depth;

    while (*t == 'r' || *t == 'n' || *t == 'N' || *t == 'o' || *t == 'O' || *t == 'R' || *t == 'V')
        t++;
    switch (*t) {
    case '[':
        t++;
        while (*t >= '0' && *t <= '9')
            t++;
        t = skip_type(s, t);
        if (*t != ']')
            ts_error(s, TYPEDSTREAM_TYPE_DESCRIPTOR_ERROR, "bad array type");
        return t + 1;
    case '{':
    case '(':
        depth = 0;
        do {
            if (*t == '{' || *t == '(')
                depth++;
            else if (*t == '}' || *t == ')')
                depth--;
            else if (*t == 0)
                ts_error(s, TYPEDSTREAM_TYPE_DESCRIPTOR_ERROR, "bad structure type");
            t++;
        } while (depth);
        return t;
    case '^':
        return skip_type(s, t + 1);
    case 0:
        ts_error(s, TYPEDSTREAM_TYPE_DESCRIPTOR_ERROR, "type expected");
    default:
        return t + 1;
    }
}

/* Get the size and the alignment of the type at t. */
static void
type_layout(NXTypedStream *s, const char *t, unsigned int *size, unsigned int *align)
{
    unsigned int n, es, ea, off, max;

    while (*t == 'r' || *t == 'n' || *t == 'N' || *t == 'o' || *t == 'O' || *t == 'R' || *t == 'V')
        t++;
    switch (*t) {
    case 'c':
    case 'C':
        *size = 1;
        *align = __alignof__(char);
        return;
    case 's':
    case 'S':
        *size = sizeof(short);
        *align = __alignof__(short);
        return;
    case 'i':
    case 'I':
        *size = sizeof(int);
        *align = __alignof__(int);
        return;
    case 'l':
    case 'L':
        *size = sizeof(long);
        *align = __alignof__(long);
        return;
    case 'f':
        *size = sizeof(float);
        *align = __alignof__(float);
        return;
    case 'd':
        *size = sizeof(double);
        *align = __alignof__(double);
        return;
    case '@':
    case '#':
    case ':':
    case '*':
    case '%':
    case '^':
    case '!':
        *size = sizeof(void *);
        *align = __alignof__(void *);
        return;
    case '[':
        n = (unsigned int)strtoul(t + 1, NULL, 10);
        t++;
        while (*t >= '0' && *t <= '9')
            t++;
        type_layout(s, t, &es, &ea);
        *size = n * es;
        *align = ea;
        return;
    case '{':
        while (*t && *t != '=' && *t != '}')
            t++;
        if (*t == '=')
            t++;
        off = 0;
        max = 1;
        while (*t && *t != '}') {
            type_layout(s, t, &es, &ea);
            off = (off + ea - 1) / ea * ea + es;
            if (ea > max)
                max = ea;
            t = skip_type(s, t);
        }
        *size = (off + max - 1) / max * max;
        *align = max;
        return;
    default:
        ts_error(s, TYPEDSTREAM_TYPE_DESCRIPTOR_ERROR, "unknown type");
    }
}

/* Write the value of type t at p. Return the address after the type. */
static const char *
put_value(NXTypedStream *s, const char *t, const void *p)
{
    unsigned int n, i, es, ea, off;
    const char *et;

    while (*t == 'r' || *t == 'n' || *t == 'N' || *t == 'o' || *t == 'O' || *t == 'R' || *t == 'V')
        t++;
    switch (*t) {
    case 'c':
    case 'C':
        put_byte(s, *(const unsigned char *)p);
        break;
    case 's':
        put_int(s, *(const short *)p);
        break;
    case 'S':
        put_int(s, *(const unsigned short *)p);
        break;
    case 'i':
    case 'I':
        put_int(s, *(const int *)p);
        break;
    case 'l':
    case 'L':
        put_int(s, (int)*(const long *)p);
        break;
    case 'f': {
        float v = *(const float *)p;

        if (v >= -2147483647.0f && v <= 2147483647.0f && v == (float)(int)v) {
            put_int(s, (int)v);
        } else {
            put_byte(s, TAG_REAL);
            put_bytes_ordered(s, &v, sizeof(v));
        }
        break;
    }
    case 'd': {
        double v = *(const double *)p;

        if (v >= -2147483647.0 && v <= 2147483647.0 && v == (double)(int)v) {
            put_int(s, (int)v);
        } else {
            put_byte(s, TAG_REAL);
            put_bytes_ordered(s, &v, sizeof(v));
        }
        break;
    }
    case '*':
    case '%':
        put_c_string(s, *(const char *const *)p);
        break;
    case ':': {
        SEL sel = *(const SEL *)p;

        put_shared_string(s, sel ? sel_getName(sel) : NULL);
        break;
    }
    case '#':
        put_class(s, *(const Class *)p);
        break;
    case '@':
        put_object(s, *(const id *)p);
        break;
    case '!':
        break;
    case '[':
        n = (unsigned int)strtoul(t + 1, NULL, 10);
        et = t + 1;
        while (*et >= '0' && *et <= '9')
            et++;
        type_layout(s, et, &es, &ea);
        if (*et == 'c' || *et == 'C')
            for (i = 0; i < n; i++)
                put_byte(s, ((const unsigned char *)p)[i]);
        else
            for (i = 0; i < n; i++)
                put_value(s, et, (const char *)p + i * es);
        break;
    case '{':
        et = t;
        while (*et && *et != '=' && *et != '}')
            et++;
        if (*et == '=')
            et++;
        off = 0;
        while (*et && *et != '}') {
            type_layout(s, et, &es, &ea);
            off = (off + ea - 1) / ea * ea;
            et = put_value(s, et, (const char *)p + off);
            off += es;
        }
        break;
    default:
        ts_error(s, TYPEDSTREAM_TYPE_DESCRIPTOR_ERROR, "type cannot be archived");
    }
    return skip_type(s, t);
}

/* Read a value of type t into p. Return the address after the type. */
static const char *
get_value(NXTypedStream *s, const char *t, void *p)
{
    unsigned int n, i, es, ea, off;
    const char *et;
    int c;

    while (*t == 'r' || *t == 'n' || *t == 'N' || *t == 'o' || *t == 'O' || *t == 'R' || *t == 'V')
        t++;
    switch (*t) {
    case 'c':
    case 'C':
        *(unsigned char *)p = (unsigned char)get_byte(s);
        break;
    case 's':
    case 'S':
        *(short *)p = (short)get_int(s);
        break;
    case 'i':
    case 'I':
        *(int *)p = (int)get_int(s);
        break;
    case 'l':
    case 'L':
        *(long *)p = get_int(s);
        break;
    case 'f':
        c = get_byte(s);
        if (c == TAG_REAL) {
            float v;

            get_bytes_ordered(s, &v, sizeof(v));
            *(float *)p = v;
        } else {
            *(float *)p = (float)get_int_after(s, c);
        }
        break;
    case 'd':
        c = get_byte(s);
        if (c == TAG_REAL) {
            double v;

            get_bytes_ordered(s, &v, sizeof(v));
            *(double *)p = v;
        } else {
            *(double *)p = (double)get_int_after(s, c);
        }
        break;
    case '*': {
        NXAtom a = get_c_string(s);

        *(char **)p = a ? NXCopyStringBufferFromZone(a, s->zone) : NULL;
        break;
    }
    case '%':
        *(NXAtom *)p = get_c_string(s);
        break;
    case ':': {
        NXAtom a = get_shared_string(s);

        *(SEL *)p = a ? sel_getUid(a) : (SEL)0;
        break;
    }
    case '#':
        *(Class *)p = get_class(s);
        break;
    case '@':
        *(id *)p = get_object(s);
        break;
    case '!':
        break;
    case '[':
        n = (unsigned int)strtoul(t + 1, NULL, 10);
        et = t + 1;
        while (*et >= '0' && *et <= '9')
            et++;
        type_layout(s, et, &es, &ea);
        if (*et == 'c' || *et == 'C')
            for (i = 0; i < n; i++)
                ((unsigned char *)p)[i] = (unsigned char)get_byte(s);
        else
            for (i = 0; i < n; i++)
                get_value(s, et, (char *)p + i * es);
        break;
    case '{':
        et = t;
        while (*et && *et != '=' && *et != '}')
            et++;
        if (*et == '=')
            et++;
        off = 0;
        while (*et && *et != '}') {
            type_layout(s, et, &es, &ea);
            off = (off + ea - 1) / ea * ea;
            et = get_value(s, et, (char *)p + off);
            off += es;
        }
        break;
    default:
        ts_error(s, TYPEDSTREAM_TYPE_DESCRIPTOR_ERROR, "type cannot be archived");
    }
    return skip_type(s, t);
}

/* Check that s is open for mode. */
static void
check_mode(NXTypedStream *s, int mode)
{
    if (s == NULL || s->mode != mode)
        NX_RAISE(TYPEDSTREAM_CALLER_ERROR, s, "wrong stream mode");
}

/* Write the type string type, then check the type string on input. */
static void
put_type_string(NXTypedStream *s, const char *type)
{
    put_shared_string(s, type);
}

/* Read a type string and compare it with type. */
static void
check_type_string(NXTypedStream *s, const char *type)
{
    NXAtom got = get_shared_string(s);

    if (got == NULL || strcmp(got, type) != 0)
        ts_error(s, TYPEDSTREAM_TYPE_DESCRIPTOR_ERROR, got ? got : "nil");
}

/* ---- Public functions ---- */

/* Open a typed stream on physical. mode is NX_READONLY or NX_WRITEONLY.
 * On input, return NULL if the stream does not start with a typed stream
 * header. */
NXTypedStream *
NXOpenTypedStream(NXStream *physical, int mode)
{
    NXTypedStream *s;

    if (physical == NULL || (mode != NX_READONLY && mode != NX_WRITEONLY))
        return NULL;
    s = calloc(1, sizeof(*s));
    if (s == NULL)
        return NULL;
    s->phys = physical;
    s->mode = mode;
    s->zone = NXDefaultMallocZone();
    if (mode == NX_WRITEONLY) {
        static const char sig_be[] = "typedstream", sig_le[] = "streamtyped";
        const char *sig;

        s->bigEndian = host_big_endian();
        s->sysVersion = NXSYSTEMVERSION;
        sig = s->bigEndian ? sig_be : sig_le;
        put_byte(s, STREAMER_VERSION);
        put_int(s, 11);
        for (; *sig; sig++)
            put_byte(s, *sig);
        put_int(s, s->sysVersion);
    } else {
        char sig[12];
        int c, i, n;

        c = NXGetc(physical);
        n = NXGetc(physical);
        if (c < 3 || c > STREAMER_VERSION || n != 11) {
            free(s);
            return NULL;
        }
        for (i = 0; i < 11; i++) {
            c = NXGetc(physical);
            if (c == -1) {
                free(s);
                return NULL;
            }
            sig[i] = (char)c;
        }
        sig[11] = 0;
        if (strcmp(sig, "typedstream") == 0)
            s->bigEndian = 1;
        else if (strcmp(sig, "streamtyped") == 0)
            s->bigEndian = 0;
        else {
            free(s);
            return NULL;
        }
        s->sysVersion = (int)get_int(s);
    }
    return s;
}

/* Open the file fileName as a typed stream. NXCloseTypedStream closes the
 * file. Return NULL if the file cannot be opened. */
NXTypedStream *
NXOpenTypedStreamForFile(const char *fileName, int mode)
{
    NXStream *phys;
    NXTypedStream *s;

    if (mode == NX_READONLY)
        phys = NXMapFile(fileName, NX_READONLY);
    else if (mode == NX_WRITEONLY)
        phys = NXOpenMemory(NULL, 0, NX_WRITEONLY);
    else
        return NULL;
    if (phys == NULL)
        return NULL;
    s = NXOpenTypedStream(phys, mode);
    if (s == NULL) {
        NXCloseMemory(phys, NX_FREEBUFFER);
        return NULL;
    }
    s->closePhys = 1;
    if (mode == NX_WRITEONLY)
        s->fileName = NXUniqueString(fileName);
    return s;
}

/* Set the zone for the objects that s reads. */
void
NXSetTypedStreamZone(NXTypedStream *stream, NXZone *zone)
{
    stream->zone = zone ? zone : NXDefaultMallocZone();
}

/* Return the zone for the objects that stream reads. */
NXZone *
NXGetTypedStreamZone(NXTypedStream *stream)
{
    return stream->zone;
}

/* Return YES if no more data follows in stream. */
BOOL
NXEndOfTypedStream(NXTypedStream *stream)
{
    int c;

    check_mode(stream, NX_READONLY);
    c = NXGetc(stream->phys);
    if (c == -1 || NXAtEOS(stream->phys))
        return YES;
    NXUngetc(stream->phys);
    return NO;
}

/* Flush the physical stream of stream. */
void
NXFlushTypedStream(NXTypedStream *stream)
{
    if (stream->mode == NX_WRITEONLY)
        NXFlush(stream->phys);
}

/* Flush and release stream. Close the physical stream only if
 * NXOpenTypedStreamForFile opened it. */
void
NXCloseTypedStream(NXTypedStream *stream)
{
    if (stream == NULL)
        return;
    NXFlushTypedStream(stream);
    if (stream->closePhys) {
        if (stream->fileName)
            (void)NXSaveToFile(stream->phys, stream->fileName);
        NXCloseMemory(stream->phys, NX_FREEBUFFER);
    }
    pt_free(&stream->strs);
    pt_free(&stream->objs);
    pt_free(&stream->written);
    pt_free(&stream->versions);
    free(stream);
}

/* Write the value of type type at data. */
void
NXWriteType(NXTypedStream *stream, const char *type, const void *data)
{
    check_mode(stream, NX_WRITEONLY);
    put_type_string(stream, type);
    if (*put_value(stream, type, data) != 0)
        ts_error(stream, TYPEDSTREAM_TYPE_DESCRIPTOR_ERROR, "one type expected");
}

/* Read a value of type type into data. */
void
NXReadType(NXTypedStream *stream, const char *type, void *data)
{
    check_mode(stream, NX_READONLY);
    check_type_string(stream, type);
    if (*get_value(stream, type, data) != 0)
        ts_error(stream, TYPEDSTREAM_TYPE_DESCRIPTOR_ERROR, "one type expected");
}

/* Write one value for each type in type. The arguments are the addresses
 * of the values. */
void
NXWriteTypes(NXTypedStream *stream, const char *type, ...)
{
    va_list ap;
    const char *t;

    check_mode(stream, NX_WRITEONLY);
    put_type_string(stream, type);
    va_start(ap, type);
    for (t = type; *t;)
        t = put_value(stream, t, va_arg(ap, const void *));
    va_end(ap);
}

/* Read one value for each type in type into the addresses that follow. */
void
NXReadTypes(NXTypedStream *stream, const char *type, ...)
{
    va_list ap;
    const char *t;

    check_mode(stream, NX_READONLY);
    check_type_string(stream, type);
    va_start(ap, type);
    for (t = type; *t;)
        t = get_value(stream, t, va_arg(ap, void *));
    va_end(ap);
}

/* Write count values of type itemType from data. */
void
NXWriteArray(NXTypedStream *stream, const char *itemType, int count, const void *data)
{
    char type[256];

    if (count < 0 || snprintf(type, sizeof(type), "[%d%s]", count, itemType) >= (int)sizeof(type))
        NX_RAISE(TYPEDSTREAM_CALLER_ERROR, stream, "bad array");
    NXWriteType(stream, type, data);
}

/* Read count values of type itemType into data. */
void
NXReadArray(NXTypedStream *stream, const char *itemType, int count, void *data)
{
    char type[256];

    if (count < 0 || snprintf(type, sizeof(type), "[%d%s]", count, itemType) >= (int)sizeof(type))
        NX_RAISE(TYPEDSTREAM_CALLER_ERROR, stream, "bad array");
    NXReadType(stream, type, data);
}

/* Write object. */
void
NXWriteObject(NXTypedStream *stream, id object)
{
    NXWriteType(stream, "@", &object);
}

/* Read an object. */
id
NXReadObject(NXTypedStream *stream)
{
    id object = nil;

    NXReadType(stream, "@", &object);
    return object;
}

/* Write object and the objects it refers to. NXWriteObjectReference
 * writes an object only if a NXWriteObject call writes it too. This
 * function sends write: to each object two times. */
void
NXWriteRootObject(NXTypedStream *stream, id object)
{
    unsigned int nstrs, nobjs;

    check_mode(stream, NX_WRITEONLY);
    if (stream->inRoot)
        NX_RAISE(TYPEDSTREAM_CALLER_ERROR, stream, "NXWriteRootObject is not reentrant");
    stream->inRoot = 1;
    nstrs = stream->strs.count;
    nobjs = stream->objs.count;
    pt_truncate(&stream->written, 0);
    stream->noOutput = 1;
    NXWriteObject(stream, object);
    stream->noOutput = 0;
    pt_truncate(&stream->strs, nstrs);
    pt_truncate(&stream->objs, nobjs);
    NXWriteObject(stream, object);
    stream->inRoot = 0;
    NXFlush(stream->phys);
}

/* Write object if NXWriteObject writes it in the same root object, else
 * write nil. */
void
NXWriteObjectReference(NXTypedStream *stream, id object)
{
    check_mode(stream, NX_WRITEONLY);
    if (!stream->inRoot)
        NX_RAISE(TYPEDSTREAM_WRITE_REFERENCE_ERROR, stream, "no root object");
    if (stream->noOutput || pt_find(&stream->written, object) < 0)
        object = nil;
    NXWriteType(stream, "@", &object);
}

/* Write object with NXWriteRootObject into a new memory buffer. Return the
 * buffer and its length. Release the buffer with NXFreeObjectBuffer. */
char *
NXWriteRootObjectToBuffer(id object, int *length)
{
    NXStream *phys = NXOpenMemory(NULL, 0, NX_WRITEONLY);
    NXTypedStream *s;
    char *addr, *copy;
    int len, max;

    if (phys == NULL)
        return NULL;
    s = NXOpenTypedStream(phys, NX_WRITEONLY);
    NXWriteRootObject(s, object);
    NXCloseTypedStream(s);
    NXGetMemoryBuffer(phys, &addr, &len, &max);
    copy = malloc(len > 0 ? (size_t)len : 1);
    if (copy)
        memcpy(copy, addr, (size_t)len);
    NXCloseMemory(phys, NX_FREEBUFFER);
    if (length)
        *length = copy ? len : 0;
    return copy;
}

/* Read an object from the length bytes at buffer, in zone. */
id
NXReadObjectFromBufferWithZone(const char *buffer, int length, NXZone *zone)
{
    NXStream *phys = NXOpenMemory(buffer, length, NX_READONLY);
    NXTypedStream *s;
    id obj = nil;

    if (phys == NULL)
        return nil;
    s = NXOpenTypedStream(phys, NX_READONLY);
    if (s) {
        NXSetTypedStreamZone(s, zone);
        obj = NXReadObject(s);
        NXCloseTypedStream(s);
    }
    NXCloseMemory(phys, NX_SAVEBUFFER);
    return obj;
}

/* Read an object from the length bytes at buffer. */
id
NXReadObjectFromBuffer(const char *buffer, int length)
{
    return NXReadObjectFromBufferWithZone(buffer, length, NXDefaultMallocZone());
}

/* Release a buffer from NXWriteRootObjectToBuffer. */
void
NXFreeObjectBuffer(char *buffer, int length)
{
    (void)length;
    free(buffer);
}

/* Return the system version that wrote stream. */
int
NXSystemVersion(NXTypedStream *stream)
{
    return stream->sysVersion;
}

/* Return the version of the class className in stream, or -1 if stream
 * has no object of that class. */
int
NXTypedStreamClassVersion(NXTypedStream *stream, const char *className)
{
    NXAtom a = NXUniqueString(className);
    unsigned int i;

    if (stream->mode == NX_WRITEONLY) {
        Class cls = objc_getClass(className);

        return cls ? cls->version : -1;
    }
    for (i = 0; i + 1 < stream->versions.count; i += 2)
        if (stream->versions.items[i] == a)
            return (int)(long)stream->versions.items[i + 1];
    return -1;
}

/* Return YES if the byte order of stream is not the byte order of this
 * processor. */
BOOL
NXTypedStreamIsSwapped(NXTypedStream *stream)
{
    return stream->bigEndian != host_big_endian();
}
