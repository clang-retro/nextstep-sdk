/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Exceptions: the chain of handlers that NX_DURING adds, NX_RAISE and the
 * error data buffer.
 */
#include <objc/error.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

NXUncaughtExceptionHandler *_NXUncaughtExceptionHandler;

static NXHandler *handlers;
static NXExceptionRaiser *raiser = NXDefaultExceptionRaiser;

/* Add handler at the top of the chain (NX_DURING calls this). */
void
_NXAddHandler(NXHandler *h)
{
    h->next = handlers;
    h->code = 0;
    h->data1 = h->data2 = NULL;
    handlers = h;
}

/* Remove handler and the handlers above it from the chain. */
void
_NXRemoveHandler(NXHandler *h)
{
    NXHandler *p;
    for (p = handlers; p && p != h; p = p->next)
        ;
    if (p)
        handlers = h->next;
}

/* Jump to the top handler with the code and the data. If there is no
 * handler, call the uncaught exception handler, or write a message and
 * stop the program. */
void
NXDefaultExceptionRaiser(int code, const void *data1, const void *data2)
{
    NXHandler *h = handlers;
    if (h) {
        handlers = h->next;
        h->code = code;
        h->data1 = data1;
        h->data2 = data2;
        longjmp(h->jumpState, 1);
    }
    if (_NXUncaughtExceptionHandler)
        _NXUncaughtExceptionHandler(code, data1, data2);
    fprintf(stderr, "Uncaught exception #%d\n", code);
    exit(1);
}

/* Raise an exception with the current raiser. */
void
_NXRaiseError(int code, const void *data1, const void *data2)
{
    raiser(code, data1, data2);
    /* A raiser must not return. */
    abort();
}

/* Set the function that raises exceptions. */
void
NXSetExceptionRaiser(NXExceptionRaiser *proc)
{
    raiser = proc ? proc : NXDefaultExceptionRaiser;
}

/* Return the function that raises exceptions. */
NXExceptionRaiser *
NXGetExceptionRaiser(void)
{
    return raiser;
}

/* The error data buffer: blocks that stay until NXResetErrorData. */
struct errdata {
    struct errdata *next;
};
static struct errdata *errdata;

/* Allocate size bytes that stay valid after the handler returns, for the
 * data of an exception. Put the address in *data. */
void
NXAllocErrorData(int size, void **data)
{
    struct errdata *e = malloc(sizeof *e + (size > 0 ? size : 0) + 8);
    if (!e) {
        *data = NULL;
        return;
    }
    e->next = errdata;
    errdata = e;
    *data = (char *)e + ((sizeof *e + 7) & ~7);
}

/* Release all blocks of NXAllocErrorData. */
void
NXResetErrorData(void)
{
    while (errdata) {
        struct errdata *n = errdata->next;
        free(errdata);
        errdata = n;
    }
}
