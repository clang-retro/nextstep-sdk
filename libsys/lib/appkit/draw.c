/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Drawing functions, bitmaps and window depths. The functions send
 * PostScript language to the current Display PostScript context.
 *
 * This SDK has no window server. Thus the functions that read from the
 * screen (NXReadPixel, NXReadBitmap and NXSizeBitmap) get zero values.
 */
#include <appkit/graphics.h>
#include <appkit/publicWraps.h>
#include <dpsclient/wraps.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/* Fills a rectangle with the current color. */
void
NXRectFill(const NXRect *aRect)
{
    PSrectfill(aRect->origin.x, aRect->origin.y, aRect->size.width, aRect->size.height);
}

/* Fills each rectangle with the current color. */
void
NXRectFillList(const NXRect *rects, int count)
{
    int i;
    for (i = 0; i < count; i++)
        NXRectFill(&rects[i]);
}

/* Fills each rectangle with its gray value. */
void
NXRectFillListWithGrays(const NXRect *rects, const float *grays, int count)
{
    int i;
    for (i = 0; i < count; i++) {
        PSsetgray(grays[i]);
        NXRectFill(&rects[i]);
    }
}

/* Intersects the clipping path with the rectangle. */
void
NXRectClip(const NXRect *aRect)
{
    PSrectclip(aRect->origin.x, aRect->origin.y, aRect->size.width, aRect->size.height);
}

/* Intersects the clipping path with the union of the rectangles. */
void
NXRectClipList(const NXRect *rects, int count)
{
    DPSContext ctxt = DPSGetCurrentContext();
    if (!ctxt || count <= 0)
        return;
    if (count == 1) {
        NXRectClip(rects);
        return;
    }
    PSsendfloatarray((const float *)rects, count * 4);
    DPSPrintf(ctxt, "rectclip\n");
}

/* Fills the rectangle with white, and keeps the current color. */
void
NXEraseRect(const NXRect *aRect)
{
    PSgsave();
    PSsetgray(NX_WHITE);
    NXRectFill(aRect);
    PSgrestore();
}

/* Highlights the rectangle with the NX_HIGHLIGHT compositing operation. */
void
NXHighlightRect(const NXRect *aRect)
{
    PScompositerect(aRect->origin.x, aRect->origin.y, aRect->size.width, aRect->size.height,
                    NX_HIGHLIGHT);
}

/* Draws a frame of the width inside the rectangle, in the current color. */
void
NXFrameRectWithWidth(const NXRect *aRect, NXCoord frameWidth)
{
    static const int sides[4] = {NX_YMIN, NX_YMAX, NX_XMIN, NX_XMAX};
    NXRect rest = *aRect, slice;
    int i;
    for (i = 0; i < 4; i++) {
        NXDivideRect(&rest, &slice, frameWidth, sides[i]);
        if (!NXEmptyRect(&slice))
            NXRectFill(&slice);
    }
}

/* Draws a frame of the width 1.0 inside the rectangle. */
void
NXFrameRect(const NXRect *aRect)
{
    NXFrameRectWithWidth(aRect, 1.0);
}

/* Fills the part of r that is in clipRect (all of r if clipRect is NULL). */
static void
fill_clipped(const NXRect *r, const NXRect *clipRect)
{
    NXRect part = *r;
    if (clipRect && !NXIntersectionRect(clipRect, &part))
        return;
    if (!NXEmptyRect(&part))
        NXRectFill(&part);
}

/*
 * For each side, cuts a slice of the width 1.0 from that side of
 * boundsRect and fills it with the gray. Fills only the part that is
 * in clipRect. Returns boundsRect, which holds the remainder.
 */
NXRect *
NXDrawTiledRects(NXRect *boundsRect, const NXRect *clipRect, const int *sides, const float *grays,
                 int count)
{
    int i;
    for (i = 0; i < count; i++) {
        NXRect slice;
        NXDivideRect(boundsRect, &slice, 1.0, sides[i]);
        PSsetgray(grays[i]);
        fill_clipped(&slice, clipRect);
    }
    return boundsRect;
}

/* Draws the tiled edges, then fills the remainder with the gray fill. */
static void
draw_bezel(const NXRect *aRect, const NXRect *clipRect, const int *sides, const float *grays,
           int count, float fill)
{
    NXRect r = *aRect;
    NXDrawTiledRects(&r, clipRect, sides, grays, count);
    PSsetgray(fill);
    fill_clipped(&r, clipRect);
}

/* Draws a raised button: white top and left edges, black and dark gray bottom and right edges. */
void
NXDrawButton(const NXRect *aRect, const NXRect *clipRect)
{
    static const int sides[] = {NX_YMIN, NX_XMAX, NX_YMAX, NX_XMIN, NX_YMIN, NX_XMAX};
    static const float grays[] = {NX_BLACK, NX_BLACK, NX_WHITE, NX_WHITE, NX_DKGRAY, NX_DKGRAY};
    draw_bezel(aRect, clipRect, sides, grays, 6, NX_LTGRAY);
}

/* The edges of a sunken bezel. */
static const int bezel_sides[] = {NX_YMAX, NX_XMIN, NX_YMIN, NX_XMAX, NX_YMAX, NX_XMIN};
static const float bezel_grays[] = {NX_DKGRAY, NX_DKGRAY, NX_WHITE, NX_WHITE, NX_BLACK, NX_BLACK};

/* Draws a sunken bezel with a white interior. */
void
NXDrawWhiteBezel(const NXRect *aRect, const NXRect *clipRect)
{
    draw_bezel(aRect, clipRect, bezel_sides, bezel_grays, 6, NX_WHITE);
}

/* Draws a sunken bezel with a light gray interior. */
void
NXDrawGrayBezel(const NXRect *aRect, const NXRect *clipRect)
{
    draw_bezel(aRect, clipRect, bezel_sides, bezel_grays, 6, NX_LTGRAY);
}

/* Draws a groove: a sunken line, then a raised line, around a light gray interior. */
void
NXDrawGroove(const NXRect *aRect, const NXRect *clipRect)
{
    static const int sides[] = {NX_YMAX, NX_XMIN, NX_YMIN, NX_XMAX,
                                NX_YMAX, NX_XMIN, NX_YMIN, NX_XMAX};
    static const float grays[] = {NX_DKGRAY, NX_DKGRAY, NX_WHITE,  NX_WHITE,
                                  NX_WHITE,  NX_WHITE,  NX_DKGRAY, NX_DKGRAY};
    draw_bezel(aRect, clipRect, sides, grays, 8, NX_LTGRAY);
}

/* Copies a rectangle of the graphics state sgnum to dPoint (NX_COPY). */
void
NXCopyBits(int sgnum, const NXRect *sRect, const NXPoint *dPoint)
{
    PScomposite(sRect->origin.x, sRect->origin.y, sRect->size.width, sRect->size.height, sgnum,
                dPoint->x, dPoint->y, NX_COPY);
}

/*
 * Copies a rectangle of the graphics state srcGState to the origin of
 * destRect. The function does not scale the image.
 */
void
NXCopyBitmapFromGState(int srcGState, const NXRect *srcRect, const NXRect *destRect)
{
    NXCopyBits(srcGState, srcRect, &destRect->origin);
}

/* Returns the color space of a window depth. */
NXColorSpace
NXColorSpaceFromDepth(NXWindowDepth depth)
{
    if (depth == NX_DefaultDepth)
        return NX_OneIsWhiteColorSpace;
    return (NXColorSpace)((int)depth >> 8);
}

/* Returns the bits per sample of a window depth. */
int
NXBPSFromDepth(NXWindowDepth depth)
{
    if (depth == NX_DefaultDepth)
        return 2;
    return (int)depth & 0xff;
}

/* Returns the number of color components of a color space. */
int
NXNumberOfColorComponents(NXColorSpace colorSpace)
{
    switch (colorSpace) {
    case NX_RGBColorSpace:
        return 3;
    case NX_CMYKColorSpace:
        return 4;
    default:
        return 1;
    }
}

/*
 * Selects the smallest window depth that has numColors components and
 * bps bits per sample. Returns NO if no depth is sufficient; then depth
 * gets the largest depth.
 */
BOOL
NXGetBestDepth(NXWindowDepth *depth, int numColors, int bps)
{
    NXWindowDepth d;
    if (numColors <= 1)
        d = bps <= 2 ? NX_TwoBitGrayDepth : NX_EightBitGrayDepth;
    else
        d = bps <= 2   ? NX_EightBitRGBDepth
            : bps <= 4 ? NX_TwelveBitRGBDepth
                       : NX_TwentyFourBitRGBDepth;
    if (depth)
        *depth = d;
    return numColors <= 3 && bps <= NXBPSFromDepth(d);
}

/* Waits until the current context completes its code. */
void
NXPing(void)
{
    DPSContext ctxt = DPSGetCurrentContext();
    if (ctxt)
        DPSWaitContext(ctxt);
}

/* Writes count bytes as a hexadecimal string in a procedure: {<...>}. */
static void
write_hex_proc(DPSContext ctxt, const unsigned char *data, int count)
{
    static const char hex[] = "0123456789abcdef";
    char line[66];
    int i, n = 0;
    DPSWritePostScript(ctxt, "{<", 2);
    for (i = 0; i < count; i++) {
        line[n++] = hex[data[i] >> 4];
        line[n++] = hex[data[i] & 15];
        if (n == 64 || i == count - 1) {
            line[n++] = '\n';
            DPSWritePostScript(ctxt, line, n);
            n = 0;
        }
    }
    DPSWritePostScript(ctxt, ">}\n", 3);
}

/*
 * Draws a bitmap in the rectangle. The function sends the image
 * operator (one gray sample without alpha), the colorimage operator or
 * the alphaimage operator, with the data as hexadecimal strings.
 */
void
NXDrawBitmap(const NXRect *rect, int width, int height, int bps, int spp, int bpp, int bpr,
             BOOL isPlanar, BOOL hasAlpha, NXColorSpace colorSpace,
             const unsigned char *const data[5])
{
    DPSContext ctxt = DPSGetCurrentContext();
    int planes = isPlanar ? spp : 1, colors = hasAlpha ? spp - 1 : spp, i;
    (void)bpp;
    if (!ctxt || width <= 0 || height <= 0 || spp <= 0 || !data)
        return;
    if (bpr <= 0)
        bpr = (width * bps * (isPlanar ? 1 : spp) + 7) / 8;
    DPSPrintf(ctxt, "gsave %g %g translate %g %g scale\n", (double)rect->origin.x,
              (double)rect->origin.y, (double)rect->size.width, (double)rect->size.height);
    if (colorSpace == NX_OneIsBlackColorSpace)
        DPSPrintf(ctxt, "{1 exch sub} settransfer\n");
    DPSPrintf(ctxt, "%d %d %d [%d 0 0 %d 0 %d]\n", width, height, bps, width, -height, height);
    for (i = 0; i < planes; i++)
        write_hex_proc(ctxt, data[i], bpr * height);
    if (hasAlpha)
        DPSPrintf(ctxt, "%s %d alphaimage\n", isPlanar ? "true" : "false", colors);
    else if (spp == 1)
        DPSPrintf(ctxt, "image\n");
    else
        DPSPrintf(ctxt, "%s %d colorimage\n", isPlanar ? "true" : "false", colors);
    DPSPrintf(ctxt, "grestore\n");
}

/*
 * Gets the size of the bitmap of the rectangle with the sizeimage
 * operator. Without a window server, the values are zero.
 */
void
NXSizeBitmap(const NXRect *rect, int *size, int *width, int *height, int *bps, int *spp,
             int *planarConfig, int *photoInt)
{
    int dw = 0, dh = 0, depth = 0, multiproc = 0, numColors = 0, bytes;
    float m[6];
    PSsizeimage(rect->origin.x, rect->origin.y, rect->size.width, rect->size.height, &dw, &dh,
                &depth, m, &multiproc, &numColors);
    bytes = ((dw * depth * (multiproc ? 1 : numColors) + 7) / 8) * dh * (multiproc ? numColors : 1);
    if (size)
        *size = bytes;
    if (width)
        *width = dw;
    if (height)
        *height = dh;
    if (bps)
        *bps = depth;
    if (spp)
        *spp = numColors;
    if (planarConfig)
        *planarConfig = multiproc ? NX_PLANAR : NX_MESHED;
    if (photoInt)
        *photoInt = numColors == 1 ? 1 : 2;
}

/*
 * Reads the bitmap of the rectangle into the data buffers. Without a
 * window server, the function sets the data to zero.
 */
void
NXReadBitmap(const NXRect *rect, int w, int h, int bps, int spp, int planarConfig, int photoInt,
             void *data1, void *data2, void *data3, void *data4, void *data5)
{
    void *data[5];
    int planar = planarConfig == NX_PLANAR, planes = planar ? spp : 1, i;
    int bytes = ((w * bps * (planar ? 1 : spp) + 7) / 8) * h;
    (void)rect;
    (void)photoInt;
    data[0] = data1, data[1] = data2, data[2] = data3, data[3] = data4, data[4] = data5;
    for (i = 0; i < planes && i < 5; i++)
        if (data[i] && bytes > 0)
            memset(data[i], 0, bytes);
}

/* Returns the color of the pixel at the point. Without a window server, it is black. */
NXColor
NXReadPixel(const NXPoint *p)
{
    int dw, dh, depth, multiproc, numColors;
    float m[6];
    PSsizeimage(p->x, p->y, 1, 1, &dw, &dh, &depth, m, &multiproc, &numColors);
    return NXConvertGrayAlphaToColor(0, NX_NOALPHA);
}

/* Changes a window number to a global window number (the same number). */
void
NXConvertWinNumToGlobal(int winNum, unsigned int *globalNum)
{
    if (globalNum)
        *globalNum = winNum;
}

/* Changes a global window number to a window number (the same number). */
void
NXConvertGlobalToWinNum(int globalNum, unsigned int *winNum)
{
    if (winNum)
        *winNum = globalNum;
}

/* Gets the number of windows of the current context. */
void
NXCountWindows(int *count)
{
    PScountwindowlist(0, count);
}

/* Gets the window numbers of the current context. */
void
NXWindowList(int size, int list[])
{
    PSwindowlist(0, size, list);
}

/* Copies the current graphics state to the user object gs. */
void
NXCopyCurrentGState(int gs)
{
    DPSContext ctxt = DPSGetCurrentContext();
    if (ctxt)
        DPSPrintf(ctxt, "%d execuserobject currentgstate pop\n", gs);
}

/* Sets the current graphics state from the user object gs. */
void
NXSetGState(int gs)
{
    DPSContext ctxt = DPSGetCurrentContext();
    if (ctxt)
        DPSPrintf(ctxt, "%d execuserobject setgstate\n", gs);
}

/* Makes a beep: writes the bell character to a terminal on the standard error. */
void
NXBeep(void)
{
    if (isatty(2))
        (void)write(2, "\a", 1);
}
