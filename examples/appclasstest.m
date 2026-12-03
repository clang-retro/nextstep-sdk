/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * appclasstest: test the core classes of the Application Kit
 * (libappkit.a): Application, Responder, View, Window, Panel,
 * Pasteboard and NXCursor. The drawing goes to a stream context, and
 * the test examines the PostScript text. The events come from
 * DPSPostEvent. Build it with -lappkit -ldpsclient.
 */
#import <appkit/Application.h>
#import <appkit/NXCursor.h>
#import <appkit/Panel.h>
#import <appkit/Pasteboard.h>
#import <appkit/View.h>
#import <appkit/Window.h>
#import <appkit/color.h>
#import <appkit/graphics.h>
#import <dpsclient/dpsNeXT.h>
#import <dpsclient/wraps.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static int checks, failures;

/* Counts a check and prints the line of a check that fails. */
#define CHECK(e)                                                                                   \
    do {                                                                                           \
        checks++;                                                                                  \
        if (!(e)) {                                                                                \
            failures++;                                                                            \
            printf("FAIL line %d: %s\n", __LINE__, #e);                                            \
        }                                                                                          \
    } while (0)

static NXStream *psout;
static DPSContext ctxt;

/* Returns YES if the PostScript text since the last call contains s.
 * Then clears the text. */
static BOOL
ps_has(const char *s)
{
    char *buf;
    int len, max;
    BOOL found;

    DPSFlushContext(ctxt);
    NXPutc(psout, 0);
    NXGetMemoryBuffer(psout, &buf, &len, &max);
    found = strstr(buf, s) != NULL;
    NXSeek(psout, 0, NX_FROMSTART);
    return found;
}

/* Posts an event to the queue of the context. */
static void
post(int type, unsigned window, float x, float y, int flags, int code)
{
    NXEvent e;

    memset(&e, 0, sizeof(e));
    e.type = type;
    e.window = window;
    e.location.x = x;
    e.location.y = y;
    e.flags = flags;
    e.ctxt = ctxt;
    if (type == NX_KEYDOWN || type == NX_KEYUP)
        e.data.key.charCode = code;
    else
        e.data.compound.subtype = code;
    DPSPostEvent(&e, 0);
}

static int appDefined, inits, mouseDowns, keyDowns, actions, draws, closes, provides, changed;
static NXPoint lastMouse;

/* The application subclass of the test: an NX_APPDEFINED event stops
 * the event loop. */
@interface TestApp : Application
@end

@implementation TestApp
/* Counts the event and stops the loop. */
- applicationDefined:(NXEvent *)theEvent
{
    appDefined++;
    [self stop:self];
    return self;
}
@end

/* A view that records its events and its drawing. */
@interface TestView : View
- testAction:sender;
@end

@implementation TestView
/* Records the drawing and draws a rectangle. */
- drawSelf:(const NXRect *)rects :(int)rectCount
{
    draws++;
    PSsetgray(NX_BLACK);
    NXRectFill(&bounds);
    return self;
}

/* Records the mouse location in the view. */
- mouseDown:(NXEvent *)theEvent
{
    mouseDowns++;
    lastMouse = theEvent->location;
    [self convertPoint:&lastMouse fromView:nil];
    return self;
}

/* Records a key. */
- keyDown:(NXEvent *)theEvent
{
    keyDowns++;
    return self;
}

/* The view can get the keys. */
- (BOOL)acceptsFirstResponder
{
    return YES;
}

/* Records an action. */
- testAction:sender
{
    actions++;
    return self;
}
@end

/* The delegate of the application and of the windows. */
@interface Delegate : Object
@end

@implementation Delegate
/* Counts the first message of run. */
- appWillInit:sender
{
    inits++;
    return self;
}

/* Counts the second message of run. */
- appDidInit:sender
{
    inits += 10;
    return self;
}

/* Counts the windows that close. */
- windowWillClose:sender
{
    closes++;
    return self;
}

/* Stops terminate:. */
- appWillTerminate:sender
{
    return nil;
}
@end

/* An object that stops or aborts the modal loop. */
@interface Stopper : Object
- stopIt:sender;
- abortIt:sender;
@end

@implementation Stopper
/* Stops the modal loop with the code 42. */
- stopIt:sender
{
    [NXApp stopModal:42];
    return self;
}

/* Aborts the modal loop. */
- abortIt:sender
{
    [NXApp abortModal];
    return self;
}
@end

/* The owner of a pasteboard. It gives the data of a type on request. */
@interface PbOwner : Object
@end

@implementation PbOwner
/* Writes the data that the pasteboard asks for. */
- pasteboard:sender provideData:(NXAtom)type
{
    provides++;
    [sender writeType:type data:"late" length:4];
    return self;
}

/* Records that an other owner declared types. */
- pasteboardChangedOwner:sender
{
    changed++;
    return self;
}
@end

/* Tests the application object, the windows, the views and the events. */
static void
check_app(void)
{
    NXRect r = {{100, 100}, {200, 150}}, vr = {{10, 20}, {50, 40}};
    Delegate *d = [[Delegate alloc] init];
    Window *w;
    TestView *v;
    Panel *p;
    Stopper *s = [[Stopper alloc] init];
    const char *name;
    int *nums, count;

    CHECK([TestApp new] == NXApp);
    CHECK([TestApp new] == NXApp);
    CHECK([NXApp context] == ctxt);
    name = [NXApp appName];
    CHECK(name && strncmp(name, "appclasstest", 12) == 0);
    [NXApp setDelegate:d];
    CHECK(NXArrow != nil && NXIBeam != nil);

    w = [[Window alloc] initContent:&r
                              style:NX_TITLEDSTYLE
                            backing:NX_BUFFERED
                         buttonMask:NX_CLOSEBUTTONMASK
                              defer:NO];
    CHECK(w != nil && [w windowNum] > 0);
    CHECK([NXApp findWindow:[w windowNum]] == w);
    CHECK(![w isVisible]);
    v = [[TestView alloc] initFrame:&vr];
    [[w contentView] addSubview:v];
    [w setDelegate:d];
    ps_has("");
    [w makeKeyAndOrderFront:nil];
    CHECK([w isVisible]);
    CHECK([NXApp keyWindow] == w);
    CHECK([NXApp mainWindow] == w);
    CHECK(draws == 1);
    CHECK(ps_has("rectfill"));
    [NXApp getWindowNumbers:&nums count:&count];
    CHECK(count == 1 && nums && nums[0] == [w windowNum]);
    free(nums);

    /* The event loop: a mouse-down in the view, a key, then the event
     * that stops the loop. */
    CHECK([w makeFirstResponder:v] == w);
    CHECK([w firstResponder] == v);
    post(NX_LMOUSEDOWN, [w windowNum], 25, 30, 0, 0);
    post(NX_KEYDOWN, [w windowNum], 0, 0, 0, 'a');
    post(NX_APPDEFINED, 0, 0, 0, 0, 7);
    [NXApp run];
    CHECK(inits == 11);
    CHECK(appDefined == 1);
    CHECK(mouseDowns == 1);
    CHECK(lastMouse.x == 15 && lastMouse.y == 10);
    CHECK(keyDowns == 1);
    CHECK(![NXApp isRunning]);

    /* Command-period sets the abort flag. */
    NXResetUserAbort();
    post(NX_KEYDOWN, [w windowNum], 0, 0, NX_COMMANDMASK, '.');
    post(NX_APPDEFINED, 0, 0, 0, 0, 0);
    [NXApp run];
    CHECK(NXUserAborted());
    NXResetUserAbort();
    CHECK(!NXUserAborted());
    CHECK(inits == 11);

    /* Actions with no target go to the first responder. */
    CHECK([NXApp calcTargetForAction:@selector(testAction:)] == v);
    CHECK([NXApp sendAction:@selector(testAction:) to:nil from:nil]);
    CHECK(actions == 1);
    CHECK(![NXApp sendAction:@selector(noSuchAction:) to:nil from:nil]);
    CHECK([NXApp calcTargetForAction:@selector(appWillInit:)] == d);

    /* A modal panel: other windows get no events, and the loop returns
     * the code of stopModal:. */
    p = [[Panel alloc] init];
    CHECK(![p worksWhenModal]);
    post(NX_LMOUSEDOWN, [w windowNum], 25, 30, 0, 0);
    [s perform:@selector(stopIt:) with:nil afterDelay:10 cancelPrevious:YES];
    CHECK([NXApp runModalFor:p] == 42);
    CHECK(mouseDowns == 1);
    CHECK([NXApp keyWindow] == p);
    [s perform:@selector(abortIt:) with:nil afterDelay:5 cancelPrevious:YES];
    CHECK([NXApp runModalFor:p] == NX_RUNABORTED);

    /* hide: and unhide: take the windows off the screen and back. */
    [NXApp hide:nil];
    CHECK([NXApp isHidden] && ![w isVisible] && ![p isVisible]);
    [NXApp unhide:nil];
    CHECK(![NXApp isHidden] && [w isVisible] && [p isVisible]);

    /* close tells the delegate. A window is not freed by default. */
    [w close];
    CHECK(closes == 1 && ![w isVisible]);
    CHECK([NXApp findWindow:[w windowNum]] == w);
    [p close];

    /* The delegate stops terminate:. */
    CHECK([NXApp terminate:nil] == NXApp);
    CHECK([NXApp loadNibSection:"x.nib" owner:NXApp] == nil);
}

/* Tests the pasteboards. */
static void
check_pboard(void)
{
    Pasteboard *pb = [Pasteboard newName:"TestPboard"];
    PbOwner *o1 = [[PbOwner alloc] init], *o2 = [[PbOwner alloc] init];
    const char *types[] = {NXAsciiPboardType, NXTabularTextPboardType};
    const char *want[] = {NXRTFPboardType, "NeXT tabular text pasteboard type", NULL};
    char *data;
    int len, count;
    NXStream *st;
    NXColor c;

    CHECK([Pasteboard newName:"TestPboard"] == pb);
    CHECK([Pasteboard new] == [Pasteboard newName:NXGeneralPboard]);
    CHECK(strcmp([pb name], "TestPboard") == 0);
    count = [pb declareTypes:types num:2 owner:o1];
    CHECK(count == [pb changeCount] && count > 0);
    CHECK([pb writeType:NXAsciiPboardType data:"hello" length:5] == pb);
    CHECK([pb writeType:NXRTFPboardType data:"x" length:1] == nil);
    CHECK([pb types][0] == NXUniqueString(NXAsciiPboardType) && [pb types][2] == NULL);
    CHECK([pb findAvailableTypeFrom:want num:0] == NXUniqueString(NXTabularTextPboardType));
    CHECK([pb readType:NXAsciiPboardType data:&data length:&len] == pb);
    CHECK(len == 5 && memcmp(data, "hello", 5) == 0);
    [pb deallocatePasteboardData:data length:len];
    CHECK(provides == 0);
    CHECK([pb readType:NXTabularTextPboardType data:&data length:&len] == pb);
    CHECK(provides == 1 && len == 4 && memcmp(data, "late", 4) == 0);
    [pb deallocatePasteboardData:data length:len];
    st = [pb readTypeToStream:NXAsciiPboardType];
    CHECK(st && NXGetc(st) == 'h');
    if (st)
        NXCloseMemory(st, NX_FREEBUFFER);
    CHECK([pb declareTypes:&types[1] num:1 owner:o2] == count + 1);
    CHECK(changed == 1);
    CHECK([pb readType:NXAsciiPboardType data:&data length:&len] == nil);

    /* A color, and the contents of a file. */
    types[0] = NXColorPboardType;
    [pb declareTypes:types num:1 owner:nil];
    NXWriteColorToPasteboard(pb, NXConvertRGBToColor(0.25, 0.5, 0.75));
    c = NXReadColorFromPasteboard(pb);
    CHECK(NXEqualColor(c, NXConvertRGBToColor(0.25, 0.5, 0.75)));
    {
        FILE *f = fopen("pbtest.txt", "w");
        char *out;
        if (f) {
            fputs("file data", f);
            fclose(f);
        }
        CHECK([pb writeFileContents:"pbtest.txt"]);
        CHECK([pb findAvailableTypeFrom:&NXFileContentsPboardType num:1] != NULL);
        out = [pb readFileContentsType:NULL toFile:"pbtest2.txt"];
        CHECK(out && strcmp(out, "pbtest2.txt") == 0);
        free(out);
        f = fopen("pbtest2.txt", "r");
        CHECK(f != NULL);
        if (f) {
            char line[32] = "";
            fgets(line, sizeof(line), f);
            CHECK(strcmp(line, "file data") == 0);
            fclose(f);
        }
        unlink("pbtest.txt");
        unlink("pbtest2.txt");
    }
    [pb freeGlobally];
    CHECK([Pasteboard newName:"TestPboard"] != nil);
}

/* Tests the cursor stack. */
static void
check_cursor(void)
{
    NXCursor *c = [[NXCursor alloc] init];
    NXPoint spot = {3, 4}, got;

    [NXArrow set];
    CHECK([NXCursor currentCursor] == NXArrow);
    [c setHotSpot:&spot];
    [c getHotSpot:&got];
    CHECK(got.x == 3 && got.y == 4);
    [c push];
    CHECK([NXCursor currentCursor] == c);
    [NXIBeam push];
    CHECK([NXCursor currentCursor] == NXIBeam);
    [NXCursor pop];
    CHECK([NXCursor currentCursor] == c);
    [c pop];
    CHECK([NXCursor currentCursor] == NXArrow);
    [c setOnMouseEntered:YES];
    [c mouseEntered:NULL];
    CHECK([NXCursor currentCursor] == c);
    [c mouseExited:NULL];
    CHECK([NXCursor currentCursor] == c);
}

/* Runs the tests. */
int
main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    psout = NXOpenMemory(NULL, 0, NX_READWRITE);
    ctxt = DPSCreateStreamContext(psout, 0, dps_ascii, dps_strings, NULL);
    DPSSetContext(ctxt);
    check_app();
    check_pboard();
    check_cursor();
    printf("appclasstest: %d of %d checks passed\n", checks - failures, checks);
    return failures != 0;
}
