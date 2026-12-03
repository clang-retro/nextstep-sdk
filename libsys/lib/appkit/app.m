/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The user, the abort flag, the window server memory and the event
 * queue of the Application object. */
#include <appkit/Application.h>
#include <pwd.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/* The abort flag. The event loop sets it for Command-period. */
BOOL _NXUserAbortFlag = NO;

/* YES if the user pushed Command-period since the last reset. */
BOOL
NXUserAborted(void)
{
    return _NXUserAbortFlag;
}

/* Clear the abort flag. */
void
NXResetUserAbort(void)
{
    _NXUserAbortFlag = NO;
}

static char home[1024], user[64];

/* Find the user name and the home directory: from the password file,
 * else from the HOME and USER variables. */
static void
find_user(void)
{
    struct passwd *pw;
    const char *h = NULL, *u = NULL;

    if (home[0])
        return;
    pw = getpwuid(getuid());
    if (pw) {
        h = pw->pw_dir;
        u = pw->pw_name;
    }
    if (!h || !*h)
        h = getenv("HOME");
    if (!u || !*u)
        u = getenv("USER");
    strncpy(home, h && *h ? h : "/", sizeof(home) - 1);
    strncpy(user, u && *u ? u : "", sizeof(user) - 1);
    if (NXProcessID == 0)
        NXProcessID = getpid();
}

/* The home directory of the user. */
const char *
NXHomeDirectory(void)
{
    find_user();
    return home;
}

/* The login name of the user. */
const char *
NXUserName(void)
{
    find_user();
    return user;
}

/* Get the window server memory of a context. There is no window server,
 * so the values are 0 and the result is -1. */
int
NXGetWindowServerMemory(DPSContext context, int *virtualMemory, int *windowBackingMemory,
                        NXStream *windowDumpStream)
{
    (void)context;
    (void)windowDumpStream;
    if (virtualMemory)
        *virtualMemory = 0;
    if (windowBackingMemory)
        *windowBackingMemory = 0;
    return -1;
}

/* Get or look at the next event of the queue of the context. */
NXEvent *
NXGetOrPeekEvent(DPSContext context, NXEvent *eventPtr, int mask, double timeout, int threshold,
                 int peek)
{
    static NXEvent storage;

    if (!eventPtr)
        eventPtr = &storage;
    if (!_DPSGetOrPeekEvent(context, eventPtr, mask, timeout, threshold, peek))
        return NULL;
    return eventPtr;
}
