/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Messages for the error codes of the Mach calls and for exceptions. */
#include <mach/mach.h>
#include <mach/mach_exception.h>
#include <stdio.h>

static const char *const kern_msgs[] = {
    "success",
    "invalid address",
    "protection failure",
    "no space available",
    "invalid argument",
    "failure",
    "resource shortage",
    "not receiver",
    "no access",
    "memory failure",
    "memory error",
    "already in set",
    "not in set",
    "name exists",
    "aborted",
    "invalid name",
    "invalid task",
    "invalid right",
    "invalid value",
    "user references overflow",
    "invalid capability",
    "right exists",
    "invalid host",
    "memory present",
};

static const char *const send_msgs[] = {
    "send in progress",         "send: invalid memory",    "send: invalid port",
    "send: timed out",          "send: unknown error",     "send: will notify",
    "send: notify in progress", "send: kernel refused",    "send: interrupted",
    "send: message too large",  "send: message too small",
};

static const char *const rcv_msgs[] = {
    "receive in progress",  "receive: invalid memory",    "receive: invalid port",
    "receive: timed out",   "receive: message too large", "receive: not enough memory",
    "receive: only sender", "receive: interrupted",       "receive: port change",
};

static const char *const mig_msgs[] = {
    "MIG: type error",    "MIG: reply mismatch",  "MIG: remote error", "MIG: bad request id",
    "MIG: bad arguments", "MIG: no reply",        "MIG: exception",    "MIG: array too large",
    "MIG: server died",   "MIG: destroy request",
};

#define COUNT(a) ((int)(sizeof(a) / sizeof((a)[0])))

/* Return the message for a kern_return_t or msg_return_t code. */
char *
mach_error_string(kern_return_t e)
{
    if (e >= 0 && e < COUNT(kern_msgs))
        return (char *)kern_msgs[e];
    if (e <= -100 && e > -100 - COUNT(send_msgs))
        return (char *)send_msgs[-100 - e];
    if (e <= -200 && e > -200 - COUNT(rcv_msgs))
        return (char *)rcv_msgs[-200 - e];
    if (e <= -300 && e > -300 - COUNT(mig_msgs))
        return (char *)mig_msgs[-300 - e];
    return "unknown error code";
}

/* The old name of mach_error_string. */
char *
mach_errormsg(kern_return_t e)
{
    return mach_error_string(e);
}

/* Write str, the message for e and the number e to the standard error. */
void
mach_error(const char *str, kern_return_t e)
{
    fprintf(stderr, "%s %s (%d)\n", str, mach_error_string(e), (int)e);
}

static const char *const exc_msgs[] = {
    "unknown exception",     "bad access",         "bad instruction", "arithmetic exception",
    "emulation instruction", "software exception", "breakpoint",
};

/* Return the message for an exception number. */
char *
mach_exception_string(int exception)
{
    if (exception > 0 && exception < COUNT(exc_msgs))
        return (char *)exc_msgs[exception];
    return (char *)exc_msgs[0];
}

/* Write str and the message for an exception to the standard error. */
void
mach_exception(const char *str, int exception)
{
    fprintf(stderr, "%s %s (%d)\n", str, mach_exception_string(exception), exception);
}

/* Return the message for an exception, with its code and subcode. The
 * text is in a static buffer that the next call changes. */
char *
mach_NeXT_exception_string(int exception, int code, int subcode)
{
    static char buf[96];

    snprintf(buf, sizeof(buf), "%s (code %d, subcode %d)", mach_exception_string(exception), code,
             subcode);
    return buf;
}

/* Write str and the message for an exception, its code and subcode to
 * the standard error. */
void
mach_NeXT_exception(const char *str, int exception, int code, int subcode)
{
    fprintf(stderr, "%s %s\n", str, mach_NeXT_exception_string(exception, code, subcode));
}
