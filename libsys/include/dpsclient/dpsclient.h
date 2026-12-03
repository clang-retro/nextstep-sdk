/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The application interface of the Display PostScript client library:
 * error codes, text and error procedures, and the operations on a
 * context.
 */
#ifndef DPSCLIENT_H
#define DPSCLIENT_H

#include <dpsclient/dpsfriends.h>

#define DPS_ERROR_BASE 1000
#define DPS_NEXT_ERROR_BASE 1100
#define DPS_ERRORBASE 1000
#define DPS_NEXTERRORBASE 1100

/*
 * The error codes. The library gives them to the error procedure of a
 * context, and DPSDefaultErrorProc raises them as exceptions.
 *   dps_err_ps               an error in the interpreter; arg1 is the
 *                            binary object sequence of the error, arg2 is
 *                            its length
 *   dps_err_nameTooLong      arg1 is the name, arg2 is its length
 *   dps_err_resultTagCheck   arg1 is the sequence, arg2 is its length
 *   dps_err_resultTypeCheck  arg1 is the object
 *   dps_err_invalidContext   arg1 is the context identifier
 *   dps_err_select, dps_err_read, dps_err_write
 *                            arg1 is the system error number
 *   dps_err_connectionClosed the connection stopped
 *   dps_err_invalidFD, dps_err_invalidTE, dps_err_invalidPort
 *                            arg1 is the file descriptor, timed entry or
 *                            port
 *   dps_err_outOfMemory      arg1 is the size of the request
 *   dps_err_cantConnect      arg1 is the host name
 */
typedef enum _DPSErrorCode {
    dps_err_ps = DPS_ERROR_BASE,
    dps_err_nameTooLong,
    dps_err_resultTagCheck,
    dps_err_resultTypeCheck,
    dps_err_invalidContext,
    dps_err_select = DPS_NEXT_ERROR_BASE,
    dps_err_connectionClosed,
    dps_err_read,
    dps_err_write,
    dps_err_invalidFD,
    dps_err_invalidTE,
    dps_err_invalidPort,
    dps_err_outOfMemory,
    dps_err_cantConnect
} DPSErrorCode;

/* Receives text from the interpreter: count bytes in buf. */
typedef void (*DPSTextProc)(DPSContext ctxt, const char *buf, long unsigned int count);

/* Receives an error. The error code tells the meaning of arg1 and arg2. */
typedef void (*DPSErrorProc)(DPSContext ctxt, DPSErrorCode errorCode, long unsigned int arg1,
                             long unsigned int arg2);

#define DPSWritePostScript(ctxt, buf, count)                                                       \
    (*(ctxt)->procs->WritePostScript)((ctxt), (buf), (count))
#define DPSWriteData(ctxt, buf, count) (*(ctxt)->procs->WriteData)((ctxt), (buf), (count))
#define DPSFlushContext(ctxt) (*(ctxt)->procs->FlushContext)((ctxt))
#define DPSResetContext(ctxt) (*(ctxt)->procs->ResetContext)((ctxt))
#define DPSWaitContext(ctxt) (*(ctxt)->procs->WaitContext)(ctxt)
#define DPSSetTextProc(ctxt, tp) ((ctxt)->textProc = (tp))
#define DPSSetErrorProc(ctxt, ep) ((ctxt)->errorProc = (ep))
#define DPSInterruptContext(ctxt) (*(ctxt)->procs->Interrupt)((ctxt))
#define DPSDestroyContext(ctxt) (*(ctxt)->procs->DestroyContext)((ctxt))
#define DPSSpaceFromContext(ctxt) ((ctxt)->space)
#define DPSDestroySpace(spc) (*(spc)->procs->DestroySpace)((spc))

#ifdef __cplusplus
extern "C" {
#endif

/*
 * The default error procedure. It raises the error code as an
 * exception. The first data of the exception is the context, and the
 * second data is arg1.
 */
extern void DPSDefaultErrorProc(DPSContext ctxt, DPSErrorCode errorCode, long unsigned int arg1,
                                long unsigned int arg2);

/* Sets the procedure that receives text that has no context procedure. */
extern void DPSSetTextBackstop(DPSTextProc textProc);

/* Returns the text backstop procedure, or NULL. */
extern DPSTextProc DPSGetCurrentTextBackstop(void);

/* Sets the procedure that receives errors that have no context procedure. */
extern void DPSSetErrorBackstop(DPSErrorProc errorProc);

/* Returns the error backstop procedure, or NULL. */
extern DPSErrorProc DPSGetCurrentErrorBackstop(void);

/* Writes text to ctxt. The format is the same as the format of printf. */
extern void DPSPrintf(DPSContext ctxt, const char *fmt, ...);

/*
 * Puts child, and the contexts that are chained to child, on the chain
 * of parent. Each context on the chain gets a copy of the PostScript
 * language that parent gets. Returns -1 if child is on a chain.
 */
extern int DPSChainContext(DPSContext parent, DPSContext child);

/* Removes ctxt from its chain. */
extern void DPSUnchainContext(DPSContext ctxt);

/*
 * If flag is not zero, each wrap waits for the context to complete
 * the wrap. Returns the old value.
 */
extern int DPSSynchronizeContext(DPSContext ctxt, int flag);

#ifdef __cplusplus
}
#endif

#ifndef DPSNEXT_H
#include <dpsclient/dpsNeXT.h>
#endif

#endif /* DPSCLIENT_H */
