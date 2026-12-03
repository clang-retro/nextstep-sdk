/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The global data and the C functions of the Application object: the
 * application, named objects, the user, the abort flag and the event
 * queue. The Application class comes in a later release of this SDK.
 */
#ifndef APPLICATION_H
#define APPLICATION_H

#include <dpsclient/dpsclient.h>
#include <dpsclient/event.h>
#include <objc/objc.h>
#include <streams/streams.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The application object, or nil. */
extern id NXApp;
/* The process ID of the program. It is set at the first call to a
 * function of this file that needs it. */
extern int NXProcessID;
/* The value that NXNameObject uses for "no owner" and that
 * NXGetNamedObject returns for a name that is not known. It is 0. */
extern int NXNullObject;
/* The name of the defaults domain of the system: "System". */
extern const char *const NXSystemDomainName;

/* Find the object that has the name for the owner (nil: any owner). */
extern id NXGetNamedObject(const char *name, id owner);
/* Get the name of an object, or NULL. */
extern const char *NXGetObjectName(id theObject);
/* Give a name to an object. Return 0 on success, or -1 if the owner has
 * an object with that name. */
extern int NXNameObject(const char *name, id theObject, id owner);
/* Remove a name. Return 0 on success, or -1 if the name is not known. */
extern int NXUnnameObject(const char *name, id owner);

/* YES if the user pushed Command-period since the last reset. The
 * event loop of the application sets the flag. */
extern BOOL NXUserAborted(void);
/* Clear the abort flag. */
extern void NXResetUserAbort(void);

/* The home directory and the login name of the user. */
extern const char *NXHomeDirectory(void);
extern const char *NXUserName(void);

/* Get the window server memory of a context. Return 0 on success. With
 * no window server, return -1 and set the values to 0. */
extern int NXGetWindowServerMemory(DPSContext context, int *virtualMemory, int *windowBackingMemory,
                                   NXStream *windowDumpStream);

/* Get (peek 0) or look at (peek 1) the next event. Return eventPtr (or
 * a static record if eventPtr is NULL), or NULL if there is no event. */
extern NXEvent *NXGetOrPeekEvent(DPSContext context, NXEvent *eventPtr, int mask, double timeout,
                                 int threshold, int peek);

#ifdef __cplusplus
}
#endif

#endif /* APPLICATION_H */
