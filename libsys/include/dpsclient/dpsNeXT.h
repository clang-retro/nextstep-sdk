/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The NeXT additions to the Display PostScript client library:
 * contexts, the event queue, timed entries, file descriptors, ports,
 * user objects and user paths.
 */
#ifndef DPSNEXT_H
#define DPSNEXT_H

#ifndef EVENT_H
#include <dpsclient/event.h>
#endif
#ifndef DPSCLIENT_H
#include <dpsclient/dpsclient.h>
#endif
#include <mach/message.h>
#include <mach/port.h>
#include <objc/error.h>
#include <objc/zone.h>
#include <stdio.h>
#include <streams/streams.h>

/* Compositing operations. */
#define NX_CLEAR 0
#define NX_COPY 1
#define NX_SOVER 2
#define NX_SIN 3
#define NX_SOUT 4
#define NX_SATOP 5
#define NX_DOVER 6
#define NX_DIN 7
#define NX_DOUT 8
#define NX_DATOP 9
#define NX_XOR 10
#define NX_PLUSD 11
#define NX_HIGHLIGHT 12
#define NX_PLUSL 13
#define NX_PLUS NX_PLUSD

/* Special alpha values. */
#define NX_DATA 1
#define NX_ONES 2

/* Window buffer types. */
#define NX_RETAINED 0
#define NX_NONRETAINED 1
#define NX_BUFFERED 2

/* Window order operations. */
#define NX_ABOVE 1
#define NX_BELOW (-1)
#define NX_OUT 0

/* A time-out of 200 years, in seconds. */
#define NX_FOREVER (6307200000.0)

/* Refers to all contexts. */
#define DPS_ALLCONTEXTS ((DPSContext) - 1)

/*
 * The format of the numbers of a user path. For fixed-point numbers,
 * add the number of bits of the fraction to dps_long or dps_short.
 */
typedef enum _DPSNumberFormat {
#if defined(__BIG_ENDIAN__) || defined(__m68k__) ||                                                \
    (defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__)
    dps_float = 48,
    dps_long = 0,
    dps_short = 32
#else
    dps_float = 48 + 128,
    dps_long = 0 + 128,
    dps_short = 32 + 128
#endif
} DPSNumberFormat;

/* The operators of a user path. */
typedef enum _DPSUserPathOp {
    dps_setbbox = 0,
    dps_moveto,
    dps_rmoveto,
    dps_lineto,
    dps_rlineto,
    dps_curveto,
    dps_rcurveto,
    dps_arc,
    dps_arcn,
    dps_arct,
    dps_closepath,
    dps_ucache
} DPSUserPathOp;

/* The system name indices of the operators that use a user path. */
typedef enum _DPSUserPathAction {
    dps_uappend = 176,
    dps_ufill = 179,
    dps_ueofill = 178,
    dps_ustroke = 183,
    dps_ustrokepath = 364,
    dps_inufill = 93,
    dps_inueofill = 92,
    dps_inustroke = 312,
    dps_def = 51,
    dps_put = 120
} DPSUserPathAction;

/*
 * Filters the events of a context. Return a value that is not zero to
 * put the event in the event queue.
 */
typedef int (*DPSEventFilterFunc)(NXEvent *ev);

/* Receives a message from a port that DPSAddPort registered. */
typedef void (*DPSPortProc)(msg_header_t *msg, void *userData);

/* A timed entry. */
typedef struct __DPSTimedEntry *DPSTimedEntry;

/* Receives a timed entry. now is the current time in seconds. */
typedef void (*DPSTimedEntryProc)(DPSTimedEntry te, double now, void *userData);

/* Receives a file descriptor that has data to read. */
typedef void (*DPSFDProc)(int fd, void *userData);

/* The start of a message for DPSSendTaggedMsg. */
typedef struct _DPSTaggedMsg {
    msg_header_t header;
    msg_type_t type;
    int values[2];
} DPSTaggedMsg;

/* Receives the context when the context completes its code. */
typedef void (*DPSPingProc)(DPSContext ctxt, void *userData);

#define DPSFlush() DPSFlushContext(DPSGetCurrentContext())

#define DPSGetEvent(ctxt, evPtr, mask, timeout, thresh)                                            \
    _DPSGetOrPeekEvent((ctxt), (evPtr), (mask), (timeout), (thresh), 0)
#define DPSPeekEvent(ctxt, evPtr, mask, timeout, thresh)                                           \
    _DPSGetOrPeekEvent((ctxt), (evPtr), (mask), (timeout), (thresh), 1)

#ifdef __cplusplus
extern "C" {
#endif

/* Calls handler when ctxt completes the code that it has. */
extern void DPSAsynchronousWaitContext(DPSContext ctxt, DPSPingProc handler, void *userData);

/*
 * Makes a context in a window server. This SDK has no window server
 * connection: the functions give dps_err_cantConnect to errorProc and
 * return NULL.
 */
extern DPSContext DPSCreateContext(const char *hostName, const char *serverName,
                                   DPSTextProc textProc, DPSErrorProc errorProc);
extern DPSContext DPSCreateContextWithTimeoutFromZone(const char *hostName, const char *serverName,
                                                      DPSTextProc textProc, DPSErrorProc errorProc,
                                                      int timeout, NXZone *zone);
extern DPSContext DPSCreateNonsecureContext(const char *hostName, const char *serverName,
                                            DPSTextProc textProc, DPSErrorProc errorProc,
                                            int timeout, NXZone *zone);

/*
 * Makes a context that writes its PostScript language to the stream
 * st. progEnc and nameEnc tell the form of the output.
 */
extern DPSContext DPSCreateStreamContext(NXStream *st, int debugging, DPSProgramEncoding progEnc,
                                         DPSNameEncoding nameEnc, DPSErrorProc errorProc);

/* Sets event coalescing on or off. Returns the old value. */
extern int DPSSetTracking(int flag);

/* Starts the wait cursor timer for work that has no user event. */
extern void DPSStartWaitCursorTimer(void);

/* Registers a port. The event loop gives its messages to handler. */
extern void DPSAddPort(port_t newPort, DPSPortProc handler, int maxSize, void *userData,
                       int priority);

/* Removes a port that DPSAddPort registered. */
extern void DPSRemovePort(port_t port);

/* Registers a procedure for the messages of the notify port. */
extern void DPSAddNotifyPortProc(DPSPortProc handler, void *userData);

/* Removes a notify port procedure. */
extern void DPSRemoveNotifyPortProc(DPSPortProc handler);

/* Registers a procedure that the event loop calls each period seconds. */
extern DPSTimedEntry DPSAddTimedEntry(double period, DPSTimedEntryProc handler, void *userData,
                                      int priority);

/* Removes a timed entry. */
extern void DPSRemoveTimedEntry(DPSTimedEntry te);

/* Registers a file descriptor. The event loop calls routine when it has data. */
extern void DPSAddFD(int fd, DPSFDProc routine, void *data, int priority);

/* Removes a file descriptor that DPSAddFD registered. */
extern void DPSRemoveFD(int fd);

/* Sets dead keys on or off for ctxt. */
extern void DPSSetDeadKeysEnabled(DPSContext ctxt, int flag);

/* Sets the event filter of ctxt. Returns the old filter. */
extern DPSEventFilterFunc DPSSetEventFunc(DPSContext ctxt, DPSEventFilterFunc func);

/*
 * Gets (peek is 0) or examines (peek is 1) the first event in the queue
 * that agrees with mask. Waits for a maximum of wait seconds. Timed
 * entries, file descriptors and ports with a priority of threshold or
 * more run while the function waits. Returns 1 if it finds an event.
 */
extern int _DPSGetOrPeekEvent(DPSContext ctxt, NXEvent *eventStorage, int mask, double wait,
                              int threshold, int peek);

/* Puts an event in the queue, at the start if atStart is not 0. */
extern int DPSPostEvent(NXEvent *event, int atStart);

/* Removes the events of ctxt that agree with mask from the queue. */
extern void DPSDiscardEvents(DPSContext ctxt, int mask);

/* Copies the PostScript language of ctxt to the standard error. */
extern int DPSTraceContext(DPSContext ctxt, int flag);

/* Writes the events of ctxt to the standard error. */
extern void DPSTraceEvents(DPSContext ctxt, int flag);

/* Writes an interpreter error to fp. */
extern void DPSPrintError(FILE *fp, const DPSBinObjSeqRec *error);

/* Writes an interpreter error to the stream st. */
extern void DPSPrintErrorToStream(NXStream *st, const DPSBinObjSeqRec *error);

/* Returns a name: type 0 for user names, type -1 for system names. */
extern const char *DPSNameFromTypeAndIndex(short type, int index);

/*
 * Gives a user object index to the object on the operand stack. If
 * index is 0, the function selects a new index. Returns the index.
 */
extern int DPSDefineUserObject(int index);

/* Removes a user object. */
extern void DPSUndefineUserObject(int index);

/*
 * Sends a user path and the operator action. coords has numCoords
 * numbers in the format numType; ops has numOps DPSUserPathOp values;
 * bbox has 4 numbers in the format numType.
 */
extern void DPSDoUserPath(void *coords, int numCoords, DPSNumberFormat numType, unsigned char *ops,
                          int numOps, void *bbox, int action);

/* Same as DPSDoUserPath, with a matrix operand. matrix can be NULL. */
extern void DPSDoUserPathWithMatrix(void *coords, int numCoords, DPSNumberFormat numType,
                                    unsigned char *ops, int numOps, void *bbox, int action,
                                    float matrix[6]);

/* Sends a message to the interpreter of ctxt. Returns -1 if it cannot. */
extern int DPSSendTaggedMsg(DPSContext ctxt, DPSTaggedMsg *msg);

/* Sends a port to the interpreter of ctxt. Returns -1 if it cannot. */
extern int DPSSendPort(DPSContext ctxt, port_t port, int sendAllRights);

/* Sends an end of file to ctxt. */
extern void DPSSendEOF(DPSContext ctxtArg);

#ifdef __cplusplus
}
#endif

#endif /* DPSNEXT_H */
