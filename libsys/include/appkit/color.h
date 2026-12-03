/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Colors. An NXColor holds a color in one of four models (gray, RGB,
 * CMYK or HSB) and an optional alpha value. Use the functions to read
 * and change a color. Do not use the fields directly.
 */
#ifndef COLOR_H
#define COLOR_H

#include <objc/objc.h>
#include <objc/typedstream.h>
#include <stddef.h>

/* A color. The library sets the fields. */
typedef struct _NXColor {
    unsigned short colorField[6];
    const char *str;
} NXColor;

/* The alpha value that means "no alpha" (the color is opaque). */
#define NX_NOALPHA (-1.0)

#ifdef __cplusplus
extern "C" {
#endif

/* Make a color from components. The values are from 0.0 to 1.0. */
extern NXColor NXConvertRGBAToColor(float red, float green, float blue, float alpha);
extern NXColor NXConvertHSBAToColor(float hue, float saturation, float brightness, float alpha);
extern NXColor NXConvertCMYKAToColor(float cyan, float magenta, float yellow, float black,
                                     float alpha);
extern NXColor NXConvertGrayAlphaToColor(float gray, float alpha);

/* Get the components of a color. A NULL pointer is not written. */
extern void NXConvertColorToRGBA(NXColor color, float *red, float *green, float *blue,
                                 float *alpha);
extern void NXConvertColorToHSBA(NXColor color, float *hue, float *saturation, float *brightness,
                                 float *alpha);
extern void NXConvertColorToCMYKA(NXColor color, float *cyan, float *magenta, float *yellow,
                                  float *black, float *alpha);
extern void NXConvertColorToGrayAlpha(NXColor color, float *gray, float *alpha);

#define NXConvertRGBToColor(r, g, b) NXConvertRGBAToColor(r, g, b, NX_NOALPHA)
#define NXConvertHSBToColor(h, s, b) NXConvertHSBAToColor(h, s, b, NX_NOALPHA)
#define NXConvertCMYKToColor(c, m, y, k) NXConvertCMYKAToColor(c, m, y, k, NX_NOALPHA)
#define NXConvertGrayToColor(g) NXConvertGrayAlphaToColor(g, NX_NOALPHA)
#define NXConvertColorToRGB(color, r, g, b) NXConvertColorToRGBA(color, r, g, b, NULL)
#define NXConvertColorToHSB(color, h, s, b) NXConvertColorToHSBA(color, h, s, b, NULL)
#define NXConvertColorToCMYK(color, c, m, y, k) NXConvertColorToCMYKA(color, c, m, y, k, NULL)
#define NXConvertColorToGray(color, g) NXConvertColorToGrayAlpha(color, g, NULL)

/* Get one component of a color. */
extern float NXRedComponent(NXColor color);
extern float NXBlueComponent(NXColor color);
extern float NXGreenComponent(NXColor color);
extern float NXGrayComponent(NXColor color);
extern float NXHueComponent(NXColor color);
extern float NXSaturationComponent(NXColor color);
extern float NXBrightnessComponent(NXColor color);
extern float NXCyanComponent(NXColor color);
extern float NXYellowComponent(NXColor color);
extern float NXMagentaComponent(NXColor color);
extern float NXBlackComponent(NXColor color);
extern float NXAlphaComponent(NXColor color);

/* Return a color with one component changed. */
extern NXColor NXChangeRedComponent(NXColor color, float value);
extern NXColor NXChangeBlueComponent(NXColor color, float value);
extern NXColor NXChangeGreenComponent(NXColor color, float value);
extern NXColor NXChangeGrayComponent(NXColor color, float value);
extern NXColor NXChangeHueComponent(NXColor color, float value);
extern NXColor NXChangeSaturationComponent(NXColor color, float value);
extern NXColor NXChangeBrightnessComponent(NXColor color, float value);
extern NXColor NXChangeCyanComponent(NXColor color, float value);
extern NXColor NXChangeYellowComponent(NXColor color, float value);
extern NXColor NXChangeMagentaComponent(NXColor color, float value);
extern NXColor NXChangeBlackComponent(NXColor color, float value);
extern NXColor NXChangeAlphaComponent(NXColor color, float value);

/* Write a color to a typed stream, and read it. */
extern void NXWriteColor(NXTypedStream *stream, NXColor color);
extern NXColor NXReadColor(NXTypedStream *stream);

/* Write a color to a pasteboard (type NXColorPboardType), and read it.
 * The pasteboard must have the type. If there is no color, read gives
 * black. */
extern void NXWriteColorToPasteboard(id pasteboard, NXColor color);
extern NXColor NXReadColorFromPasteboard(id pasteboard);

/* Return YES if the two colors are the same. */
extern BOOL NXEqualColor(NXColor a, NXColor b);

/* Set the color of the current context. */
extern void NXSetColor(NXColor color);

/* Return the name of the color list and the name of a named color, or NULL. */
extern const char *NXColorListName(NXColor color);
extern const char *NXColorName(NXColor color);

/*
 * Find a named color. This library knows the colors of the color list
 * "NeXT" (or a NULL list name): black, white, gray, lightGray,
 * darkGray, red, green, blue, cyan, yellow, magenta, orange, purple,
 * brown and clear.
 */
extern BOOL NXFindColorNamed(const char *colorList, const char *colorName, NXColor *color);

#ifdef __cplusplus
}
#endif

#define NX_COLORBLACK NXConvertGrayToColor(0.0)
#define NX_COLORWHITE NXConvertGrayToColor(1.0)
#define NX_COLORGRAY NXConvertGrayToColor(0.5)
#define NX_COLORLTGRAY NXConvertGrayToColor(2. / 3.)
#define NX_COLORDKGRAY NXConvertGrayToColor(1. / 3.)
#define NX_COLORRED NXConvertRGBToColor(1.0, 0.0, 0.0)
#define NX_COLORGREEN NXConvertRGBToColor(0.0, 1.0, 0.0)
#define NX_COLORBLUE NXConvertRGBToColor(0.0, 0.0, 1.0)
#define NX_COLORCYAN NXConvertRGBToColor(0.0, 1.0, 1.0)
#define NX_COLORYELLOW NXConvertRGBToColor(1.0, 1.0, 0.0)
#define NX_COLORMAGENTA NXConvertRGBToColor(1.0, 0.0, 1.0)
#define NX_COLORORANGE NXConvertRGBToColor(1.0, 0.5, 0.0)
#define NX_COLORPURPLE NXConvertRGBToColor(0.5, 0.0, 0.5)
#define NX_COLORBROWN NXConvertRGBToColor(0.6, 0.4, 0.2)
#define NX_COLORCLEAR NXConvertGrayAlphaToColor(0.0, 0.0)

#endif /* COLOR_H */
