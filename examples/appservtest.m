/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * appservtest: test the service functions of the Application Kit
 * (libappkit.a): pasteboard types, named objects, the user, file names,
 * paper sizes, alert panels, remote message functions, the link outline,
 * the character filters, string order, word tables and TIFF. Build it
 * with -lappkit -ldpsclient.
 */
#import <appkit/Application.h>
#import <appkit/Listener.h>
#import <appkit/NXDataLink.h>
#import <appkit/NXDataLinkManager.h>
#import <appkit/NXSelection.h>
#import <appkit/PageLayout.h>
#import <appkit/Panel.h>
#import <appkit/Pasteboard.h>
#import <appkit/SavePanel.h>
#import <appkit/Text.h>
#import <appkit/View.h>
#import <appkit/errors.h>
#import <appkit/tiff.h>
#import <appkit/workspaceRequest.h>
#import <dpsclient/dpsNeXT.h>
#import <mach/mach.h>
#import <objc/Object.h>
#import <servers/netname.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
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

/* An object with a delegate, for NXResponsibleDelegate. */
@interface Owner : Object {
    id delegate;
}
- setDelegate:anObject;
- delegate;
- ping;
@end

@implementation Owner
/* Sets the delegate. */
- setDelegate:anObject
{
    delegate = anObject;
    return self;
}

/* Returns the delegate. */
- delegate
{
    return delegate;
}

/* A method that only the owner has. */
- ping
{
    return self;
}
@end

/* A delegate. */
@interface Helper : Object
- pong;
@end

@implementation Helper
/* A method that only the delegate has. */
- pong
{
    return self;
}
@end

/* Tests the global strings and the pasteboard type functions. */
static void
check_pboard(void)
{
    const char *types[5];
    const char **files;
    NXAtom a;

    CHECK(strcmp(NXAsciiPboardType, "NeXT plain ascii pasteboard type") == 0);
    CHECK(strcmp(NXTIFFPboardType, "NeXT TIFF v4.0 pasteboard type") == 0);
    CHECK(strcmp(NXColorPboardType, "NXColor pasteboard type") == 0);
    CHECK(strcmp(NXSelectionPboardType, "NeXT selection pasteboard type") == 0);
    CHECK(strcmp(NXDataLinkPboardType, "NeXT datalink pasteboard type") == 0);
    CHECK(strcmp(NXDataLinkFilenameExtension, "objlink") == 0);
    CHECK(strcmp(NXGeneralPboard, "NXGeneralPboard") == 0);
    CHECK(strcmp(NXApplicationFileType, "app") == 0 && NXPlainFileType[0] == '\0');
    CHECK(strcmp(NXSystemDomainName, "System") == 0);
    CHECK(NXDrawingStatus == NX_DRAWING && !NXScreenDump && NXApp == nil);
    a = NXCreateFilenamePboardType("tiff");
    CHECK(a == NXCreateFilenamePboardType("tiff"));
    CHECK(a != NXCreateFileContentsPboardType("tiff"));
    CHECK(strcmp(NXGetFileType(a), "tiff") == 0);
    CHECK(strcmp(NXGetFileType(NXCreateFileContentsPboardType("rtf")), "rtf") == 0);
    CHECK(NXGetFileType(NXAsciiPboardType) == NULL);
    types[0] = a;
    types[1] = NXAsciiPboardType;
    types[2] = NXCreateFileContentsPboardType("tiff");
    types[3] = NXCreateFilenamePboardType("eps");
    types[4] = NULL;
    files = NXGetFileTypes(types);
    CHECK(files && strcmp(files[0], "tiff") == 0 && strcmp(files[1], "eps") == 0 && !files[2]);
    free(files);
    types[0] = NXAsciiPboardType;
    types[1] = NULL;
    CHECK(NXGetFileTypes(types) == NULL);
}

/* Tests the named objects, the user, the abort flag and the events. */
static void
check_app(void)
{
    id a = [Object new], b = [Object new], owner = [Object new];
    int vm = 9, back = 9;
    NXEvent ev, *got;

    CHECK(NXNameObject("one", a, nil) == 0);
    CHECK(NXNameObject("one", b, nil) == -1);
    CHECK(NXNameObject("one", b, owner) == 0);
    CHECK(NXGetNamedObject("one", owner) == b);
    CHECK(NXGetNamedObject("one", nil) != nil);
    CHECK(strcmp(NXGetObjectName(a), "one") == 0);
    CHECK(NXGetNamedObject("two", nil) == nil);
    CHECK(NXUnnameObject("one", owner) == 0);
    CHECK(NXUnnameObject("one", owner) == -1);
    CHECK(NXGetNamedObject("one", nil) == a);
    CHECK(NXUnnameObject("one", nil) == 0 && NXGetObjectName(a) == NULL);

    CHECK(NXHomeDirectory() != NULL && NXHomeDirectory()[0] == '/');
    CHECK(NXUserName() != NULL);
    CHECK(NXProcessID == getpid());
    CHECK(!NXUserAborted());
    NXResetUserAbort();
    CHECK(!NXUserAborted());
    CHECK(NXGetWindowServerMemory(NULL, &vm, &back, NULL) == -1 && vm == 0 && back == 0);

    memset(&ev, 0, sizeof(ev));
    ev.type = NX_APPDEFINED;
    ev.data.compound.subtype = 7;
    CHECK(DPSPostEvent(&ev, 0) == 0);
    got = NXGetOrPeekEvent(DPS_ALLCONTEXTS, NULL, NX_APPDEFINEDMASK, 0, 0, 1);
    CHECK(got && got->type == NX_APPDEFINED && got->data.compound.subtype == 7);
    memset(&ev, 0, sizeof(ev));
    CHECK(NXGetOrPeekEvent(DPS_ALLCONTEXTS, &ev, NX_APPDEFINEDMASK, 0, 0, 0) == &ev);
    CHECK(ev.data.compound.subtype == 7);
    CHECK(NXGetOrPeekEvent(DPS_ALLCONTEXTS, &ev, NX_APPDEFINEDMASK, 0, 0, 0) == NULL);
}

/* Makes the file path with empty contents. */
static void
touch(const char *path)
{
    FILE *f = fopen(path, "w");
    if (f)
        fclose(f);
}

/* Tests the file name and paper functions. */
static void
check_files(void)
{
    char path[1024];
    const NXSize *size;

    mkdir("svdir", 0755);
    mkdir("svdir/folder", 0755);
    touch("svdir/report1.txt");
    touch("svdir/report2.txt");
    strcpy(path, "svdir/rep");
    CHECK(NXCompleteFilename(path, sizeof(path)) == 2 && strcmp(path, "svdir/report") == 0);
    strcpy(path, "svdir/fo");
    CHECK(NXCompleteFilename(path, sizeof(path)) == 1 && strcmp(path, "svdir/folder/") == 0);
    strcpy(path, "svdir/x");
    CHECK(NXCompleteFilename(path, sizeof(path)) == 0 && strcmp(path, "svdir/x") == 0);
    strcpy(path, "svdir/report1");
    CHECK(NXCompleteFilename(path, 8) == 1 && strcmp(path, "svdir/report1") == 0);
    unlink("svdir/report1.txt");
    unlink("svdir/report2.txt");
    rmdir("svdir/folder");
    rmdir("svdir");

    strcpy(path, "plain/name");
    CHECK(NXExpandFilename(path) == path && strcmp(path, "plain/name") == 0);
    setenv("HOME", "/Users/me", 1);
    strcpy(path, "~/Library");
    CHECK(strcmp(NXExpandFilename(path), "/Users/me/Library") == 0);
    strcpy(path, "~");
    CHECK(strcmp(NXExpandFilename(path), "/Users/me") == 0);
    strcpy(path, "~nosuchuser42/x");
    CHECK(strcmp(NXExpandFilename(path), "~nosuchuser42/x") == 0);

    size = NXFindPaperSize("Letter");
    CHECK(size && size->width == 612 && size->height == 792);
    size = NXFindPaperSize("a4");
    CHECK(size && size->width == 595 && size->height == 842);
    CHECK(NXFindPaperSize("Napkin") == NULL && NXFindPaperSize(NULL) == NULL);

    /* The standard input of the test is not a terminal: the default. */
    CHECK(NXRunAlertPanel("Test", "Value %d", "Yes", "No", "Maybe", 5) == NX_ALERTDEFAULT);
    CHECK(NXRunLocalizedAlertPanel("Alerts", NULL, "Done", NULL, NULL, NULL) == NX_ALERTDEFAULT);
}

/* Tests the remote message and services functions. */
static void
check_listener(void)
{
    NXRemoteMethod methods[3];
    port_t p;
    Owner *owner = [Owner new];
    Helper *helper = [Helper new];

    methods[0].key = @selector(ping);
    methods[0].types = "";
    methods[1].key = @selector(pong);
    methods[1].types = "i";
    methods[2].key = NULL;
    methods[2].types = NULL;
    CHECK(NXRemoteMethodFromSel(@selector(pong), methods) == &methods[1]);
    CHECK(NXRemoteMethodFromSel(@selector(free), methods) == NULL);
    CHECK(NXResponsibleDelegate(owner, @selector(ping)) == owner);
    CHECK(NXResponsibleDelegate(owner, @selector(pong)) == nil);
    [owner setDelegate:helper];
    CHECK(NXResponsibleDelegate(owner, @selector(pong)) == helper);
    CHECK(NXResponsibleDelegate(owner, @selector(free)) == helper);
    CHECK(NXResponsibleDelegate(nil, @selector(ping)) == nil);
    CHECK(NXCopyInputData(0) == NULL && NXCopyOutputData(0) == NULL);

    CHECK(port_allocate(task_self(), &p) == KERN_SUCCESS);
    CHECK(netname_check_in(name_server_port, "appservtest", PORT_NULL, p) == KERN_SUCCESS);
    CHECK(NXPortFromName("appservtest", NULL) == p);
    CHECK(NXPortNameLookup("appservtest", "") == p);
    CHECK(NXPortFromName("nothing", NULL) == PORT_NULL);
    CHECK(NXPortFromName("appservtest", "faraway") == PORT_NULL);

    CHECK(NXIsServicesMenuItemEnabled("Mail/Send"));
    CHECK(NXSetServicesMenuItemEnabled("Mail/Send", NO) == 0);
    CHECK(!NXIsServicesMenuItemEnabled("Mail/Send"));
    CHECK(NXIsServicesMenuItemEnabled("Mail/Other"));
    CHECK(NXSetServicesMenuItemEnabled("Mail/Send", YES) == 0);
    CHECK(NXIsServicesMenuItemEnabled("Mail/Send"));
    NXUpdateDynamicServices();
    CHECK(!NXPerformService("Mail/Send", nil));
    CHECK(strcmp(NX_WORKSPACEREQUEST, "NXWorkspace") == 0);
}

/* Tests the link outline. */
static void
check_link(void)
{
    NXStream *mem = NXOpenMemory(NULL, 0, NX_WRITEONLY);
    DPSContext ctxt = DPSCreateStreamContext(mem, 0, dps_ascii, dps_strings, NULL);
    NXRect r = {{10, 20}, {30, 40}};
    char *buf;
    int len, max;

    DPSSetContext(ctxt);
    CHECK(NXLinkFrameThickness() == 2.0f);
    NXFrameLinkRect(&r, NO);
    NXFrameLinkRect(&r, YES);
    DPSFlushContext(ctxt);
    NXGetMemoryBuffer(mem, &buf, &len, &max);
    NXWrite(mem, "", 1);
    NXGetMemoryBuffer(mem, &buf, &len, &max);
    CHECK(strstr(buf, "9.0 19.0 32.0 42.0 rectstroke") != NULL);
    CHECK(strstr(buf, "setdash") != NULL && strstr(buf, "2.0 setlinewidth") != NULL);
    CHECK(strstr(buf, "0.0 setgray") != NULL);
    DPSDestroyContext(ctxt);
    NXCloseMemory(mem, NX_FREEBUFFER);
}

/* Tests the character filters. */
static void
check_filters(void)
{
    CHECK(NXFieldFilter('a', 0, NX_ASCIISET) == 'a');
    CHECK(NXFieldFilter('\r', 0, NX_ASCIISET) == NX_RETURN);
    CHECK(NXFieldFilter('\t', 0, NX_ASCIISET) == NX_TAB);
    CHECK(NXFieldFilter('\t', NX_SHIFTMASK, NX_ASCIISET) == NX_BACKTAB);
    CHECK(NXFieldFilter(0xAC, 0, NX_SYMBOLSET) == NX_LEFT);
    CHECK(NXFieldFilter(0xAF, 0, NX_SYMBOLSET) == NX_DOWN);
    CHECK(NXFieldFilter(3, 0, NX_ASCIISET) == NX_ILLEGAL);
    CHECK(NXFieldFilter('x', NX_COMMANDMASK, NX_ASCIISET) == NX_ILLEGAL);
    CHECK(NXFieldFilter(NX_BACKSPACE, 0, NX_ASCIISET) == NX_BACKSPACE);
    CHECK(NXEditorFilter('\r', 0, NX_ASCIISET) == '\r');
    CHECK(NXEditorFilter('\t', NX_SHIFTMASK, NX_ASCIISET) == '\t');
    CHECK(NXEditorFilter(0xAE, 0, NX_SYMBOLSET) == NX_RIGHT);
}

/* Tests the string order. */
static void
check_order(void)
{
    const unsigned char *u = (const unsigned char *)"";
    const unsigned char resume_acc[] = {'r', 0xDD, 's', 'u', 'm', 0xDD, 0};

    CHECK(NXDefaultStringOrderTable() != NULL);
    CHECK(NXOrderStrings((const unsigned char *)"apple", (const unsigned char *)"Banana", NO, -1,
                         NULL) == -1);
    CHECK(NXOrderStrings((const unsigned char *)"Apple", (const unsigned char *)"apple", NO, -1,
                         NULL) == 0);
    CHECK(NXOrderStrings((const unsigned char *)"Apple", (const unsigned char *)"apple", YES, -1,
                         NULL) == -1);
    CHECK(NXOrderStrings((const unsigned char *)"resume", resume_acc, NO, -1, NULL) == -1);
    CHECK(NXOrderStrings(resume_acc, (const unsigned char *)"resumes", NO, -1, NULL) == -1);
    CHECK(NXOrderStrings((const unsigned char *)"abc", (const unsigned char *)"abd", NO, 2, NULL) ==
          0);
    CHECK(NXOrderStrings((const unsigned char *)"10", (const unsigned char *)"a", NO, -1, NULL) ==
          -1);
    CHECK(NXOrderStrings((const unsigned char *)"!", (const unsigned char *)"0", NO, -1, NULL) ==
          -1);
    CHECK(NXOrderStrings(u, u, NO, -1, NULL) == 0);
}

/* Returns the length of the next word of text with a word state machine,
 * and its token in *token. */
static int
scan_word(const NXFSM *table, int ncat, const unsigned char *cats, const char *text, int *token)
{
    const NXFSM *state = table;
    int i = 0;

    (void)ncat;
    for (;;) {
        const NXFSM *e;
        unsigned char c = (unsigned char)text[i++];
        if (c == 0) {
            *token = 0;
            return i - 1;
        }
        e = &state[cats[c]];
        if (!e->next) {
            *token = e->token;
            return i + e->delta;
        }
        state = e->next;
    }
}

/* Tests the word tables and their streams. */
static void
check_words(void)
{
    const char *text = "don't stop-here\n";
    int n, token;
    NXStream *mem;
    unsigned char *left, *right, *cats;
    NXFSM *wrap, *click;
    int nwrap, nclick, i, same = 1;
    BOOL charWrap;
    volatile int raised = 0;

    n = scan_word(NXEnglishClickTable, 6, NXEnglishCharCatTable, text, &token);
    CHECK(n == 5 && token == 0);
    n = scan_word(NXEnglishClickTable, 6, NXEnglishCharCatTable, text + 5, &token);
    CHECK(n == 1 && token > 0);
    n = scan_word(NXEnglishClickTable, 6, NXEnglishCharCatTable, text + 6, &token);
    CHECK(n == 4 && token == 0);
    n = scan_word(NXEnglishClickTable, 6, NXEnglishCharCatTable, "it' ", &token);
    CHECK(n == 2);
    n = scan_word(NXEnglishBreakTable, 6, NXEnglishCharCatTable, text + 6, &token);
    CHECK(n == 5 && token == 0);
    n = scan_word(NXEnglishNoBreakTable, 6, NXEnglishCharCatTable, text + 6, &token);
    CHECK(n == 9 && token == 0);
    n = scan_word(NXEnglishBreakTable, 6, NXEnglishCharCatTable, "\nx", &token);
    CHECK(n == 1 && token < 0);
    n = scan_word(NXCClickTable, 4, NXCCharCatTable, "my_var+1", &token);
    CHECK(n == 6 && token == 0);
    n = scan_word(NXCBreakTable, 4, NXCCharCatTable, "a=b+c; d", &token);
    CHECK(n == 6);
    CHECK(NXEnglishBreakTableSize == 18 && NXEnglishClickTableSize == 24);
    CHECK(NXCBreakTableSize == 12 && NXCClickTableSize == 12);
    CHECK(strchr((const char *)NXEnglishSmartLeftChars, '(') != NULL);
    CHECK(strchr((const char *)NXCSmartRightChars, ';') != NULL);

    mem = NXOpenMemory(NULL, 0, NX_READWRITE);
    NXWriteWordTable(mem, NXEnglishSmartLeftChars, NXEnglishSmartRightChars, NXEnglishCharCatTable,
                     NXEnglishBreakTable, NXEnglishBreakTableSize, NXEnglishClickTable,
                     NXEnglishClickTableSize, YES);
    NXSeek(mem, 0, NX_FROMSTART);
    NXReadWordTable(NULL, mem, &left, &right, &cats, &wrap, &nwrap, &click, &nclick, &charWrap);
    CHECK(strcmp((char *)left, (const char *)NXEnglishSmartLeftChars) == 0);
    CHECK(strcmp((char *)right, (const char *)NXEnglishSmartRightChars) == 0);
    CHECK(memcmp(cats, NXEnglishCharCatTable, 256) == 0 && charWrap);
    CHECK(nwrap == NXEnglishBreakTableSize && nclick == NXEnglishClickTableSize);
    for (i = 0; i < nclick; i++) {
        const NXFSM *o = &NXEnglishClickTable[i];
        if ((o->next ? o->next - NXEnglishClickTable : -1) !=
                (click[i].next ? click[i].next - click : -1) ||
            o->delta != click[i].delta || o->token != click[i].token)
            same = 0;
    }
    CHECK(same);
    n = scan_word(click, 6, cats, text, &token);
    CHECK(n == 5);
    NXCloseMemory(mem, NX_FREEBUFFER);

    mem = NXOpenMemory(NULL, 0, NX_READWRITE);
    NXWrite(mem, "bad data", 8);
    NXSeek(mem, 0, NX_FROMSTART);
    NX_DURING
    NXReadWordTable(NULL, mem, &left, &right, &cats, &wrap, &nwrap, &click, &nclick, &charWrap);
    NX_HANDLER
    raised = NXLocalHandler.code == NX_wordTablesRead;
    NX_ENDHANDLER
    CHECK(raised);
    NXCloseMemory(mem, NX_FREEBUFFER);
}

/* Puts a 16-bit big-endian value. */
static void
be16(unsigned char *p, unsigned v)
{
    p[0] = v >> 8;
    p[1] = v;
}

/* Puts a 32-bit big-endian value. */
static void
be32(unsigned char *p, unsigned long v)
{
    p[0] = v >> 24;
    p[1] = v >> 16;
    p[2] = v >> 8;
    p[3] = v;
}

/* Makes a big-endian TIFF of an 8x2 gray image with compression and the
 * strip data. Returns its size. */
static int
make_tiff(unsigned char *out, int compression, const unsigned char *strip, int n)
{
    static const unsigned short tags[9] = {256, 257, 258, 259, 262, 273, 277, 278, 279};
    unsigned long values[9];
    int i;

    values[0] = 8;
    values[1] = 2;
    values[2] = 8;
    values[3] = compression;
    values[4] = 1;
    values[5] = 8 + 2 + 9 * 12 + 4;
    values[6] = 1;
    values[7] = 2;
    values[8] = n;
    memcpy(out, "MM", 2);
    be16(out + 2, 42);
    be32(out + 4, 8);
    be16(out + 8, 9);
    for (i = 0; i < 9; i++) {
        unsigned char *e = out + 10 + 12 * i;
        be16(e, tags[i]);
        be16(e + 2, 4);
        be32(e + 4, 1);
        be32(e + 8, values[i]);
    }
    be32(out + 10 + 9 * 12, 0);
    memcpy(out + values[5], strip, n);
    return values[5] + n;
}

/* Tests the TIFF reader and writer. */
static void
check_tiff(void)
{
    static const unsigned char pixels[16] = "AAAAAAAAABABABAB";
    static const unsigned char packed[11] = {0xF9, 'A', 7, 'A', 'B', 'A', 'B', 'A', 'B', 'A', 'B'};
    static const unsigned char lzw[12] = {0x80, 0x10, 0x60, 0x50, 0x38, 0x19,
                                          0x08, 0x83, 0x06, 0x84, 0x40, 0x40};
    unsigned char file[256], rgba[2 * 2 * 4], *data;
    NXImageInfo im;
    NXTIFFInfo *info = malloc(sizeof(NXTIFFInfo));
    NXStream *s;
    int n, i;

    for (i = 0; i < 16; i++)
        rgba[i] = (unsigned char)(i * 16);
    im.width = 2;
    im.height = 2;
    im.bitsPerSample = 8;
    im.samplesPerPixel = 4;
    im.planarConfig = NX_MESHED;
    im.photoInterp = NX_COLORMASK | NX_MONOTONICMASK | NX_ALPHAMASK;
    s = NXOpenMemory(NULL, 0, NX_READWRITE);
    NXWriteTIFF(s, &im, rgba);
    NXSeek(s, 0, NX_FROMSTART);
    CHECK(NXGetTIFFInfo(0, s, info));
    CHECK(info->image.width == 2 && info->image.height == 2 && info->image.samplesPerPixel == 4);
    CHECK(info->image.photoInterp == im.photoInterp && info->numImages == 1);
    CHECK(info->endian == NX_BIGENDIAN && info->version == 42 && info->stripsPerImage == 1);
    NXSeek(s, 0, NX_FROMSTART);
    data = NXReadTIFF(0, s, info, NULL);
    CHECK(data && memcmp(data, rgba, 16) == 0);
    free(data);
    NXSeek(s, 0, NX_FROMSTART);
    CHECK(!NXGetTIFFInfo(1, s, info) && info->error == NX_IMAGE_NOT_FOUND);
    NXCloseMemory(s, NX_FREEBUFFER);

    im.samplesPerPixel = 2;
    im.planarConfig = NX_PLANAR;
    im.photoInterp = NX_MONOTONICMASK | NX_ALPHAMASK;
    s = NXOpenMemory(NULL, 0, NX_READWRITE);
    NXWriteTIFF(s, &im, rgba);
    NXSeek(s, 0, NX_FROMSTART);
    data = NXReadTIFF(0, s, info, NULL);
    CHECK(data && info->image.planarConfig == NX_PLANAR && info->stripsPerImage == 2);
    CHECK(data && memcmp(data, rgba, 8) == 0);
    free(data);
    NXCloseMemory(s, NX_FREEBUFFER);

    n = make_tiff(file, NX_TIFF_COMPRESSION_PACKBITS, packed, sizeof(packed));
    s = NXOpenMemory((char *)file, n, NX_READONLY);
    data = NXReadTIFF(0, s, info, NULL);
    CHECK(data && memcmp(data, pixels, 16) == 0);
    free(data);
    NXCloseMemory(s, NX_SAVEBUFFER);

    n = make_tiff(file, NX_TIFF_COMPRESSION_LZW, lzw, sizeof(lzw));
    s = NXOpenMemory((char *)file, n, NX_READONLY);
    data = NXReadTIFF(0, s, info, NULL);
    CHECK(data && memcmp(data, pixels, 16) == 0);
    free(data);
    NXCloseMemory(s, NX_SAVEBUFFER);

    n = make_tiff(file, NX_TIFF_COMPRESSION_JPEG, lzw, sizeof(lzw));
    s = NXOpenMemory((char *)file, n, NX_READONLY);
    CHECK(NXReadTIFF(0, s, info, NULL) == NULL);
    CHECK(info->error == NX_COMPRESSION_NOT_YET_SUPPORTED);
    NXCloseMemory(s, NX_SAVEBUFFER);

    s = NXOpenMemory("GIF89a", 6, NX_READONLY);
    CHECK(!NXGetTIFFInfo(0, s, info) && info->error == NX_BAD_TIFF_FORMAT);
    NXCloseMemory(s, NX_SAVEBUFFER);
    free(info);
}

/* Runs the tests. */
int
main(void)
{
    check_pboard();
    check_app();
    check_files();
    check_listener();
    check_link();
    check_filters();
    check_order();
    check_words();
    check_tiff();
    printf("appservtest: %d of %d checks passed\n", checks - failures, checks);
    return failures != 0;
}
