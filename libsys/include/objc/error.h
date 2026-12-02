/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Exceptions: NX_DURING, NX_HANDLER and NX_RAISE (NeXTSTEP SDK). */
#ifndef _OBJC_ERROR_H_
#define _OBJC_ERROR_H_

#include <setjmp.h>

/* One handler in the chain of handlers. */
typedef struct _NXHandler {
    jmp_buf jumpState;
    struct _NXHandler *next;
    int code;
    const void *data1, *data2;
} NXHandler;

typedef void NXUncaughtExceptionHandler(int code, const void *data1, const void *data2);
extern NXUncaughtExceptionHandler *_NXUncaughtExceptionHandler;
#define NXGetUncaughtExceptionHandler()     _NXUncaughtExceptionHandler
#define NXSetUncaughtExceptionHandler(proc) (_NXUncaughtExceptionHandler = (proc))

#ifdef __cplusplus
extern "C" {
#endif
void _NXAddHandler(NXHandler *handler);
void _NXRemoveHandler(NXHandler *handler);
__attribute__((noreturn)) void _NXRaiseError(int code, const void *data1, const void *data2);
#ifdef __cplusplus
}
#endif

/*
 * NX_DURING
 *     code that can raise an exception
 * NX_HANDLER
 *     code that runs if an exception occurs (NXLocalHandler has the code
 *     and the data)
 * NX_ENDHANDLER
 */
#define NX_DURING                           \
    {                                       \
        NXHandler NXLocalHandler;           \
        _NXAddHandler(&NXLocalHandler);     \
        if (!setjmp(NXLocalHandler.jumpState)) {
#define NX_HANDLER                          \
        _NXRemoveHandler(&NXLocalHandler);  \
        } else {
#define NX_ENDHANDLER \
        }             \
    }

#define NX_VALRETURN(val)                   \
    do {                                    \
        __typeof__(val) _nx_temp = (val);   \
        _NXRemoveHandler(&NXLocalHandler);  \
        return _nx_temp;                    \
    } while (0)
#define NX_VOIDRETURN                       \
    do {                                    \
        _NXRemoveHandler(&NXLocalHandler);  \
        return;                             \
    } while (0)

#define NX_RAISE(code, data1, data2) _NXRaiseError((code), (data1), (data2))
#define NX_RERAISE() \
    _NXRaiseError(NXLocalHandler.code, NXLocalHandler.data1, NXLocalHandler.data2)

typedef void NXExceptionRaiser(int code, const void *data1, const void *data2);

#ifdef __cplusplus
extern "C" {
#endif
void NXSetExceptionRaiser(NXExceptionRaiser *proc);
NXExceptionRaiser *NXGetExceptionRaiser(void);
NXExceptionRaiser NXDefaultExceptionRaiser;
void NXAllocErrorData(int size, void **data);
void NXResetErrorData(void);
#ifdef __cplusplus
}
#endif

#endif /* _OBJC_ERROR_H_ */
