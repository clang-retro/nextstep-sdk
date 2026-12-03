/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Application: the event loops, the modal sessions, the actions and the
 * windows of the program. There is no window server: the events come
 * from the event queue of dpsclient (DPSPostEvent puts an event in it),
 * and the windows are in memory.
 */
#import "appkitpriv.h"
#import <appkit/NXCursor.h>
#import <appkit/Window.h>
#import <appkit/errors.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

extern char **NXArgv;

/* An object that can get the messages of a delegate. */
@interface Object (_NXAppDelegateCalls)
- validRequestorForSendType:(NXAtom)sendType andReturnType:(NXAtom)returnType;
@end

@implementation Application

/* Make the application object, one time only. NXApp keeps it. */
+ new
{
    if (!NXApp)
        NXApp = [[self alloc] init];
    return NXApp;
}

/* Get memory for the application object. */
+ allocFromZone:(NXZone *)zone
{
    return [super allocFromZone:zone];
}

/* Get memory for the application object. */
+ alloc
{
    return [super alloc];
}

/* Set the names, the context and the screen of the application. */
- init
{
    static char host[256];
    const char *path, *slash;
    const NXScreen *screen = _NXMainScreen();

    [super init];
    path = NXArgv && NXArgv[0] ? NXArgv[0] : "a.out";
    slash = strrchr(path, '/');
    appName = strdup(slash ? slash + 1 : path);
    if (!host[0] && gethostname(host, sizeof(host) - 1) != 0)
        strcpy(host, "localhost");
    hostName = host;
    context = DPSGetCurrentContext();
    contextNum = 0;
    if (NXProcessID == 0)
        NXProcessID = getpid();
    screenSize = screen->screenBounds.size;
    windowList = _NXWindowList();
    _freelist = [[List alloc] init];
    _modalCode = NX_RUNCONTINUES;
    appFlags.active = YES;
    [NXCursor class];
    if (!NXApp)
        NXApp = self;
    return self;
}

/* Free the application object. */
- free
{
    [_freelist free];
    free(appName);
    free(hiddenList);
    if (NXApp == self)
        NXApp = nil;
    return [super free];
}

/* Set the delegate. */
- setDelegate:anObject
{
    delegate = anObject;
    return self;
}

/* Return the delegate. */
- delegate
{
    return delegate;
}

/* Return the Display PostScript context (NULL if there is none). */
- (DPSContext)context
{
    return context;
}

/* Return the name of the program (the last part of argv[0]). */
- (const char *)appName
{
    return appName;
}

/* Return the name of the host of the window server. */
- (const char *)hostName
{
    return hostName;
}

/* Return the languages of the user, in order. */
- (const char *const *)systemLanguages
{
    static const char *const langs[] = {"English", NULL};
    return langs;
}

/* Return the reply port. There is no window server: PORT_NULL. */
- (port_t)replyPort
{
    return replyPort;
}

/* Return the name of the port of the listener (the program name). */
- (const char *)appListenerPortName
{
    return appName;
}

/* Return the listener. */
- appListener
{
    return appListener;
}

/* Set the listener. */
- setAppListener:aListener
{
    appListener = aListener;
    return self;
}

/* Return the speaker. */
- appSpeaker
{
    return appSpeaker;
}

/* Set the speaker. */
- setAppSpeaker:aSpeaker
{
    appSpeaker = aSpeaker;
    return self;
}

/* Send a message with one argument to the delegate, if it responds. */
- _tellDelegate:(SEL)aSelector
{
    if (delegate && [delegate respondsTo:aSelector])
        [delegate perform:aSelector with:self];
    return self;
}

/* Hide the windows of the application. */
- hide:sender
{
    List *list = _NXWindowList();
    int i, n = (int)[list count];

    if (appFlags.hidden)
        return self;
    free(hiddenList);
    hiddenList = malloc((n ? n : 1) * sizeof(int));
    hiddenCount = 0;
    for (i = 0; i < n; i++) {
        Window *w = [list objectAt:i];
        if (hiddenList && [w isVisible])
            hiddenList[hiddenCount++] = [w windowNum];
    }
    for (i = 0; i < hiddenCount; i++)[[self findWindow:hiddenList[i]] orderOut:self]
        ;
    appFlags.hidden = YES;
    return [self _tellDelegate:@selector(appDidHide:)];
}

/* Show the hidden windows again and activate the application. */
- unhide:sender
{
    [self unhideWithoutActivation:sender];
    [self activateSelf:NO];
    return self;
}

/* Show the hidden windows again. The last window goes to the front
 * first, so that the order does not change. */
- unhideWithoutActivation:sender
{
    int i;

    if (!appFlags.hidden)
        return self;
    for (i = hiddenCount - 1; i >= 0; i--)[[self findWindow:hiddenList[i]] orderFront:self]
        ;
    hiddenCount = 0;
    appFlags.hidden = NO;
    return [self _tellDelegate:@selector(appDidUnhide:)];
}

/* Show the hidden windows again. Return 0. */
- (int)unhide
{
    [self unhide:self];
    return 0;
}

/* Return YES if the application is hidden. */
- (BOOL)isHidden
{
    return appFlags.hidden;
}

/* Return YES if the application is active. */
- (BOOL)isActive
{
    return appFlags.active;
}

/* Return YES if the main event loop runs. */
- (BOOL)isRunning
{
    return running > 0;
}

/* Return the context number of the active application. */
- (int)activeApp
{
    return appFlags.active ? contextNum : 0;
}

/* Make the application not active. */
- deactivateSelf
{
    if (appFlags.active)
        [self resignActiveApp];
    return self;
}

/* Make the application active. Return the context number of the
 * application that was active before (0: none). */
- (int)activateSelf:(BOOL)flag
{
    int old = appFlags.active ? contextNum : 0;

    (void)flag;
    if (!appFlags.active)
        [self becomeActiveApp];
    return old;
}

/* Make the application of the context active. Only this application is
 * known. Return the old active context number. */
- (int)activate:(int)contextNumber
{
    (void)contextNumber;
    return [self activateSelf:YES];
}

/* Record that the application is active, and tell the delegate. */
- becomeActiveApp
{
    appFlags.active = YES;
    return [self _tellDelegate:@selector(appDidBecomeActive:)];
}

/* Record that the application is not active, and tell the delegate. */
- resignActiveApp
{
    appFlags.active = NO;
    return [self _tellDelegate:@selector(appDidResignActive:)];
}

/* Find the window that has the window number, or nil. */
- findWindow:(int)windowNum
{
    List *list = _NXWindowList();
    unsigned i, n = [list count];

    for (i = 0; i < n; i++) {
        Window *w = [list objectAt:i];
        if ([w windowNum] == windowNum)
            return w;
    }
    return nil;
}

/* Return the view that has the focus, or nil. */
- focusView
{
    return [_NXFocusStack() lastObject];
}

/* Return the main window, or nil. */
- mainWindow
{
    return mainWindow;
}

/* Return the key window, or nil. */
- keyWindow
{
    return keyWindow;
}

/* Return the list of the windows, front to back. Do not change it. */
- windowList
{
    return _NXWindowList();
}

/* Get the numbers of the visible windows, front to back. The list is
 * from malloc. Free it with free. */
- getWindowNumbers:(int **)list count:(int *)winCount
{
    List *wl = _NXWindowList();
    unsigned i, n = [wl count];
    int *out = malloc((n ? n : 1) * sizeof(int)), count = 0;

    for (i = 0; out && i < n; i++) {
        Window *w = [wl objectAt:i];
        if ([w isVisible])
            out[count++] = [w windowNum];
    }
    if (list)
        *list = out;
    else
        free(out);
    if (winCount)
        *winCount = count;
    return self;
}

/* Send aSelector to each window, front to back (flag YES) or back to
 * front. Stop at the first window that returns an object, and return
 * that window. Else return nil. */
- makeWindowsPerform:(SEL)aSelector inOrder:(BOOL)flag
{
    List *copy = [_NXWindowList() copy];
    unsigned i, n = [copy count];
    id found = nil;

    for (i = 0; i < n && !found; i++) {
        Window *w = [copy objectAt:flag ? i : n - 1 - i];
        if ([w respondsTo:aSelector] && [w perform:aSelector])
            found = w;
    }
    [copy free];
    return found;
}

/* Send update to each visible window. Tell the delegate before and
 * after. */
- updateWindows
{
    List *list = _NXWindowList();
    unsigned i;

    [self _tellDelegate:@selector(appWillUpdate:)];
    for (i = 0; i < [list count]; i++) {
        Window *w = [list objectAt:i];
        if ([w isVisible])
            [w update];
    }
    return [self _tellDelegate:@selector(appDidUpdate:)];
}

/* Send updateWindows after each event (flag YES). */
- setAutoupdate:(BOOL)flag
{
    appFlags.autoupdate = flag;
    return self;
}

/* Keep the window order for the current mouse-down event. There is no
 * window server: this does nothing. */
- preventWindowOrdering
{
    return self;
}

/* Return the window of the application icon (nil: there is none). */
- appIcon
{
    return _appIcon;
}

/* Get the screens. There is one screen. */
- getScreens:(const NXScreen **)list count:(int *)count
{
    if (list)
        *list = _NXMainScreen();
    if (count)
        *count = 1;
    return self;
}

/* Return the main screen. */
- (const NXScreen *)mainScreen
{
    return _NXMainScreen();
}

/* Return the screen with the most colors: the main screen. */
- (const NXScreen *)colorScreen
{
    return _NXMainScreen();
}

/* Get the size of the screen. */
- getScreenSize:(NXSize *)theSize
{
    if (theSize)
        *theSize = screenSize;
    return self;
}

/* Free the objects that delayedFree: recorded. */
- _doFrees
{
    while ([_freelist count]) {
        id obj = [_freelist removeLastObject];
        [obj free];
    }
    return self;
}

/* Get the events and send them to the windows until stop: or
 * terminate:. The first time, send appWillInit: and appDidInit: to the
 * delegate. */
- run
{
    if (!appFlags.didInit) {
        appFlags.didInit = YES;
        [self _tellDelegate:@selector(appWillInit:)];
        [self _tellDelegate:@selector(appDidInit:)];
    }
    appFlags.stopped = NO;
    running++;
    while (!appFlags.stopped) {
        NXEvent *e = [self getNextEvent:NX_ALLEVENTS waitFor:NX_FOREVER threshold:NX_BASETHRESHOLD];
        if (e)
            [self sendEvent:e];
        [self _doFrees];
        if (appFlags.autoupdate)
            [self updateWindows];
    }
    running--;
    appFlags.stopped = NO;
    return self;
}

/* Run a modal loop for the window until stopModal, stopModal: or
 * abortModal. Return the code of stopModal: (NX_RUNSTOPPED for
 * stopModal, NX_RUNABORTED for abortModal). */
- (int)runModalFor:theWindow
{
    NXModalSession session;
    volatile int result = NX_RUNCONTINUES;

    [self beginModalSession:&session for:theWindow];
    NX_DURING
    {
        while (_modalCode == NX_RUNCONTINUES) {
            NXEvent *e = [self getNextEvent:NX_ALLEVENTS
                                    waitFor:NX_FOREVER
                                  threshold:NX_MODALRESPTHRESHOLD];
            if (e)
                [self sendEvent:e];
            [self _doFrees];
        }
        result = _modalCode;
    }
    NX_HANDLER
    {
        if (NXLocalHandler.code != NX_abortModal) {
            [self endModalSession:&session];
            NX_RERAISE();
        }
        result = NX_RUNABORTED;
    }
    NX_ENDHANDLER
    [self endModalSession:&session];
    return result;
}

/* Put a null event in the queue, so that a loop that waits for an event
 * (for example after a timed entry stopped it) sees the stop. The loops
 * ignore null events. */
static void
wake_loop(DPSContext context)
{
    NXEvent e;

    memset(&e, 0, sizeof(e));
    e.type = NX_NULLEVENT;
    e.ctxt = context;
    DPSPostEvent(&e, 1);
}

/* Stop the main event loop, or the modal loop if one runs. */
- stop:sender
{
    (void)sender;
    if (_session)
        return [self stopModal];
    appFlags.stopped = YES;
    wake_loop(context);
    return self;
}

/* Stop the modal loop: it returns NX_RUNSTOPPED. */
- stopModal
{
    return [self stopModal:NX_RUNSTOPPED];
}

/* Stop the modal loop: it returns returnCode. */
- stopModal:(int)returnCode
{
    if (_session) {
        _modalCode = returnCode;
        wake_loop(context);
    }
    return self;
}

/* Stop the modal loop at once with the exception NX_abortModal. The
 * loop returns NX_RUNABORTED. */
- (void)abortModal
{
    NX_RAISE(NX_abortModal, 0, 0);
}

/* Start a modal session for the window. If session is NULL, the
 * session is in memory from malloc, and endModalSession: frees it. */
- (NXModalSession *)beginModalSession:(NXModalSession *)session for:theWindow
{
    BOOL freeMe = NO;

    if (!session) {
        session = malloc(sizeof(*session));
        if (!session)
            return NULL;
        freeMe = YES;
    }
    memset(session, 0, sizeof(*session));
    session->app = self;
    session->window = theWindow;
    session->prevSession = _session;
    session->oldRunningCount = running;
    session->freeMe = freeMe;
    session->winNum = theWindow ? [theWindow windowNum] : 0;
    session->ctxt = context;
    session->reserved2 = _modalCode;
    _session = session;
    _modalCode = NX_RUNCONTINUES;
    if (theWindow)
        [theWindow makeKeyAndOrderFront:self];
    return session;
}

/* Send the events that are in the queue now. Return NX_RUNCONTINUES if
 * the session must continue, or the stop code. */
- (int)runModalSession:(NXModalSession *)session
{
    volatile int result = NX_RUNCONTINUES;

    if (!session || session != _session)
        return NX_RUNCONTINUES;
    NX_DURING
    {
        for (;;) {
            NXEvent *e = [self getNextEvent:NX_ALLEVENTS
                                    waitFor:0.0
                                  threshold:NX_MODALRESPTHRESHOLD];
            if (!e)
                break;
            [self sendEvent:e];
            [self _doFrees];
            if (_modalCode != NX_RUNCONTINUES)
                break;
        }
        result = _modalCode;
    }
    NX_HANDLER
    {
        if (NXLocalHandler.code != NX_abortModal)
            NX_RERAISE();
        result = NX_RUNABORTED;
    }
    NX_ENDHANDLER
    return result;
}

/* End a modal session. */
- endModalSession:(NXModalSession *)session
{
    if (!session)
        return self;
    if (_session == session) {
        _session = session->prevSession;
        _modalCode = session->reserved2;
    }
    if (session->freeMe)
        free(session);
    return self;
}

/* Stop the program. The delegate can stop it: appWillTerminate:
 * returns nil. */
- terminate:sender
{
    (void)sender;
    if (delegate && [delegate respondsTo:@selector(appWillTerminate:)] &&
        ![delegate appWillTerminate:self])
        return self;
    [self _doFrees];
    exit(0);
}

/* Get the next event that agrees with mask. Wait timeout seconds. Only
 * the timed entries with a priority of level or more run. Return NULL
 * if there is no event. */
- (NXEvent *)getNextEvent:(int)mask waitFor:(double)timeout threshold:(int)level
{
    return NXGetOrPeekEvent(context, &currentEvent, mask, timeout, level, 0);
}

/* Look at the next event, but keep it in the queue. */
- (NXEvent *)peekNextEvent:(int)mask
                      into:(NXEvent *)eventPtr
                   waitFor:(float)timeout
                 threshold:(int)level
{
    return NXGetOrPeekEvent(context, eventPtr, mask, timeout, level, 1);
}

/* Get the next event. Wait until there is one. */
- (NXEvent *)getNextEvent:(int)mask
{
    return [self getNextEvent:mask waitFor:NX_FOREVER threshold:NX_MODALRESPTHRESHOLD];
}

/* Get the next event if there is one now, else return NULL. */
- (NXEvent *)peekAndGetNextEvent:(int)mask
{
    return [self getNextEvent:mask waitFor:0.0 threshold:NX_MODALRESPTHRESHOLD];
}

/* Look at the next event if there is one now. */
- (NXEvent *)peekNextEvent:(int)mask into:(NXEvent *)eventPtr
{
    return [self peekNextEvent:mask into:eventPtr waitFor:0.0 threshold:NX_MODALRESPTHRESHOLD];
}

/* Return the last event that getNextEvent: got. */
- (NXEvent *)currentEvent
{
    return &currentEvent;
}

/* Send an event to the correct object. Command-period sets the abort
 * flag. The key events go to the key window. The other window events
 * go to the window of the event, if no modal session stops them. */
- sendEvent:(NXEvent *)theEvent
{
    Window *w;

    if (!theEvent)
        return self;
    switch (theEvent->type) {
    case NX_KEYDOWN:
        if ((theEvent->flags & NX_COMMANDMASK) && theEvent->data.key.charCode == '.') {
            _NXUserAbortFlag = YES;
            if (_session)
                [self abortModal];
            return self;
        }
        if (theEvent->flags & NX_COMMANDMASK) {
            if (keyWindow && [keyWindow commandKey:theEvent])
                return self;
            if (_mainMenu && [_mainMenu respondsTo:@selector(commandKey:)])
                [_mainMenu commandKey:theEvent];
            return self;
        }
        if (keyWindow)
            [keyWindow sendEvent:theEvent];
        return self;
    case NX_KEYUP:
    case NX_FLAGSCHANGED:
        if (keyWindow)
            [keyWindow sendEvent:theEvent];
        return self;
    case NX_APPDEFINED:
        return [self applicationDefined:theEvent];
    case NX_SYSDEFINED:
        if (theEvent->data.compound.subtype == NX_POWEROFF)
            return [self powerOff:theEvent];
        return self;
    case NX_KITDEFINED:
        if (theEvent->data.compound.subtype == NX_APPACT)
            return [self becomeActiveApp];
        if (theEvent->data.compound.subtype == NX_APPDEACT)
            return [self resignActiveApp];
        break;
    default:
        break;
    }
    if (theEvent->type == NX_NULLEVENT)
        return self;
    w = [self findWindow:theEvent->window];
    if (w && [self _isModalFor:w])
        [w sendEvent:theEvent];
    return self;
}

/* The power goes off. With no window server, nothing occurs. */
- powerOff:(NXEvent *)theEvent
{
    (void)theEvent;
    return self;
}

/* An event of type NX_APPDEFINED. Subclasses override this method. */
- applicationDefined:(NXEvent *)theEvent
{
    (void)theEvent;
    return self;
}

/* A right mouse-down event: give it to the main menu. */
- rightMouseDown:(NXEvent *)theEvent
{
    if (_mainMenu && [_mainMenu respondsTo:@selector(rightMouseDown:)])
        [_mainMenu rightMouseDown:theEvent];
    return self;
}

/* Send the action to the target. A nil target means the object that
 * calcTargetForAction: finds. Return YES if an object got the action. */
- (BOOL)sendAction:(SEL)theAction to:theTarget from:sender
{
    if (!theAction)
        return NO;
    if (!theTarget)
        theTarget = [self calcTargetForAction:theAction];
    if (!theTarget || ![theTarget respondsTo:theAction])
        return NO;
    [theTarget perform:theAction with:sender];
    return YES;
}

/* Return the first object in the responder chain of the window that
 * responds to theAction, or nil. */
static id
target_in_window(Window *w, SEL theAction)
{
    id r, d;

    if (!w)
        return nil;
    for (r = [w firstResponder]; r; r = [r nextResponder])
        if ([r respondsTo:theAction])
            return r;
    if ([w respondsTo:theAction])
        return w;
    d = [w delegate];
    if (d && [d respondsTo:theAction])
        return d;
    return nil;
}

/* Find the object that gets an action with a nil target: the responder
 * chain of the key window, the key window and its delegate, then the
 * same for the main window, then the application and its delegate. */
- calcTargetForAction:(SEL)theAction
{
    id t;

    if ((t = target_in_window(keyWindow, theAction)))
        return t;
    if (mainWindow != keyWindow && (t = target_in_window(mainWindow, theAction)))
        return t;
    if ([self respondsTo:theAction])
        return self;
    if (delegate && [delegate respondsTo:theAction])
        return delegate;
    return nil;
}

/* Perform the action if the application or its delegate responds. */
- (BOOL)tryToPerform:(SEL)anAction with:anObject
{
    if ([super tryToPerform:anAction with:anObject])
        return YES;
    if (delegate && [delegate respondsTo:anAction]) {
        [delegate perform:anAction with:anObject];
        return YES;
    }
    return NO;
}

/* Find the object that can send and get the types for a service: the
 * delegate, if it responds. Else nil. */
- validRequestorForSendType:(NXAtom)sendType andReturnType:(NXAtom)returnType
{
    if (delegate && delegate != self &&
        [delegate respondsTo:@selector(validRequestorForSendType:andReturnType:)])
        return [delegate validRequestorForSendType:sendType andReturnType:returnType];
    return nil;
}

/* Free the object after the current event. */
- delayedFree:theObject
{
    if (theObject)
        [_freelist addObjectIfAbsent:theObject];
    return self;
}

/* Give a file to the delegate (app:openFile:type: or
 * app:openTempFile:type:). Set *flag to YES if the delegate opened it.
 * Return 0. */
static int
open_file(Application *app, id delegate, const char *fullPath, int *flag, BOOL temp)
{
    SEL sel = temp ? @selector(app:openTempFile:type:) : @selector(app:openFile:type:);
    const char *dot, *slash, *type = "";
    int ok = NO;

    if (fullPath) {
        dot = strrchr(fullPath, '.');
        slash = strrchr(fullPath, '/');
        if (dot && (!slash || dot > slash))
            type = dot + 1;
    }
    if (delegate && [delegate respondsTo:sel])
        ok = temp ? [delegate app:app openTempFile:fullPath type:type]
                  : [delegate app:app openFile:fullPath type:type];
    if (flag)
        *flag = ok ? YES : NO;
    return 0;
}

/* Open a file from the Workspace Manager. */
- (int)openFile:(const char *)fullPath ok:(int *)flag
{
    return open_file(self, delegate, fullPath, flag, NO);
}

/* Open a temporary file from the Workspace Manager. */
- (int)openTempFile:(const char *)fullPath ok:(int *)flag
{
    return open_file(self, delegate, fullPath, flag, YES);
}

/* Set the main menu. */
- setMainMenu:aMenu
{
    _mainMenu = aMenu;
    return self;
}

/* Return the main menu. */
- mainMenu
{
    return _mainMenu;
}

/* Return the print information (nil until setPrintInfo:). */
- printInfo
{
    return _printInfo;
}

/* Set the print information. */
- setPrintInfo:info
{
    _printInfo = info;
    return self;
}

/* Show the page layout panel. There is no panel: this does nothing. */
- runPageLayout:sender
{
    return self;
}

/* Show the color panel. There is no panel: this does nothing. */
- orderFrontColorPanel:sender
{
    return self;
}

/* Show the help panel. There is no panel: this does nothing. */
- showHelpPanel:sender
{
    return self;
}

/* Load an interface file. The SDK cannot read NeXT interface files:
 * return nil. */
- loadNibFile:(const char *)fileName owner:anOwner withNames:(BOOL)aFlag fromZone:(NXZone *)zone
{
    return nil;
}

/* Load an interface file: return nil. */
- loadNibFile:(const char *)fileName owner:anOwner withNames:(BOOL)aFlag
{
    return nil;
}

/* Load an interface file: return nil. */
- loadNibFile:(const char *)fileName owner:anOwner
{
    return nil;
}

/* Load an interface section: return nil. */
- loadNibSection:(const char *)sectionName owner:anOwner withNames:(BOOL)aFlag
{
    return nil;
}

/* Load an interface section: return nil. */
- loadNibSection:(const char *)sectionName
           owner:anOwner
       withNames:(BOOL)aFlag
        fromZone:(NXZone *)zone
{
    return nil;
}

/* Load an interface section: return nil. */
- loadNibSection:(const char *)sectionName owner:anOwner
{
    return nil;
}

/* Return YES if the events can be recorded. */
- (BOOL)isJournalable
{
    return appFlags.journalable;
}

/* Set if the events can be recorded. */
- setJournalable:(BOOL)newStatus
{
    appFlags.journalable = newStatus;
    return self;
}

/* Return the journaler that plays events (nil: there is none). */
- slaveJournaler
{
    return nil;
}

/* Return the journaler that records events (nil: there is none). */
- masterJournaler
{
    return nil;
}

@end

@implementation Application (WindowsMenu)

/* Return the Windows menu. */
- windowsMenu
{
    return _windowsMenu;
}

/* Set the Windows menu. */
- setWindowsMenu:(id)menu
{
    _windowsMenu = menu;
    return self;
}

/* Bring the visible windows to the front, in their order. */
- arrangeInFront:sender
{
    List *copy = [_NXWindowList() copy];
    int i;

    for (i = (int)[copy count] - 1; i >= 0; i--) {
        Window *w = [copy objectAt:i];
        if ([w isVisible])
            [w orderFront:sender];
    }
    [copy free];
    return self;
}

/* Remove the item of a window from the Windows menu. There is no menu
 * item: this does nothing. */
- removeWindowsItem:(id)win
{
    return self;
}

/* Add an item for a window to the Windows menu. There is no menu item:
 * this does nothing. */
- addWindowsItem:(id)win title:(const char *)aString filename:(BOOL)isFilename
{
    return self;
}

/* Change the item of a window in the Windows menu. There is no menu
 * item: this does nothing. */
- changeWindowsItem:(id)win title:(const char *)aString filename:(BOOL)isFilename
{
    return self;
}

/* Update the item of a window in the Windows menu. There is no menu
 * item: this does nothing. */
- updateWindowsItem:(id)win
{
    return self;
}

/* Make each visible window a miniwindow. */
- miniaturizeAll:sender
{
    List *copy = [_NXWindowList() copy];
    unsigned i;

    for (i = 0; i < [copy count]; i++) {
        Window *w = [copy objectAt:i];
        if ([w isVisible])
            [w miniaturize:sender];
    }
    [copy free];
    return self;
}

@end

@implementation Application (ServicesMenu)

/* Return the Services menu. */
- servicesMenu
{
    return _servicesMenu;
}

/* Set the Services menu. */
- setServicesMenu:aMenu
{
    _servicesMenu = aMenu;
    return self;
}

/* Record the types that the application can send and get. There is no
 * pasteboard server: this does nothing. */
- registerServicesMenuSendTypes:(const char *const *)sendTypes
                 andReturnTypes:(const char *const *)returnTypes
{
    return self;
}

@end

@implementation Application (NXAlphaImport)

/* Keep the alpha of imported images (flag YES). */
- setImportAlpha:(BOOL)flag
{
    appFlags.importAlpha = flag;
    return self;
}

/* Return YES if the alpha of imported images is kept. */
- (BOOL)doesImportAlpha
{
    return appFlags.importAlpha;
}

@end

@implementation Application (_NXPrivate)

/* Record the key window. The old key window gets resignKeyWindow. */
- _setKeyWindow:aWindow
{
    id old = keyWindow;

    if (old == aWindow)
        return self;
    keyWindow = aWindow;
    if (old)
        [old resignKeyWindow];
    return self;
}

/* Record the main window. The old main window gets resignMainWindow. */
- _setMainWindow:aWindow
{
    id old = mainWindow;

    if (old == aWindow)
        return self;
    mainWindow = aWindow;
    if (old)
        [old resignMainWindow];
    return self;
}

/* Return YES if the window can get events now: there is no modal
 * session, or the window is the modal window, or it works when modal. */
- (BOOL)_isModalFor:aWindow
{
    if (!_session || !_session->window || aWindow == _session->window)
        return YES;
    return [aWindow worksWhenModal];
}

@end

/* A message that waits in a timed entry. */
typedef struct _NXDelayed {
    id target;
    SEL selector;
    id arg;
    DPSTimedEntry entry;
    struct _NXDelayed *next;
} _NXDelayed;

static _NXDelayed *delayed;

/* Remove a delayed message from the list and stop its timed entry. */
static void
remove_delayed(_NXDelayed *d)
{
    _NXDelayed **p;

    for (p = &delayed; *p; p = &(*p)->next)
        if (*p == d) {
            *p = d->next;
            break;
        }
    DPSRemoveTimedEntry(d->entry);
    free(d);
}

/* The timed entry of a delayed message: send the message one time. */
static void
fire_delayed(DPSTimedEntry te, double now, void *userData)
{
    _NXDelayed *d = userData;
    id target = d->target, arg = d->arg;
    SEL sel = d->selector;

    (void)te;
    (void)now;
    remove_delayed(d);
    [target perform:sel with:arg];
}

@implementation Object (DelayedPerform)

/* Send aSelector with anArg to the receiver after ms milliseconds, from
 * the event loop. If flag is YES, first remove the messages with the
 * same receiver and selector that wait. */
- perform:(SEL)aSelector with:anArg afterDelay:(int)ms cancelPrevious:(BOOL)flag
{
    _NXDelayed *d, *next;

    if (flag)
        for (d = delayed; d; d = next) {
            next = d->next;
            if (d->target == self && d->selector == aSelector)
                remove_delayed(d);
        }
    d = calloc(1, sizeof(*d));
    if (!d)
        return nil;
    d->target = self;
    d->selector = aSelector;
    d->arg = anArg;
    d->entry = DPSAddTimedEntry(ms > 0 ? ms / 1000.0 : 0.0, fire_delayed, d, NX_MODALRESPTHRESHOLD);
    if (!d->entry) {
        free(d);
        return nil;
    }
    d->next = delayed;
    delayed = d;
    return self;
}

@end
