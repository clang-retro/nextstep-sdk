/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Exception messages (message id 2400): exception_raise sends one,
 * exc_server receives one and calls catch_exception_raise. */
#include <mach/exc.h>
#include <mach/exc_server.h>
#include <string.h>

#include "mig.h"

#define EXC_RAISE_ID 2400

/* Send an exception message to exception_port and wait for the reply on
 * clear_port. */
kern_return_t
exception_raise(port_t exception_port, port_t clear_port, port_t thread, port_t task, int exception,
                int code, int subcode)
{
    struct nx_mig m;

    __nx_mig_begin(&m, exception_port, EXC_RAISE_ID);
    m.reply = clear_port;
    NX_MIG_PORT(&m, thread);
    NX_MIG_PORT(&m, task);
    NX_MIG_INT(&m, exception);
    NX_MIG_INT(&m, code);
    NX_MIG_INT(&m, subcode);
    return __nx_mig_call(&m);
}

/* The request of exception_raise, as it arrives. */
struct exc_request {
    msg_header_t head;
    msg_type_t thread_type;
    port_t thread;
    msg_type_t task_type;
    port_t task;
    msg_type_t exception_type;
    int exception;
    msg_type_t code_type;
    int code;
    msg_type_t subcode_type;
    int subcode;
};

/* Return 1 if t is a short descriptor for one 32-bit value of type name. */
static int
is_one(msg_type_t t, unsigned name)
{
    return t.msg_type_name == name && t.msg_type_size == 32 && t.msg_type_number == 1 &&
           t.msg_type_inline && !t.msg_type_longform;
}

/* Handle the message in: if it is an exception message, call
 * catch_exception_raise and put its result in the reply out. Return TRUE
 * if the message was an exception message. */
boolean_t
exc_server(msg_header_t *in, msg_header_t *out)
{
    death_pill_t *reply = (death_pill_t *)out;
    struct exc_request *r = (struct exc_request *)in;

    mig_reply_setup(in, out);
    if (in->msg_id != EXC_RAISE_ID)
        return FALSE;
    if (in->msg_size != (int)sizeof(*r) || in->msg_simple ||
        !is_one(r->thread_type, MSG_TYPE_PORT) || !is_one(r->task_type, MSG_TYPE_PORT) ||
        !is_one(r->exception_type, MSG_TYPE_INTEGER_32) ||
        !is_one(r->code_type, MSG_TYPE_INTEGER_32) ||
        !is_one(r->subcode_type, MSG_TYPE_INTEGER_32)) {
        reply->RetCode = MIG_BAD_ARGUMENTS;
        return TRUE;
    }
    reply->RetCode = catch_exception_raise(in->msg_local_port, r->thread, r->task, r->exception,
                                           r->code, r->subcode);
    return TRUE;
}
