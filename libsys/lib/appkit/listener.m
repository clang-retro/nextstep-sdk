/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The C functions of the Listener and Speaker objects, and the Services
 * menu functions. */
#import <appkit/Listener.h>
#import <mach/mach_init.h>
#import <objc/Object.h>
#import <servers/netname.h>
#include <stdlib.h>
#include <string.h>

/* An object that has a delegate. */
@protocol _NXHasDelegate
- delegate;
@end

/* The parameters of the message that the Listener handles now, and of
 * the reply that the Speaker got last. The classes set them. */
NXParamValue *_NXListenerParams = NULL;
int _NXListenerParamCount = 0;
NXParamValue *_NXSpeakerParams = NULL;
int _NXSpeakerParamCount = 0;

/* Copy the byte array of parameter number i of params. */
static char *
copy_param(NXParamValue *params, int count, int i)
{
    char *p;

    if (!params || i < 0 || i >= count || !params[i].bval.p || params[i].bval.len < 0)
        return NULL;
    p = malloc(params[i].bval.len ? params[i].bval.len : 1);
    if (p)
        memcpy(p, params[i].bval.p, params[i].bval.len);
    return p;
}

/* Copy a byte-array parameter of the message of the Listener. */
char *
NXCopyInputData(int parameter)
{
    return copy_param(_NXListenerParams, _NXListenerParamCount, parameter);
}

/* Copy a byte-array parameter of the reply of the Speaker. */
char *
NXCopyOutputData(int parameter)
{
    return copy_param(_NXSpeakerParams, _NXSpeakerParamCount, parameter);
}

/* Get the port that has the name portName on hostName from the network
 * name server. */
port_t
NXPortFromName(const char *portName, const char *hostName)
{
    netname_name_t host, name;
    port_t port = PORT_NULL;

    if (!portName)
        return PORT_NULL;
    memset(host, 0, sizeof(host));
    memset(name, 0, sizeof(name));
    strncpy(host, hostName ? hostName : "", sizeof(host) - 1);
    strncpy(name, portName, sizeof(name) - 1);
    if (netname_look_up(name_server_port, host, name, &port) != KERN_SUCCESS)
        return PORT_NULL;
    return port;
}

/* Get the port of portName. The Workspace Manager cannot start the
 * program here, so this is the same as NXPortFromName. */
port_t
NXPortNameLookup(const char *portName, const char *hostName)
{
    return NXPortFromName(portName, hostName);
}

/* Find the entry for selector s in the table pt. */
NXRemoteMethod *
NXRemoteMethodFromSel(SEL s, NXRemoteMethod *pt)
{
    if (!pt)
        return NULL;
    for (; pt->key; pt++)
        if (pt->key == s)
            return pt;
    return NULL;
}

/* Get the object that handles selector for self. */
id
NXResponsibleDelegate(id self, SEL selector)
{
    id delegate = nil;

    if (self == nil)
        return nil;
    if ([self respondsTo:@selector(delegate)])
        delegate = [(id<_NXHasDelegate>)self delegate];
    if (delegate != nil && [delegate respondsTo:selector])
        return delegate;
    if ([self respondsTo:selector])
        return self;
    return nil;
}

/* One disabled Services menu item. */
typedef struct item {
    struct item *next;
    char *name;
} item;

static item *disabled;

/* YES if the Services menu item is enabled. */
BOOL
NXIsServicesMenuItemEnabled(const char *itemName)
{
    item *i;

    if (!itemName)
        return NO;
    for (i = disabled; i; i = i->next)
        if (strcmp(i->name, itemName) == 0)
            return NO;
    return YES;
}

/* Enable or disable a Services menu item. Return 0 on success. */
int
NXSetServicesMenuItemEnabled(const char *itemName, BOOL enabled)
{
    item **p, *i;

    if (!itemName)
        return -1;
    for (p = &disabled; *p; p = &(*p)->next)
        if (strcmp((*p)->name, itemName) == 0)
            break;
    if (enabled) {
        if (*p) {
            i = *p;
            *p = i->next;
            free(i->name);
            free(i);
        }
        return 0;
    }
    if (*p)
        return 0;
    i = malloc(sizeof(*i));
    if (!i)
        return -1;
    i->name = strdup(itemName);
    if (!i->name) {
        free(i);
        return -1;
    }
    i->next = disabled;
    disabled = i;
    return 0;
}

/* Read the services again. The list of services is not kept here, so
 * there is nothing to do. */
void
NXUpdateDynamicServices(void)
{
}

/* Do a service. There is no pasteboard server, so the service cannot
 * get the data. */
BOOL
NXPerformService(const char *itemName, id pboard)
{
    (void)itemName;
    (void)pboard;
    return NO;
}
