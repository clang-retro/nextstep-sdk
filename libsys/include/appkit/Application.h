/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Application: the object that runs the program. It gets the events,
 * gives them to the windows, and sends the action messages. Also the
 * global data and the C functions of the application: named objects,
 * the user, the abort flag and the event queue.
 */
#ifndef APPLICATION_H
#define APPLICATION_H

#import <appkit/Responder.h>
#import <appkit/screens.h>
#import <dpsclient/dpsclient.h>
#import <dpsclient/event.h>
#import <mach/port.h>
#import <objc/error.h>
#import <objc/objc.h>
#import <streams/streams.h>

/* The subtypes of NX_KITDEFINED events. */
#define NX_WINEXPOSED 0
#define NX_APPACT 1
#define NX_APPDEACT 2
#define NX_WINMOVED 4
#define NX_SCREENCHANGED 8

/* The subtype of NX_SYSDEFINED events. */
#define NX_POWEROFF 1

/* The journal flag of an event. */
#define NX_JOURNALFLAG 31
#define NX_JOURNALFLAGMASK (1 << NX_JOURNALFLAG)

/* The thresholds of the event loops. */
#define NX_BASETHRESHOLD 1
#define NX_RUNMODALTHRESHOLD 5
#define NX_MODALRESPTHRESHOLD 10

/* The return values of runModalSession:. */
#define NX_RUNSTOPPED (-1000)
#define NX_RUNABORTED (-1001)
#define NX_RUNCONTINUES (-1002)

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

/* A modal session. Do not use the fields. */
typedef struct _NXModalSession {
    id app;
    id window;
    struct _NXModalSession *prevSession;
    int oldRunningCount;
    BOOL oldDoesHide;
    BOOL freeMe;
    int winNum;
    NXHandler *errorData;
    DPSContext ctxt;
    int reserved2;
} NXModalSession;

@interface Application : Responder {
    char *appName;
    NXEvent currentEvent;
    id windowList;
    id keyWindow;
    id mainWindow;
    id delegate;
    int *hiddenList;
    int hiddenCount;
    const char *hostName;
    DPSContext context;
    int contextNum;
    id appListener;
    id appSpeaker;
    port_t replyPort;
    NXSize screenSize;
    short running;
    struct __appFlags {
        unsigned int hidden : 1;
        unsigned int active : 1;
        unsigned int autoupdate : 1;
        unsigned int journalable : 1;
        unsigned int importAlpha : 1;
        unsigned int didInit : 1;
        unsigned int stopped : 1;
        unsigned int _RESERVED : 9;
    } appFlags;
    id _reservedApp4;
    id _focusStack;
    id _freelist;
    id _pboard;
    id _mainMenu;
    id _appIcon;
    id _nameTable;
    id _printInfo;
    NXModalSession *_session;
    int _modalCode;
    id _windowsMenu;
    id _servicesMenu;
}

/* Make the application object (NXApp). */
+ new;
+ allocFromZone:(NXZone *)zone;
+ alloc;
- free;

/* The delegate and the context. */
- setDelegate:anObject;
- delegate;
- (DPSContext)context;
- (const char *)appName;
- (const char *)hostName;
- (const char *const *)systemLanguages;
- (port_t)replyPort;
- (const char *)appListenerPortName;
- appListener;
- setAppListener:aListener;
- appSpeaker;
- setAppSpeaker:aSpeaker;

/* Hide and activate. */
- hide:sender;
- unhide:sender;
- unhideWithoutActivation:sender;
- (int)unhide;
- (BOOL)isHidden;
- (BOOL)isActive;
- (BOOL)isRunning;
- (int)activeApp;
- deactivateSelf;
- (int)activateSelf:(BOOL)flag;
- (int)activate:(int)contextNumber;
- becomeActiveApp;
- resignActiveApp;

/* The windows. */
- findWindow:(int)windowNum;
- focusView;
- mainWindow;
- keyWindow;
- windowList;
- getWindowNumbers:(int **)list count:(int *)winCount;
- makeWindowsPerform:(SEL)aSelector inOrder:(BOOL)flag;
- updateWindows;
- setAutoupdate:(BOOL)flag;
- preventWindowOrdering;
- appIcon;
- getScreens:(const NXScreen **)list count:(int *)count;
- (const NXScreen *)mainScreen;
- (const NXScreen *)colorScreen;
- getScreenSize:(NXSize *)theSize;

/* The event loops. */
- run;
- (int)runModalFor:theWindow;
- stop:sender;
- stopModal;
- stopModal:(int)returnCode;
- (void)abortModal;
- (NXModalSession *)beginModalSession:(NXModalSession *)session for:theWindow;
- (int)runModalSession:(NXModalSession *)session;
- endModalSession:(NXModalSession *)session;
- terminate:sender;
- (NXEvent *)getNextEvent:(int)mask waitFor:(double)timeout threshold:(int)level;
- (NXEvent *)peekNextEvent:(int)mask
                      into:(NXEvent *)eventPtr
                   waitFor:(float)timeout
                 threshold:(int)level;
- (NXEvent *)getNextEvent:(int)mask;
- (NXEvent *)peekAndGetNextEvent:(int)mask;
- (NXEvent *)peekNextEvent:(int)mask into:(NXEvent *)eventPtr;
- (NXEvent *)currentEvent;
- sendEvent:(NXEvent *)theEvent;
- powerOff:(NXEvent *)theEvent;
- applicationDefined:(NXEvent *)theEvent;
- rightMouseDown:(NXEvent *)theEvent;

/* Actions. */
- (BOOL)sendAction:(SEL)theAction to:theTarget from:sender;
- calcTargetForAction:(SEL)theAction;
- (BOOL)tryToPerform:(SEL)anAction with:anObject;
- validRequestorForSendType:(NXAtom)sendType andReturnType:(NXAtom)returnType;
- delayedFree:theObject;

/* Files from the Workspace Manager. */
- (int)openFile:(const char *)fullPath ok:(int *)flag;
- (int)openTempFile:(const char *)fullPath ok:(int *)flag;

/* Menus and panels. */
- setMainMenu:aMenu;
- mainMenu;
- printInfo;
- setPrintInfo:info;
- runPageLayout:sender;
- orderFrontColorPanel:sender;
- showHelpPanel:sender;

/* Interface files. The SDK cannot read NeXT interface files: these
 * methods return nil. */
- loadNibFile:(const char *)fileName owner:anOwner withNames:(BOOL)aFlag fromZone:(NXZone *)zone;
- loadNibFile:(const char *)fileName owner:anOwner withNames:(BOOL)aFlag;
- loadNibFile:(const char *)fileName owner:anOwner;
- loadNibSection:(const char *)sectionName owner:anOwner withNames:(BOOL)aFlag;
- loadNibSection:(const char *)sectionName
           owner:anOwner
       withNames:(BOOL)aFlag
        fromZone:(NXZone *)zone;
- loadNibSection:(const char *)sectionName owner:anOwner;

/* Journaling. */
- (BOOL)isJournalable;
- setJournalable:(BOOL)newStatus;
- slaveJournaler;
- masterJournaler;
@end

/* The Windows menu. */
@interface Application (WindowsMenu)
- windowsMenu;
- setWindowsMenu:(id)menu;
- arrangeInFront:sender;
- removeWindowsItem:(id)win;
- addWindowsItem:(id)win title:(const char *)aString filename:(BOOL)isFilename;
- changeWindowsItem:(id)win title:(const char *)aString filename:(BOOL)isFilename;
- updateWindowsItem:(id)win;
- miniaturizeAll:sender;
@end

/* The Services menu. */
@interface Application (ServicesMenu)
- servicesMenu;
- setServicesMenu:aMenu;
- registerServicesMenuSendTypes:(const char *const *)sendTypes
                 andReturnTypes:(const char *const *)returnTypes;
@end

/* The alpha of imported images. */
@interface Application (NXAlphaImport)
- setImportAlpha:(BOOL)flag;
- (BOOL)doesImportAlpha;
@end

/* The messages that the application sends to its delegate. */
@interface Object (ApplicationDelegate)
- appWillInit:sender;
- appDidInit:sender;
- appDidHide:sender;
- appDidUnhide:sender;
- appDidBecomeActive:sender;
- appDidResignActive:sender;
- appDidUpdate:sender;
- appWillUpdate:sender;
- appWillTerminate:sender;
- (BOOL)appAcceptsAnotherFile:sender;
- (int)app:sender openFile:(const char *)filename type:(const char *)aType;
- (int)app:sender openTempFile:(const char *)filename type:(const char *)aType;
@end

/* The messages for the services. */
@interface Object (NXServicesRequests)
- (BOOL)writeSelectionToPasteboard:pboard types:(NXAtom *)types;
- readSelectionFromPasteboard:pboard;
@end

/* A message that the event loop sends after a delay. */
@interface Object (DelayedPerform)
- perform:(SEL)aSelector with:anArg afterDelay:(int)ms cancelPrevious:(BOOL)flag;
@end

/* The message that an object gets after an interface file loads. */
@interface Object (NXNibNotification)
- awakeFromNib;
@end

#endif /* APPLICATION_H */
