/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The message format and the C functions of the Listener and Speaker
 * objects (remote messages between programs), and the Services menu
 * functions. The Listener and Speaker classes come in a later release of
 * this SDK.
 */
#ifndef LISTENER_H
#define LISTENER_H

#include <appkit/Pasteboard.h>
#include <mach/message.h>
#include <mach/port.h>
#include <objc/objc.h>

#ifdef __cplusplus
extern "C" {
#endif

/* YES if the Services menu item itemName is enabled. */
extern BOOL NXIsServicesMenuItemEnabled(const char *itemName);
/* Enable or disable a Services menu item. Return 0 on success. */
extern int NXSetServicesMenuItemEnabled(const char *itemName, BOOL enabled);
/* Read the services again. */
extern void NXUpdateDynamicServices(void);
/* Do the service itemName with the data on pboard. Return YES on
 * success. With no pasteboard server, return NO. */
extern BOOL NXPerformService(const char *itemName, id pboard);

/* The port names of the Workspace Manager. */
extern const char *NXWorkspaceName;
extern const char *const NXWorkspaceReplyName;
#define NX_WORKSPACEREQUEST NXWorkspaceName
#define NX_WORKSPACEREPLY NXWorkspaceReplyName

/* The message ids of the remote messages. */
#define NX_SELECTORPMSG 35555
#define NX_SELECTORFMSG 35556
#define NX_RESPONSEMSG 35557
#define NX_ACKNOWLEDGE 35558

/* The return value of a remote call for a message that is not correct. */
#define NX_INCORRECTMESSAGE (-20000)

/* The largest number of parameters of a remote method. */
#define NX_MAXMSGPARAMS 20

/* The default send and receive time-outs in milliseconds. */
#define NX_SENDTIMEOUT 10000
#define NX_RCVTIMEOUT 10000

/* The largest size of the action of a message. */
#define NX_MAXMESSAGE                                                                              \
    (2048 - sizeof(msg_header_t) - sizeof(msg_type_t) - sizeof(int) - sizeof(msg_type_t) - 8)

/* A remote message. */
typedef struct _NXMessage {
    msg_header_t header;
    msg_type_t sequenceType;
    int sequence;
    msg_type_t actionType;
    char action[NX_MAXMESSAGE];
} NXMessage;

/* The reply to a remote message. */
typedef struct _NXResponse {
    msg_header_t header;
    msg_type_t sequenceType;
    int sequence;
} NXResponse;

/* The acknowledgement of a remote message. error is 0 on success. */
typedef struct _NXAcknowledge {
    msg_header_t header;
    msg_type_t sequenceType;
    int sequence;
    msg_type_t errorType;
    int error;
} NXAcknowledge;

/* A method that a Listener knows: its selector and the types of its
 * parameters. A table of methods ends with a NULL key. */
typedef struct _NXRemoteMethod {
    SEL key;
    char *types;
} NXRemoteMethod;

/* One parameter of a remote method. */
typedef union {
    int ival;
    double dval;
    port_t pval;
    struct _bval {
        char *p;
        int len;
    } bval;
} NXParamValue;

/* Get a copy (from malloc) of the byte-array parameter number parameter
 * of the message that the Listener handles now (NXCopyInputData) or of
 * the reply that the Speaker got last (NXCopyOutputData). Return NULL if
 * there is no such parameter. */
extern char *NXCopyInputData(int parameter);
extern char *NXCopyOutputData(int parameter);
/* Get the send rights of the port that has the name portName on the host
 * hostName (NULL or "" for the local host), or PORT_NULL. */
extern port_t NXPortFromName(const char *portName, const char *hostName);
extern port_t NXPortNameLookup(const char *portName, const char *hostName);
/* Find the entry for selector s in the table pt, or NULL. */
extern NXRemoteMethod *NXRemoteMethodFromSel(SEL s, NXRemoteMethod *pt);
/* Get the object that handles selector for self: the delegate of self if
 * it responds to selector, then self if it responds, else nil. */
extern id NXResponsibleDelegate(id self, SEL selector);

#ifdef __cplusplus
}
#endif

#endif /* LISTENER_H */
