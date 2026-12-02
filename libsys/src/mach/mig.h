/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * A small engine for the MIG calls of the NeXTSTEP kernel (the message
 * format of Mach 2.5). A call puts its arguments into a request, sends
 * it with msg_rpc and takes its results from the reply.
 *
 * Request: the header, then a type descriptor and the data of each
 * argument. The first argument (the port of the task, thread, host or
 * processor) is the remote port of the header. It has no descriptor.
 * Reply: the header, the descriptor and the value of the return code,
 * then a descriptor and the data of each result.
 */
#ifndef _LIBSYS_MIG_H_
#define _LIBSYS_MIG_H_

#include <mach/mach.h>
#include <stddef.h>

/* The largest message: an array of 1024 ints and some descriptors. */
#define NX_MIG_BUF 4352

struct nx_mig {
    union {
        msg_header_t head;
        char raw[NX_MIG_BUF];
    } u;
    int pos;     /* The next free byte (request) or the next result (reply). */
    int complex; /* 1 if the request has a port or out-of-line data. */
    int size;    /* The size of the reply. */
    port_t reply; /* The reply port, or PORT_NULL for mig_get_reply_port. */
};

/* Start a request with message id for the port target. */
void __nx_mig_begin(struct nx_mig *m, port_t target, int id);
/* Add a short-form item: n values of bits bits each, of type name. */
void __nx_mig_put(struct nx_mig *m, int name, int bits, unsigned n, const void *data);
/* Add a long-form item that is in the message. */
void __nx_mig_put_long(struct nx_mig *m, int name, int bits, unsigned n, const void *data);
/* Add a long-form item that is out of line (data is a pointer). */
void __nx_mig_put_ool(struct nx_mig *m, int name, int bits, unsigned n, const void *data);
/* Send the request and receive the reply. Return the error of the
 * message calls, MIG_REPLY_MISMATCH or the return code of the reply. */
kern_return_t __nx_mig_call(struct nx_mig *m);
/* Get the next result. An item in the message is copied to dst (at most
 * max values). An out-of-line item puts its address in *(void **)dst. If
 * n is not NULL, *n is the number of values. Return MIG_TYPE_ERROR if
 * the reply has no more results or MIG_ARRAY_TOO_LARGE if the item has
 * more than max values. */
kern_return_t __nx_mig_get(struct nx_mig *m, void *dst, unsigned max, unsigned *n);

/* Add one integer, boolean or port. */
#define NX_MIG_INT(m, v)                                                                           \
    do {                                                                                           \
        int _v = (int)(v);                                                                         \
        __nx_mig_put((m), MSG_TYPE_INTEGER_32, 32, 1, &_v);                                        \
    } while (0)
#define NX_MIG_BOOL(m, v)                                                                          \
    do {                                                                                           \
        int _v = (int)(v);                                                                         \
        __nx_mig_put((m), MSG_TYPE_BOOLEAN, 32, 1, &_v);                                           \
    } while (0)
#define NX_MIG_PORT(m, v)                                                                          \
    do {                                                                                           \
        int _v = (int)(v);                                                                         \
        __nx_mig_put((m), MSG_TYPE_PORT, 32, 1, &_v);                                              \
    } while (0)

#endif /* _LIBSYS_MIG_H_ */
