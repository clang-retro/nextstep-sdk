/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * appkittest: test the C functions of the Application Kit (libappkit.a).
 * Build it with -lappkit -ldpsclient. The drawing functions write to a
 * Display PostScript stream context on a memory stream.
 */
#include <appkit/NXCType.h>
#include <appkit/chunk.h>
#include <appkit/color.h>
#include <appkit/errors.h>
#include <appkit/graphics.h>
#include <appkit/nextstd.h>
#include <appkit/publicWraps.h>
#include <appkit/timer.h>
#include <dpsclient/wraps.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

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

/* Returns 1 if a and b differ by less than 0.001. */
static int
near(float a, float b)
{
    return fabsf(a - b) < 0.001f;
}

/* Returns 1 if the rectangle has the values. */
static int
rect_is(const NXRect *r, float x, float y, float w, float h)
{
    return near(r->origin.x, x) && near(r->origin.y, y) && near(r->size.width, w) &&
           near(r->size.height, h);
}

/* Tests the rectangle functions. */
static void
check_rects(void)
{
    NXRect a, b, c;
    NXPoint p;

    NXSetRect(&a, 0, 0, 10, 10);
    NXSetRect(&b, 5, 5, 10, 10);
    CHECK(NXIntersectsRect(&a, &b));
    c = b;
    CHECK(NXIntersectionRect(&a, &c) == &c && rect_is(&c, 5, 5, 5, 5));
    c = b;
    CHECK(NXUnionRect(&a, &c) == &c && rect_is(&c, 0, 0, 15, 15));
    NXSetRect(&c, 20, 20, 1, 1);
    CHECK(!NXIntersectsRect(&a, &c));
    CHECK(NXIntersectionRect(&a, &c) == NULL && NXEmptyRect(&c));
    CHECK(NXContainsRect(&a, &a) && !NXContainsRect(&a, &b));
    CHECK(NXEqualRect(&a, &a) && !NXEqualRect(&a, &b));
    c = a;
    NXInsetRect(&c, 2, 3);
    CHECK(rect_is(&c, 2, 3, 6, 4));
    NXOffsetRect(&c, -2, 1);
    CHECK(rect_is(&c, 0, 4, 6, 4));
    NXSetRect(&c, 0.5, 1.25, 2.0, 2.5);
    NXIntegralRect(&c);
    CHECK(rect_is(&c, 0, 1, 3, 3));
    c = a;
    CHECK(NXDivideRect(&c, &b, 3, NX_XMIN) == &b);
    CHECK(rect_is(&b, 0, 0, 3, 10) && rect_is(&c, 3, 0, 7, 10));
    NXDivideRect(&c, &b, 4, NX_YMAX);
    CHECK(rect_is(&b, 3, 6, 7, 4) && rect_is(&c, 3, 0, 7, 6));
    NXDivideRect(&c, &b, 100, NX_XMAX);
    CHECK(rect_is(&b, 3, 0, 7, 6) && NXEmptyRect(&c));
    p.x = 0, p.y = 0;
    CHECK(NXPointInRect(&p, &a));
    CHECK(NXMouseInRect(&p, &a, YES) && !NXMouseInRect(&p, &a, NO));
    p.y = 10;
    CHECK(!NXPointInRect(&p, &a) && NXMouseInRect(&p, &a, NO));
    c = a;
    NXSetRect(&b, -5, 2, 1, 1);
    CHECK(NXContainRect(&c, &b) == 1 && rect_is(&c, -5, 0, 15, 10));
    CHECK(NXContainRect(&c, &b) == 0);
}

/* Tests the colors. */
static void
check_colors(void)
{
    NXColor c = NXConvertRGBToColor(1, 0.5, 0), d;
    float r, g, b, a, h, s, v, k;

    CHECK(near(NXRedComponent(c), 1) && near(NXGreenComponent(c), 0.5) &&
          near(NXBlueComponent(c), 0));
    CHECK(near(NXAlphaComponent(c), 1));
    NXConvertColorToHSBA(c, &h, &s, &v, &a);
    CHECK(near(h, 30.0 / 360.0) && near(s, 1) && near(v, 1) && near(a, 1));
    d = NXConvertHSBAToColor(h, s, v, 0.25);
    NXConvertColorToRGBA(d, &r, &g, &b, &a);
    CHECK(near(r, 1) && near(g, 0.5) && near(b, 0) && near(a, 0.25));
    NXConvertColorToCMYKA(c, &r, &g, &b, &k, NULL);
    CHECK(near(r, 0) && near(g, 0.5) && near(b, 1) && near(k, 0));
    CHECK(near(NXGrayComponent(NX_COLORWHITE), 1) && near(NXGrayComponent(NX_COLORBLACK), 0));
    CHECK(near(NXGrayComponent(c), 0.3f + 0.59f * 0.5f));
    CHECK(near(NXBlackComponent(NXConvertCMYKToColor(0, 0, 0, 0.75)), 0.75));
    CHECK(near(NXRedComponent(NXConvertCMYKToColor(0, 1, 1, 0)), 1));
    CHECK(NXEqualColor(NX_COLORRED, NXConvertRGBToColor(1, 0, 0)));
    CHECK(!NXEqualColor(NX_COLORRED, NX_COLORBLUE));
    d = NXChangeGreenComponent(NX_COLORRED, 1);
    CHECK(NXEqualColor(d, NX_COLORYELLOW));
    d = NXChangeAlphaComponent(NX_COLORRED, 0.5);
    CHECK(near(NXAlphaComponent(d), 0.5) && !NXEqualColor(d, NX_COLORRED));
    CHECK(NXEqualColor(NXChangeAlphaComponent(d, NX_NOALPHA), NX_COLORRED));
    CHECK(near(NXBrightnessComponent(NXChangeBrightnessComponent(c, 0.5)), 0.5));
    CHECK(NXFindColorNamed(NULL, "orange", &d) && NXEqualColor(d, NX_COLORORANGE));
    CHECK(strcmp(NXColorName(d), "orange") == 0 && strcmp(NXColorListName(d), "NeXT") == 0);
    CHECK(NXFindColorNamed("NeXT", "clear", &d) && near(NXAlphaComponent(d), 0));
    CHECK(!NXFindColorNamed(NULL, "chartreuse", &d) && !NXFindColorNamed("Other", "red", &d));
    CHECK(NXColorName(NX_COLORRED) == NULL);
}

/* Tests the typed stream functions. */
static void
check_streams(void)
{
    NXStream *mem = NXOpenMemory(NULL, 0, NX_READWRITE);
    NXTypedStream *ts = NXOpenTypedStream(mem, NX_WRITEONLY);
    NXPoint p = {1.5, -2}, p2;
    NXSize sz = {3, 4}, sz2;
    NXRect r, r2;
    NXColor c = NXConvertRGBAToColor(0.25, 0.5, 0.75, 0.5), c2;

    NXSetRect(&r, 1, 2, 3, 4);
    NXWritePoint(ts, &p);
    NXWriteSize(ts, &sz);
    NXWriteRect(ts, &r);
    NXWriteColor(ts, c);
    NXCloseTypedStream(ts);
    NXSeek(mem, 0, NX_FROMSTART);
    ts = NXOpenTypedStream(mem, NX_READONLY);
    CHECK(ts != NULL);
    if (!ts)
        return;
    NXReadPoint(ts, &p2);
    NXReadSize(ts, &sz2);
    NXReadRect(ts, &r2);
    c2 = NXReadColor(ts);
    NXCloseTypedStream(ts);
    NXCloseMemory(mem, NX_FREEBUFFER);
    CHECK(p2.x == 1.5 && p2.y == -2 && sz2.width == 3 && sz2.height == 4);
    CHECK(NXEqualRect(&r, &r2));
    CHECK(NXEqualColor(c, c2));
}

/* Tests the chunks. */
static void
check_chunks(void)
{
    typedef struct {
        NXChunk chunk;
        int values[1];
    } ints;
    ints *a = (ints *)NXChunkMalloc(64, sizeof(NXChunk) + 4 * sizeof(int));
    ints *b = (ints *)NXChunkMalloc(16, 0);
    int i;

    CHECK(a && a->chunk.used == (int)(sizeof(NXChunk) + 4 * sizeof(int)));
    CHECK(a->chunk.allocated >= 64 && a->chunk.growby == 64);
    a = (ints *)NXChunkGrow(&a->chunk, sizeof(NXChunk) + 100 * sizeof(int));
    CHECK(a && a->chunk.allocated >= (int)(sizeof(NXChunk) + 100 * sizeof(int)));
    for (i = 0; i < 100; i++)
        a->values[i] = i * i;
    CHECK(b && b->chunk.used == (int)sizeof(NXChunk));
    b = (ints *)NXChunkCopy(&a->chunk, &b->chunk);
    CHECK(b->chunk.used == a->chunk.used && b->chunk.growby == 16 && b->values[99] == 9801);
    i = a->chunk.allocated;
    a = (ints *)NXChunkRealloc(&a->chunk);
    CHECK(a->chunk.allocated == i + 64 && a->values[50] == 2500);
    free(a);
    free(b);
}

/* Tests the character types of the NeXTSTEP character set. */
static void
check_ctype(void)
{
    CHECK(NXIsAlpha('a') && NXIsUpper('Q') && NXIsLower('q') && NXIsDigit('7'));
    CHECK(NXIsXDigit('f') && !NXIsXDigit('g') && NXIsSpace(' ') && NXIsSpace('\n'));
    CHECK(NXIsPunct('!') && NXIsCntrl(3) && NXIsPrint(' ') && !NXIsGraph(' '));
    CHECK(NXIsAlpha(0x81) && NXIsUpper(0x81) && NXIsLower(0xd5)); /* A-grave, a-grave */
    CHECK(NXToLower(0x81) == 0xd5 && NXToUpper(0xd5) == 0x81);
    CHECK(NXToLower(0xe1) == 0xf1 && NXToUpper(0xf1) == 0xe1); /* AE, ae */
    CHECK(NXToUpper(0xfb) == 0xfb);                            /* germandbls */
    CHECK(NXIsPunct(0xa0) && !NXIsAlpha(0xa0));                /* copyright */
    CHECK(NXIsSpace(0x80) && !NXIsAlpha(0xfe));
    CHECK(strcmp((char *)NXToAscii(0x89), "E") == 0); /* E-acute */
    CHECK(strcmp((char *)NXToAscii(0xe1), "AE") == 0);
    CHECK(strcmp((char *)NXToAscii(0xfb), "ss") == 0);
    CHECK(strcmp((char *)NXToAscii(0xa0), "(C)") == 0);
    CHECK(strcmp((char *)NXToAscii('x'), "x") == 0);
    CHECK(NXIsAscii(127) && !NXIsAscii(128));
    CHECK(NXToLower('A') == 'a' && NXToUpper('a') == 'A' && NXToUpper('1') == '1');
}

static int reported;

/* An error reporter that counts its calls. */
static void
count_report(NXHandler *errorState)
{
    reported = errorState->code;
}

/* Tests the error reporters and the top-level handler. */
static void
check_errors(void)
{
    NXHandler h;
    memset(&h, 0, sizeof(h));
    NXRegisterErrorReporter(NX_APP_ERROR_BASE, NX_APP_ERROR_BASE + 99, count_report);
    h.code = NX_APP_ERROR_BASE + 5;
    NXReportError(&h);
    CHECK(reported == NX_APP_ERROR_BASE + 5);
    reported = 0;
    NXRemoveErrorReporter(NX_APP_ERROR_BASE + 50);
    NXDefaultTopLevelErrorHandler(&h);
    CHECK(reported == 0);
    CHECK(NXTopLevelErrorHandler() == NXDefaultTopLevelErrorHandler);
    NX_ASSERT(1 == 1, "never");
}

static NXStream *mem;
static int seen;

/* Returns the text that the context wrote after the last call. */
static const char *
take(DPSContext ctxt)
{
    static char text[8192];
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

/* Counts a check that the new text is want. */
#define CHECK_TEXT(ctxt, want)                                                                     \
    do {                                                                                           \
        const char *got_ = take(ctxt);                                                             \
        checks++;                                                                                  \
        if (strcmp(got_, want) != 0) {                                                             \
            failures++;                                                                            \
            printf("FAIL line %d:\n  got  [%s]\n  want [%s]\n", __LINE__, got_, want);             \
        }                                                                                          \
    } while (0)

/* Tests the drawing functions. */
static void
check_drawing(DPSContext ctxt)
{
    NXRect r, list[2], clip;
    float grays[2] = {0.25, 0.75};
    int sides[2] = {NX_YMIN, NX_XMAX};
    unsigned char pixels[2] = {0x0f, 0xf0};
    const unsigned char *planes[5] = {pixels};
    NXPoint p = {3, 4};
    NXWindowDepth depth;
    int size = 1, w = 1, count = 9;

    NXSetRect(&r, 1, 2, 3, 4);
    NXRectFill(&r);
    CHECK_TEXT(ctxt, "1.0 2.0 3.0 4.0 rectfill\n");
    NXEraseRect(&r);
    CHECK_TEXT(ctxt, "gsave\n1.0 setgray\n1.0 2.0 3.0 4.0 rectfill\ngrestore\n");
    NXSetRect(&list[0], 0, 0, 1, 1);
    NXSetRect(&list[1], 5, 5, 2, 2);
    NXRectClipList(list, 2);
    CHECK_TEXT(ctxt, "[ 0.0 0.0 1.0 1.0 5.0 5.0 2.0 2.0 ]\nrectclip\n");
    NXRectFillListWithGrays(list, grays, 2);
    CHECK_TEXT(ctxt, "0.25 setgray\n0.0 0.0 1.0 1.0 rectfill\n"
                     "0.75 setgray\n5.0 5.0 2.0 2.0 rectfill\n");
    NXFrameRect(&r);
    CHECK_TEXT(ctxt, "1.0 2.0 3.0 1.0 rectfill\n1.0 5.0 3.0 1.0 rectfill\n"
                     "1.0 3.0 1.0 2.0 rectfill\n3.0 3.0 1.0 2.0 rectfill\n");
    NXHighlightRect(&r);
    CHECK_TEXT(ctxt, "1.0 2.0 3.0 4.0 12 compositerect\n");
    NXSetRect(&clip, 0, 0, 10, 2.5);
    CHECK(NXDrawTiledRects(&r, &clip, sides, grays, 2) == &r && rect_is(&r, 1, 3, 2, 3));
    /* The clip rectangle keeps the lower half of the first slice, and none of the second. */
    CHECK_TEXT(ctxt, "0.25 setgray\n1.0 2.0 3.0 0.5 rectfill\n0.75 setgray\n");
    NXSetColor(NX_COLORRED);
    CHECK_TEXT(ctxt, "1.0 0.0 0.0 setrgbcolor\n1.0 setalpha\n");
    NXSetColor(NXConvertGrayAlphaToColor(0.5, 0.25));
    CHECK_TEXT(ctxt, "0.5 setgray\n0.25 setalpha\n");
    NXDrawBitmap(&r, 2, 1, 4, 1, 4, 1, NO, NO, NX_OneIsWhiteColorSpace, planes);
    CHECK_TEXT(ctxt, "gsave 1 3 translate 2 3 scale\n2 1 4 [2 0 0 -1 0 1]\n{<0f\n>}\nimage\n"
                     "grestore\n");
    NXCopyBits(5, &r, &p);
    CHECK_TEXT(ctxt, "1.0 3.0 2.0 3.0 5 3.0 4.0 1 composite\n");
    NXSizeBitmap(&r, &size, &w, NULL, NULL, NULL, NULL, NULL);
    CHECK(size == 0 && w == 0);
    take(ctxt);
    NXCountWindows(&count);
    CHECK(count == 0);
    CHECK_TEXT(ctxt, "0 countwindowlist 0 printobject\n");
    NXSetGState(3);
    CHECK_TEXT(ctxt, "3 execuserobject setgstate\n");
    CHECK(NXColorSpaceFromDepth(NX_TwelveBitRGBDepth) == NX_RGBColorSpace);
    CHECK(NXBPSFromDepth(NX_TwelveBitRGBDepth) == 4 && NXBPSFromDepth(NX_DefaultDepth) == 2);
    CHECK(NXNumberOfColorComponents(NX_CMYKColorSpace) == 4);
    CHECK(NXGetBestDepth(&depth, 1, 8) && depth == NX_EightBitGrayDepth);
    CHECK(NXGetBestDepth(&depth, 3, 3) && depth == NX_TwelveBitRGBDepth);
    CHECK(!NXGetBestDepth(&depth, 3, 16) && depth == NX_TwentyFourBitRGBDepth);
}

/* Tests the tracking timers. */
static void
check_timers(void)
{
    NXEvent ev;
    NXTrackingTimer *t = NXBeginTimer(NULL, 0.02, 0.01);
    int n = 0;
    CHECK(t != NULL);
    while (n < 3 && DPSGetEvent(DPS_ALLCONTEXTS, &ev, NX_TIMERMASK, 2.0, 0))
        n++;
    CHECK(n == 3 && ev.type == NX_TIMER);
    NXEndTimer(t);
    CHECK(DPSGetEvent(DPS_ALLCONTEXTS, &ev, NX_TIMERMASK, 0.05, 0) == 0);
}

/* Runs the tests. */
int
main(void)
{
    DPSContext ctxt;
    check_rects();
    check_colors();
    check_streams();
    check_chunks();
    check_ctype();
    check_errors();
    mem = NXOpenMemory(NULL, 0, NX_WRITEONLY);
    ctxt = DPSCreateStreamContext(mem, 0, dps_ascii, dps_strings, NULL);
    DPSSetContext(ctxt);
    check_drawing(ctxt);
    check_timers();
    DPSDestroyContext(ctxt);
    NXCloseMemory(mem, NX_FREEBUFFER);
    printf("appkittest: %d of %d checks passed\n", checks - failures, checks);
    return failures != 0;
}
