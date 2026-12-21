/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The MIG engine and the MIG support functions. */
#include <mach/cthreads.h>
#include <string.h>

#include "mig.h"

/* Return the reply port of this thread. Get it from the kernel the first
 * time. Each C thread has its own reply port, so two threads can make
 * Mach calls at the same time. */
port_t
mig_get_reply_port(void)
{
    cthread_t t = cthread_self();

    if (t->reply == PORT_NULL)
        t->reply = thread_reply();
    return t->reply;
}

/* Forget the reply port of this thread, after an error made it not valid.
 * The next call gets it again. */
void
mig_dealloc_reply_port(void)
{
    cthread_self()->reply = PORT_NULL;
}

/* Prepare MIG for this thread: forget its reply port (for example in the
 * child process after fork). */
void
mig_init(void *first)
{
    (void)first;
    cthread_self()->reply = PORT_NULL;
}

/* Allocate size bytes of memory for out-of-line data. */
void
mig_allocate(vm_address_t *addr_p, vm_size_t size)
{
    if (vm_allocate(task_self_, addr_p, size, TRUE) != KERN_SUCCESS)
        *addr_p = 0;
}

/* Release memory that mig_allocate gave. */
void
mig_deallocate(vm_address_t addr, vm_size_t size)
{
    (void)vm_deallocate(task_self_, addr, size);
}

/* Make the header of the reply to request. The reply has the return code
 * MIG_BAD_ID until the server changes it. */
void
mig_reply_setup(const msg_header_t *request, msg_header_t *reply)
{
    death_pill_t *r = (death_pill_t *)reply;
    static const msg_type_t ret_type = {MSG_TYPE_INTEGER_32, 32, 1, 1, 0, 0, 0};

    r->Head.msg_simple = 1;
    r->Head.msg_size = sizeof(death_pill_t);
    r->Head.msg_type = request->msg_type;
    r->Head.msg_local_port = PORT_NULL;
    r->Head.msg_remote_port = request->msg_local_port;
    r->Head.msg_id = request->msg_id + 100;
    r->RetCodeType = ret_type;
    r->RetCode = MIG_BAD_ID;
}

/* Copy at most len bytes of the string src to dest. Return the number of
 * bytes copied, with the terminating null if it fits. */
vm_size_t
mig_strncpy(char *dest, const char *src, vm_size_t len)
{
    vm_size_t i;

    for (i = 0; i < len; i++) {
        dest[i] = src[i];
        if (src[i] == '\0')
            return i + 1;
    }
    return i;
}

/* Start a request with message id for the port target. */
void
__nx_mig_begin(struct nx_mig *m, port_t target, int id)
{
    memset(&m->u.head, 0, sizeof(m->u.head));
    m->u.head.msg_type = MSG_TYPE_RPC;
    m->u.head.msg_remote_port = target;
    m->u.head.msg_id = id;
    m->pos = sizeof(msg_header_t);
    m->complex = 0;
    m->size = 0;
    m->reply = PORT_NULL;
}

/* Return the number of bytes for n values of bits bits, rounded up to a
 * multiple of 4. */
static unsigned
item_bytes(int bits, unsigned n)
{
    return ((unsigned)bits * n / 8 + 3) & ~3u;
}

/* Note that a request item of type name makes the message complex. */
static void
note_type(struct nx_mig *m, int name)
{
    if (name == MSG_TYPE_PORT || name == MSG_TYPE_PORT_ALL || name == MSG_TYPE_PORT_OWNERSHIP ||
        name == MSG_TYPE_PORT_RECEIVE)
        m->complex = 1;
}

/* Add a short-form item that is in the message. */
void
__nx_mig_put(struct nx_mig *m, int name, int bits, unsigned n, const void *data)
{
    msg_type_t t = {0};
    unsigned bytes = item_bytes(bits, n);

    t.msg_type_name = name;
    t.msg_type_size = bits;
    t.msg_type_number = n;
    t.msg_type_inline = 1;
    memcpy(m->u.raw + m->pos, &t, sizeof(t));
    m->pos += sizeof(t);
    memset(m->u.raw + m->pos, 0, bytes);
    memcpy(m->u.raw + m->pos, data, (unsigned)bits * n / 8);
    m->pos += bytes;
    note_type(m, name);
}

/* Write a long-form descriptor. */
static void
put_long_type(struct nx_mig *m, int name, int bits, unsigned n, int inl)
{
    msg_type_long_t t;

    memset(&t, 0, sizeof(t));
    t.msg_type_header.msg_type_inline = inl;
    t.msg_type_header.msg_type_longform = 1;
    t.msg_type_long_name = name;
    t.msg_type_long_size = bits;
    t.msg_type_long_number = n;
    memcpy(m->u.raw + m->pos, &t, sizeof(t));
    m->pos += sizeof(t);
    note_type(m, name);
}

/* Add a long-form item that is in the message. */
void
__nx_mig_put_long(struct nx_mig *m, int name, int bits, unsigned n, const void *data)
{
    unsigned bytes = item_bytes(bits, n);

    put_long_type(m, name, bits, n, 1);
    memset(m->u.raw + m->pos, 0, bytes);
    memcpy(m->u.raw + m->pos, data, (unsigned)bits * n / 8);
    m->pos += bytes;
}

/* Add a long-form item that is out of line. */
void
__nx_mig_put_ool(struct nx_mig *m, int name, int bits, unsigned n, const void *data)
{
    put_long_type(m, name, bits, n, 0);
    memcpy(m->u.raw + m->pos, &data, sizeof(data));
    m->pos += sizeof(data);
    m->complex = 1;
}

/* Send the request and receive the reply. */
kern_return_t
__nx_mig_call(struct nx_mig *m)
{
    int id = m->u.head.msg_id;
    kern_return_t r, code;

    m->u.head.msg_simple = !m->complex;
    m->u.head.msg_size = m->pos;
    m->u.head.msg_local_port = m->reply != PORT_NULL ? m->reply : mig_get_reply_port();
    r = msg_rpc(&m->u.head, MSG_OPTION_NONE, sizeof(m->u), 0, 0);
    if (r != RCV_SUCCESS) {
        if (r == RCV_INVALID_PORT)
            mig_dealloc_reply_port();
        return r;
    }
    if (m->u.head.msg_id != id + 100)
        return MIG_REPLY_MISMATCH;
    m->size = m->u.head.msg_size;
    m->pos = sizeof(msg_header_t);
    if (__nx_mig_get(m, &code, 1, NULL) != KERN_SUCCESS)
        return MIG_TYPE_ERROR;
    return code;
}

/* Get the next result of the reply. */
kern_return_t
__nx_mig_get(struct nx_mig *m, void *dst, unsigned max, unsigned *n)
{
    msg_type_t t;
    unsigned name, bits, number, bytes;

    if (m->pos + (int)sizeof(t) > m->size)
        return MIG_TYPE_ERROR;
    memcpy(&t, m->u.raw + m->pos, sizeof(t));
    if (t.msg_type_longform) {
        msg_type_long_t lt;
        if (m->pos + (int)sizeof(lt) > m->size)
            return MIG_TYPE_ERROR;
        memcpy(&lt, m->u.raw + m->pos, sizeof(lt));
        name = lt.msg_type_long_name;
        bits = lt.msg_type_long_size;
        number = lt.msg_type_long_number;
        m->pos += sizeof(lt);
    } else {
        name = t.msg_type_name;
        bits = t.msg_type_size;
        number = t.msg_type_number;
        m->pos += sizeof(t);
    }
    (void)name;
    if (n)
        *n = number;
    if (!t.msg_type_inline) {
        if (m->pos + (int)sizeof(void *) > m->size)
            return MIG_TYPE_ERROR;
        memcpy(dst, m->u.raw + m->pos, sizeof(void *));
        m->pos += sizeof(void *);
        return KERN_SUCCESS;
    }
    bytes = item_bytes(bits, number);
    if (m->pos + (int)bytes > m->size)
        return MIG_TYPE_ERROR;
    memcpy(dst, m->u.raw + m->pos, bits * (number < max ? number : max) / 8);
    m->pos += bytes;
    return number > max ? MIG_ARRAY_TOO_LARGE : KERN_SUCCESS;
}
