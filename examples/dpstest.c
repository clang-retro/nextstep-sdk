/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * dpstest: test the Display PostScript client library (libdpsclient.a).
 * Build it with -ldpsclient. The test writes PostScript language to
 * stream contexts on memory streams and examines the text.
 */
#include <dpsclient/dpsclient.h>
#include <dpsclient/dpswraps.h>
#include <dpsclient/wraps.h>
#include <stdio.h>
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

static NXStream *mem;
static int seen; /* the length of the text that take() returned */

/* Returns the text that the memory stream got after the last call. */
static const char *
take(DPSContext ctxt)
{
    static char text[4096];
    char *buf;
    int len, max;
    DPSFlushContext(ctxt);
    NXGetMemoryBuffer(mem, &buf, &len, &max);
    if (len - seen >= (int)sizeof(text))
        len = seen + sizeof(text) - 1;
    memcpy(text, buf + seen, len - seen);
    text[len - seen] = 0;
    seen = len;
    return text;
}

/* Counts a check that the new text is want, and prints a difference. */
#define CHECK_TEXT(ctxt, want)                                                                     \
    do {                                                                                           \
        const char *got_ = take(ctxt);                                                             \
        checks++;                                                                                  \
        if (strcmp(got_, want) != 0) {                                                             \
            failures++;                                                                            \
            printf("FAIL line %d:\n  got  [%s]\n  want [%s]\n", __LINE__, got_, want);             \
        }                                                                                          \
    } while (0)

static int last_error;
static unsigned long last_arg1;

/* An error procedure that keeps the error code. */
static void
keep_error(DPSContext ctxt, DPSErrorCode code, long unsigned int arg1, long unsigned int arg2)
{
    (void)ctxt;
    (void)arg2;
    last_error = code;
    last_arg1 = arg1;
}

/* Tests the PS wraps on a text stream context. */
static void
check_wraps(DPSContext ctxt)
{
    float pat[2] = {3, 1}, m[6] = {1, 0, 0, 1, 10, 20}, x = 7, y = 7, nums[3] = {1, 2.5, 3};
    int i = 9, b = 9, list[3] = {9, 9, 9};
    char buf[16] = "xxxx";

    PSmoveto(1, 2);
    PSlineto(3.5, -4);
    CHECK_TEXT(ctxt, "1.0 2.0 moveto\n3.5 -4.0 lineto\n");
    PSshow("Hi (you)\\\n");
    CHECK_TEXT(ctxt, "(Hi \\(you\\)\\\\\\n) show\n");
    PSselectfont("Helvetica", 12);
    PSfindfont("Times-Roman");
    CHECK_TEXT(ctxt, "/Helvetica 12.0 selectfont\n/Times-Roman findfont\n");
    PSsetdash(pat, 2, 0.5);
    PSconcat(m);
    CHECK_TEXT(ctxt, "[ 3.0 1.0 ] 0.5 setdash\n[ 1.0 0.0 0.0 1.0 10.0 20.0 ] concat\n");
    PSsetstrokeadjust(1);
    PSsetgray(0.25);
    PSgsave();
    CHECK_TEXT(ctxt, "true setstrokeadjust\n0.25 setgray\ngsave\n");
    PScurrentpoint(&x, &y);
    CHECK_TEXT(ctxt, "currentpoint 1 printobject 0 printobject\n");
    CHECK(x == 0 && y == 0);
    PSknown(&b);
    CHECK_TEXT(ctxt, "known 0 printobject\n");
    CHECK(b == 0);
    PSgetint(&i);
    PSgetstring(buf);
    CHECK_TEXT(ctxt, "0 printobject\n0 printobject\n");
    CHECK(i == 0 && buf[0] == 0);
    PSsendint(42);
    PSsendfloatarray(nums, 3);
    CHECK_TEXT(ctxt, "42\n[ 1.0 2.5 3.0 ]\n");
    PSxyshow("ab", nums, 2);
    CHECK_TEXT(ctxt, "(ab) [ 1.0 2.5 ] xyshow\n");
    PSuappend("\001\002", 2, "\003", 1);
    CHECK_TEXT(ctxt, "[ (\\001\\002) (\\003) ] uappend\n");
    PSwindowlist(0, 3, list);
    CHECK_TEXT(ctxt, "3 array 0 windowlist 0 printobject\n");
    CHECK(list[0] == 0 && list[2] == 0);
    PSwindow(0, 0, 100, 50, NX_BUFFERED, &i);
    CHECK_TEXT(ctxt, "0.0 0.0 100.0 50.0 2 window 0 printobject\n");
    PScomposite(0, 0, 10, 10, 3, 5, 5, NX_SOVER);
    CHECK_TEXT(ctxt, "0.0 0.0 10.0 10.0 3 5.0 5.0 2 composite\n");
    PSsetflushexposures(0);
    CHECK_TEXT(ctxt, "false setflushexposures\n");
    PSdefineusername(3, "foo");
    CHECK_TEXT(ctxt, "3 /foo defineusername\n");
    PSversion(sizeof(buf), buf);
    CHECK_TEXT(ctxt, "version 0 printobject\n");
    DPSFontDirectory(ctxt);
    DPSnewpath(ctxt);
    CHECK_TEXT(ctxt, "FontDirectory\nnewpath\n");
}

/* Tests DPSPrintf, DPSWritePostScript, user objects and user paths. */
static void
check_runtime(DPSContext ctxt)
{
    float coords[4] = {0, 0, 10, 20}, bbox[4] = {0, 0, 10, 20}, m[6] = {2, 0, 0, 2, 0, 0};
    short scoords[4] = {0, 0, 40, 80}, sbbox[4] = {0, 0, 40, 80};
    unsigned char ops[2] = {dps_moveto, dps_lineto};
    unsigned char cops[3] = {dps_ucache, dps_moveto, dps_lineto};
    int n;

    DPSPrintf(ctxt, "%d %s\n", 12, "add");
    DPSWritePostScript(ctxt, "1 pop\n", 6);
    CHECK_TEXT(ctxt, "12 add\n1 pop\n");
    n = DPSDefineUserObject(0);
    CHECK(n == 1);
    CHECK(DPSDefineUserObject(0) == 2);
    CHECK(DPSDefineUserObject(7) == 7);
    DPSUndefineUserObject(2);
    CHECK_TEXT(ctxt, "1 exch defineuserobject\n2 exch defineuserobject\n"
                     "7 exch defineuserobject\n2 undefineuserobject\n");
    DPSDoUserPath(coords, 4, dps_float, ops, 2, bbox, dps_ustroke);
    CHECK_TEXT(ctxt, "{ 0.0 0.0 10.0 20.0 setbbox 0.0 0.0 moveto 10.0 20.0 lineto } ustroke\n");
    DPSDoUserPathWithMatrix(scoords, 4, dps_short + 2, cops, 3, sbbox, dps_ufill, m);
    CHECK_TEXT(ctxt, "{ ucache 0.0 0.0 10.0 20.0 setbbox 0.0 0.0 moveto 10.0 20.0 lineto } "
                     "[ 2.0 0.0 0.0 2.0 0.0 0.0 ] ufill\n");
    DPSDoUserPath(scoords, 4, dps_short, ops, 2, sbbox, dps_uappend);
    CHECK_TEXT(ctxt, "{ 0 0 40 80 setbbox 0 0 moveto 40 80 lineto } uappend\n");
}

/* Tests binary object sequences that arrive in parts, and user names. */
static void
check_sequences(DPSContext ctxt)
{
    static const char *const names[] = {"alpha", "beta", NULL};
    long a = 0, b = 0, c = 0;
    long *const idx[] = {&a, &b, &c};
    struct {
        unsigned char tokenType, nTop;
        unsigned short length;
        DPSBinObjRec obj[3];
    } seq;
    int nums[3] = {4, 5, 6};
    short sn[2] = {1, -1};

    DPSMapNames(ctxt, 3, names, idx);
    CHECK(a == 1 && b == 2 && c == 2);
    CHECK(strcmp(DPSNameFromIndex(1), "alpha") == 0);
    CHECK(strcmp(DPSNameFromTypeAndIndex(0, 2), "beta") == 0);
    CHECK(strcmp(DPSNameFromTypeAndIndex(-1, dps_ustroke), "ustroke") == 0);
    CHECK(DPSNameFromIndex(99) == NULL);
    CHECK_TEXT(ctxt, "");

    /* Three objects: an array that comes later, a user name and an operator. */
    seq.tokenType = DPS_DEF_TOKENTYPE;
    seq.nTop = 3;
    seq.length = 4 + 3 * 8 + 3 * 8 + 3;
    seq.obj[0].attributedType = DPS_ARRAY;
    seq.obj[0].tag = 0;
    seq.obj[0].length = 3;
    seq.obj[0].val.arrayVal = 3 * 8;
    seq.obj[1].attributedType = DPS_NAME | DPS_EXEC;
    seq.obj[1].tag = 0;
    seq.obj[1].length = 0;
    seq.obj[1].val.nameVal = a;
    seq.obj[2].attributedType = DPS_NAME | DPS_EXEC;
    seq.obj[2].tag = 0;
    seq.obj[2].length = 3;
    seq.obj[2].val.nameVal = 6 * 8;
    DPSBinObjSeqWrite(ctxt, &seq, sizeof(seq));
    CHECK_TEXT(ctxt, "");
    DPSWriteTypedObjectArray(ctxt, dps_tInt, nums, 3);
    CHECK_TEXT(ctxt, "");
    DPSWriteStringChars(ctxt, "def", 3);
    CHECK_TEXT(ctxt, "[ 4 5 6 ] alpha def\n");

    DPSWriteNumString(ctxt, dps_tShort, sn, 2, 0);
#if DPS_DEF_TOKENTYPE == DPS_HI_IEEE
    CHECK_TEXT(ctxt, "<95200002"
                     "0001ffff> ");
#else
    CHECK_TEXT(ctxt, "<95a00200"
                     "0100ffff> ");
#endif
}

/* Tests chains, binary contexts and the destruction of contexts. */
static void
check_chains(DPSContext ctxt)
{
    NXStream *m2 = NXOpenMemory(NULL, 0, NX_WRITEONLY), *m3 = NXOpenMemory(NULL, 0, NX_WRITEONLY);
    DPSContext child = DPSCreateStreamContext(m2, 0, dps_ascii, dps_strings, keep_error);
    DPSContext bin = DPSCreateStreamContext(m3, 0, dps_binObjSeq, dps_strings, keep_error);
    char *buf;
    int len, max;

    CHECK(child != NULL && child->type == dps_stream);
    CHECK(DPSChainContext(ctxt, child) == 0);
    CHECK(DPSChainContext(ctxt, child) == -1);
    CHECK(ctxt->chainChild == child && child->chainParent == ctxt);
    PSnewpath();
    CHECK_TEXT(ctxt, "newpath\n");
    DPSFlushContext(child);
    NXGetMemoryBuffer(m2, &buf, &len, &max);
    CHECK(len == 8 && memcmp(buf, "newpath\n", 8) == 0);
    DPSUnchainContext(child);
    CHECK(ctxt->chainChild == NULL && child->chainParent == NULL);
    PSnewpath();
    CHECK_TEXT(ctxt, "newpath\n");
    DPSFlushContext(child);
    NXGetMemoryBuffer(m2, &buf, &len, &max);
    CHECK(len == 8);
    DPSDestroyContext(child);

    DPSmoveto(bin, 1, 2);
    DPSFlushContext(bin);
    NXGetMemoryBuffer(m3, &buf, &len, &max);
    /* Header, 3 objects and the 6 characters of "moveto". */
    CHECK(len == 4 + 3 * 8 + 6);
    CHECK((unsigned char)buf[0] == DPS_DEF_TOKENTYPE && buf[1] == 3);
    CHECK(memcmp(buf + len - 6, "moveto", 6) == 0);
    CHECK(DPSSynchronizeContext(bin, 1) == 0);
    CHECK(DPSSynchronizeContext(bin, 0) == 1);
    DPSDestroyContext(bin);
    NXCloseMemory(m2, NX_FREEBUFFER);
    NXCloseMemory(m3, NX_FREEBUFFER);
}

/* Tests the errors of window server contexts and of the interpreter. */
static void
check_errors(void)
{
    DPSContext c;
    int code = 0;
    struct {
        unsigned char tokenType, nTop;
        unsigned short length;
        DPSBinObjRec obj[5];
        char chars[20];
    } err;
    NXStream *m = NXOpenMemory(NULL, 0, NX_WRITEONLY);
    char *buf;
    int len, max;

    last_error = 0;
    c = DPSCreateContext("somehost", NULL, NULL, keep_error);
    CHECK(c == NULL && last_error == dps_err_cantConnect);
    CHECK(strcmp((const char *)last_arg1, "somehost") == 0);
    NX_DURING
    DPSCreateContext(NULL, NULL, NULL, NULL);
    NX_HANDLER
    code = NXLocalHandler.code;
    NX_ENDHANDLER
    CHECK(code == dps_err_cantConnect);
    CHECK(DPSGetCurrentErrorBackstop() == DPSDefaultErrorProc);

    /* [ /Error /typecheck /moveto false ] */
    memset(&err, 0, sizeof(err));
    err.tokenType = DPS_DEF_TOKENTYPE;
    err.nTop = 1;
    err.length = sizeof(err);
    err.obj[0].attributedType = DPS_ARRAY;
    err.obj[0].length = 4;
    err.obj[0].val.arrayVal = 8;
    err.obj[1].attributedType = DPS_NAME;
    err.obj[1].length = 5;
    err.obj[1].val.nameVal = 40;
    err.obj[2].attributedType = DPS_NAME;
    err.obj[2].length = 9;
    err.obj[2].val.nameVal = 45;
    err.obj[3].attributedType = DPS_NAME;
    err.obj[3].length = 6;
    err.obj[3].val.nameVal = 54;
    err.obj[4].attributedType = DPS_BOOL;
    memcpy(err.chars, "Errortypecheckmoveto", 20);
    DPSPrintErrorToStream(m, (DPSBinObjSeqRec *)&err);
    NXFlush(m);
    NXGetMemoryBuffer(m, &buf, &len, &max);
    CHECK(len > 0 &&
          strncmp(buf, "%%[ Error: typecheck; OffendingCommand: moveto ]%%\n", len) == 0);
    NXCloseMemory(m, NX_FREEBUFFER);
}

static int ticks, fd_calls;

/* A timed entry that posts an application event at the third call. */
static void
tick(DPSTimedEntry te, double now, void *userData)
{
    (void)te;
    (void)now;
    if (++ticks == 3) {
        NXEvent ev;
        memset(&ev, 0, sizeof(ev));
        ev.type = NX_APPDEFINED;
        ev.data.compound.subtype = *(int *)userData;
        DPSPostEvent(&ev, 0);
    }
}

/* A file descriptor procedure that reads one byte. */
static void
read_fd(int fd, void *userData)
{
    char c;
    if (read(fd, &c, 1) == 1)
        *(char *)userData = c;
    fd_calls++;
}

/* Tests the event queue, timed entries and file descriptors. */
static void
check_events(DPSContext ctxt)
{
    NXEvent ev, got;
    DPSTimedEntry te;
    int i, subtype = 77, p[2];
    char c = 0;

    memset(&ev, 0, sizeof(ev));
    for (i = 0; i < 3; i++) {
        ev.type = i == 1 ? NX_KEYDOWN : NX_LMOUSEDOWN;
        ev.window = i;
        ev.ctxt = ctxt;
        CHECK(DPSPostEvent(&ev, 0) == 0);
    }
    ev.type = NX_FLAGSCHANGED;
    ev.window = 9;
    CHECK(DPSPostEvent(&ev, 1) == 0);
    CHECK(DPSPeekEvent(ctxt, &got, NX_ALLEVENTS, 0, 0) == 1 && got.window == 9);
    CHECK(DPSGetEvent(DPS_ALLCONTEXTS, &got, NX_KEYDOWNMASK, 0, 0) == 1 && got.window == 1);
    CHECK(DPSGetEvent(ctxt, &got, NX_KEYDOWNMASK, 0, 0) == 0);
    DPSDiscardEvents(ctxt, NX_LMOUSEDOWNMASK);
    CHECK(DPSGetEvent(ctxt, &got, NX_LMOUSEDOWNMASK, 0, 0) == 0);
    CHECK(DPSGetEvent(ctxt, &got, NX_ALLEVENTS, 0, 0) == 1 && got.type == NX_FLAGSCHANGED);
    CHECK(DPSGetEvent(ctxt, &got, NX_ALLEVENTS, 0, 0) == 0);

    te = DPSAddTimedEntry(0.01, tick, &subtype, 5);
    CHECK(te != NULL);
    CHECK(DPSGetEvent(DPS_ALLCONTEXTS, &got, NX_APPDEFINEDMASK, 0.03, 10) == 0);
    CHECK(ticks == 0);
    CHECK(DPSGetEvent(DPS_ALLCONTEXTS, &got, NX_APPDEFINEDMASK, 5.0, 0) == 1);
    CHECK(ticks == 3 && got.data.compound.subtype == 77);
    DPSRemoveTimedEntry(te);

    CHECK(pipe(p) == 0);
    DPSAddFD(p[0], read_fd, &c, 0);
    CHECK(write(p[1], "z", 1) == 1);
    CHECK(DPSGetEvent(DPS_ALLCONTEXTS, &got, NX_ALLEVENTS, 0.2, 0) == 0);
    CHECK(fd_calls >= 1 && c == 'z');
    DPSRemoveFD(p[0]);
    last_error = 0;
    DPSSetErrorBackstop(keep_error);
    DPSRemoveFD(p[0]);
    CHECK(last_error == dps_err_invalidFD);
    DPSSetErrorBackstop(DPSDefaultErrorProc);
    close(p[0]);
    close(p[1]);
    CHECK(DPSSetTracking(0) == 1);
    CHECK(DPSSetTracking(1) == 0);
}

/* Runs the tests. */
int
main(void)
{
    DPSContext ctxt;

    mem = NXOpenMemory(NULL, 0, NX_WRITEONLY);
    ctxt = DPSCreateStreamContext(mem, 0, dps_ascii, dps_strings, keep_error);
    CHECK(ctxt != NULL);
    CHECK(DPSGetCurrentContext() == NULL);
    PSnewpath(); /* no current context: no output */
    DPSSetContext(ctxt);
    CHECK(DPSGetCurrentContext() == ctxt);
    check_wraps(ctxt);
    check_runtime(ctxt);
    check_sequences(ctxt);
    check_chains(ctxt);
    check_errors();
    check_events(ctxt);
    DPSDestroyContext(ctxt);
    CHECK(DPSGetCurrentContext() == NULL);
    NXCloseMemory(mem, NX_FREEBUFFER);
    printf("dpstest: %d of %d checks passed\n", checks - failures, checks);
    return failures != 0;
}
