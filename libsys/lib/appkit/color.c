/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Colors.
 *
 * The fields of an NXColor are:
 *   colorField[0]  the model (MODEL_GRAY, MODEL_RGB, MODEL_CMYK or
 *                  MODEL_HSB), plus HAS_ALPHA if the color has alpha
 *   colorField[1-4] the components, from 0 to 65535
 *   colorField[5]  the alpha value, from 0 to 65535
 * A color with all fields 0 is black.
 */
#include <appkit/color.h>
#include <dpsclient/wraps.h>
#include <math.h>
#include <string.h>

#define MODEL_GRAY 1
#define MODEL_RGB 2
#define MODEL_CMYK 3
#define MODEL_HSB 4
#define MODEL_MASK 0xff
#define HAS_ALPHA 0x100

/* Changes a value from 0.0 to 1.0 to a field value. */
static unsigned short
to_field(float v)
{
    if (!(v > 0))
        return 0;
    if (v >= 1)
        return 65535;
    return (unsigned short)(v * 65535.0f + 0.5f);
}

/*
 * Changes a field value to a value from 0.0 to 1.0, rounded to four
 * decimal places. Thus 0.5 becomes 0.5 again (not 0.500008).
 */
static float
from_field(unsigned short f)
{
    return floorf(f / 65535.0f * 10000.0f + 0.5f) / 10000.0f;
}

/* Makes a color from a model, four components and alpha. */
static NXColor
make(int model, float a, float b, float c, float d, float alpha)
{
    NXColor col;
    memset(&col, 0, sizeof(col));
    col.colorField[0] = model;
    col.colorField[1] = to_field(a);
    col.colorField[2] = to_field(b);
    col.colorField[3] = to_field(c);
    col.colorField[4] = to_field(d);
    if (alpha >= 0) {
        col.colorField[0] |= HAS_ALPHA;
        col.colorField[5] = to_field(alpha);
    }
    return col;
}

/* Returns the alpha of a color for make: -1 if it has no alpha. */
static float
alpha_of(NXColor c)
{
    return (c.colorField[0] & HAS_ALPHA) ? from_field(c.colorField[5]) : (float)NX_NOALPHA;
}

/* Makes a color from RGB components and alpha. */
NXColor
NXConvertRGBAToColor(float red, float green, float blue, float alpha)
{
    return make(MODEL_RGB, red, green, blue, 0, alpha);
}

/* Makes a color from HSB components and alpha. */
NXColor
NXConvertHSBAToColor(float hue, float saturation, float brightness, float alpha)
{
    return make(MODEL_HSB, hue, saturation, brightness, 0, alpha);
}

/* Makes a color from CMYK components and alpha. */
NXColor
NXConvertCMYKAToColor(float cyan, float magenta, float yellow, float black, float alpha)
{
    return make(MODEL_CMYK, cyan, magenta, yellow, black, alpha);
}

/* Makes a color from a gray value and alpha. */
NXColor
NXConvertGrayAlphaToColor(float gray, float alpha)
{
    return make(MODEL_GRAY, gray, 0, 0, 0, alpha);
}

/* Changes HSB values to RGB values. */
static void
hsb_to_rgb(float h, float s, float v, float *r, float *g, float *b)
{
    float f, p, q, t;
    int i;
    if (s <= 0) {
        *r = *g = *b = v;
        return;
    }
    h = h * 6;
    if (h >= 6)
        h = 0;
    i = (int)h;
    f = h - i;
    p = v * (1 - s);
    q = v * (1 - s * f);
    t = v * (1 - s * (1 - f));
    switch (i) {
    case 0:
        *r = v, *g = t, *b = p;
        break;
    case 1:
        *r = q, *g = v, *b = p;
        break;
    case 2:
        *r = p, *g = v, *b = t;
        break;
    case 3:
        *r = p, *g = q, *b = v;
        break;
    case 4:
        *r = t, *g = p, *b = v;
        break;
    default:
        *r = v, *g = p, *b = q;
        break;
    }
}

/* Changes RGB values to HSB values. */
static void
rgb_to_hsb(float r, float g, float b, float *h, float *s, float *v)
{
    float max = r > g ? (r > b ? r : b) : (g > b ? g : b);
    float min = r < g ? (r < b ? r : b) : (g < b ? g : b);
    float d = max - min;
    *v = max;
    *s = max > 0 ? d / max : 0;
    if (d <= 0) {
        *h = 0;
        return;
    }
    if (r == max)
        *h = (g - b) / d;
    else if (g == max)
        *h = 2 + (b - r) / d;
    else
        *h = 4 + (r - g) / d;
    *h /= 6;
    if (*h < 0)
        *h += 1;
}

/* Gets the RGB values of a color in any model. */
static void
get_rgb(NXColor c, float *r, float *g, float *b)
{
    float a = from_field(c.colorField[1]), x = from_field(c.colorField[2]);
    float y = from_field(c.colorField[3]), k = from_field(c.colorField[4]);
    switch (c.colorField[0] & MODEL_MASK) {
    case MODEL_RGB:
        *r = a, *g = x, *b = y;
        break;
    case MODEL_CMYK:
        *r = 1 - (a + k > 1 ? 1 : a + k);
        *g = 1 - (x + k > 1 ? 1 : x + k);
        *b = 1 - (y + k > 1 ? 1 : y + k);
        break;
    case MODEL_HSB:
        hsb_to_rgb(a, x, y, r, g, b);
        break;
    default:
        *r = *g = *b = a;
        break;
    }
}

/* Stores v at p if p is not NULL. */
static void
put(float *p, float v)
{
    if (p)
        *p = v;
}

/* Gets the RGB components and alpha of a color. */
void
NXConvertColorToRGBA(NXColor color, float *red, float *green, float *blue, float *alpha)
{
    float r, g, b;
    get_rgb(color, &r, &g, &b);
    put(red, r);
    put(green, g);
    put(blue, b);
    put(alpha, NXAlphaComponent(color));
}

/* Gets the HSB components and alpha of a color. */
void
NXConvertColorToHSBA(NXColor color, float *hue, float *saturation, float *brightness, float *alpha)
{
    float r, g, b, h, s, v;
    if ((color.colorField[0] & MODEL_MASK) == MODEL_HSB) {
        h = from_field(color.colorField[1]);
        s = from_field(color.colorField[2]);
        v = from_field(color.colorField[3]);
    } else {
        get_rgb(color, &r, &g, &b);
        rgb_to_hsb(r, g, b, &h, &s, &v);
    }
    put(hue, h);
    put(saturation, s);
    put(brightness, v);
    put(alpha, NXAlphaComponent(color));
}

/* Gets the CMYK components and alpha of a color. */
void
NXConvertColorToCMYKA(NXColor color, float *cyan, float *magenta, float *yellow, float *black,
                      float *alpha)
{
    float c, m, y, k, r, g, b;
    if ((color.colorField[0] & MODEL_MASK) == MODEL_CMYK) {
        c = from_field(color.colorField[1]);
        m = from_field(color.colorField[2]);
        y = from_field(color.colorField[3]);
        k = from_field(color.colorField[4]);
    } else {
        get_rgb(color, &r, &g, &b);
        c = 1 - r, m = 1 - g, y = 1 - b;
        k = c < m ? (c < y ? c : y) : (m < y ? m : y);
        c -= k, m -= k, y -= k;
    }
    put(cyan, c);
    put(magenta, m);
    put(yellow, y);
    put(black, k);
    put(alpha, NXAlphaComponent(color));
}

/* Gets the gray value and alpha of a color. */
void
NXConvertColorToGrayAlpha(NXColor color, float *gray, float *alpha)
{
    float r, g, b, v;
    if ((color.colorField[0] & MODEL_MASK) <= MODEL_GRAY) {
        v = from_field(color.colorField[1]);
    } else {
        get_rgb(color, &r, &g, &b);
        v = 0.3f * r + 0.59f * g + 0.11f * b;
    }
    put(gray, v);
    put(alpha, NXAlphaComponent(color));
}

/* Returns the red component. */
float
NXRedComponent(NXColor color)
{
    float v;
    NXConvertColorToRGBA(color, &v, NULL, NULL, NULL);
    return v;
}

/* Returns the green component. */
float
NXGreenComponent(NXColor color)
{
    float v;
    NXConvertColorToRGBA(color, NULL, &v, NULL, NULL);
    return v;
}

/* Returns the blue component. */
float
NXBlueComponent(NXColor color)
{
    float v;
    NXConvertColorToRGBA(color, NULL, NULL, &v, NULL);
    return v;
}

/* Returns the gray value. */
float
NXGrayComponent(NXColor color)
{
    float v;
    NXConvertColorToGrayAlpha(color, &v, NULL);
    return v;
}

/* Returns the hue. */
float
NXHueComponent(NXColor color)
{
    float v;
    NXConvertColorToHSBA(color, &v, NULL, NULL, NULL);
    return v;
}

/* Returns the saturation. */
float
NXSaturationComponent(NXColor color)
{
    float v;
    NXConvertColorToHSBA(color, NULL, &v, NULL, NULL);
    return v;
}

/* Returns the brightness. */
float
NXBrightnessComponent(NXColor color)
{
    float v;
    NXConvertColorToHSBA(color, NULL, NULL, &v, NULL);
    return v;
}

/* Returns the cyan component. */
float
NXCyanComponent(NXColor color)
{
    float v;
    NXConvertColorToCMYKA(color, &v, NULL, NULL, NULL, NULL);
    return v;
}

/* Returns the magenta component. */
float
NXMagentaComponent(NXColor color)
{
    float v;
    NXConvertColorToCMYKA(color, NULL, &v, NULL, NULL, NULL);
    return v;
}

/* Returns the yellow component. */
float
NXYellowComponent(NXColor color)
{
    float v;
    NXConvertColorToCMYKA(color, NULL, NULL, &v, NULL, NULL);
    return v;
}

/* Returns the black component. */
float
NXBlackComponent(NXColor color)
{
    float v;
    NXConvertColorToCMYKA(color, NULL, NULL, NULL, &v, NULL);
    return v;
}

/* Returns the alpha value: 1.0 if the color has no alpha. */
float
NXAlphaComponent(NXColor color)
{
    return (color.colorField[0] & HAS_ALPHA) ? from_field(color.colorField[5]) : 1.0f;
}

/* Changes component i (0 to 2) of the RGB model. */
static NXColor
change_rgb(NXColor c, int i, float v)
{
    float x[3];
    get_rgb(c, &x[0], &x[1], &x[2]);
    x[i] = v;
    return make(MODEL_RGB, x[0], x[1], x[2], 0, alpha_of(c));
}

/* Changes component i (0 to 2) of the HSB model. */
static NXColor
change_hsb(NXColor c, int i, float v)
{
    float x[3];
    NXConvertColorToHSBA(c, &x[0], &x[1], &x[2], NULL);
    x[i] = v;
    return make(MODEL_HSB, x[0], x[1], x[2], 0, alpha_of(c));
}

/* Changes component i (0 to 3) of the CMYK model. */
static NXColor
change_cmyk(NXColor c, int i, float v)
{
    float x[4];
    NXConvertColorToCMYKA(c, &x[0], &x[1], &x[2], &x[3], NULL);
    x[i] = v;
    return make(MODEL_CMYK, x[0], x[1], x[2], x[3], alpha_of(c));
}

/* Returns the color with a new red component. */
NXColor
NXChangeRedComponent(NXColor color, float value)
{
    return change_rgb(color, 0, value);
}

/* Returns the color with a new green component. */
NXColor
NXChangeGreenComponent(NXColor color, float value)
{
    return change_rgb(color, 1, value);
}

/* Returns the color with a new blue component. */
NXColor
NXChangeBlueComponent(NXColor color, float value)
{
    return change_rgb(color, 2, value);
}

/* Returns a gray color with the new value and the same alpha. */
NXColor
NXChangeGrayComponent(NXColor color, float value)
{
    return make(MODEL_GRAY, value, 0, 0, 0, alpha_of(color));
}

/* Returns the color with a new hue. */
NXColor
NXChangeHueComponent(NXColor color, float value)
{
    return change_hsb(color, 0, value);
}

/* Returns the color with a new saturation. */
NXColor
NXChangeSaturationComponent(NXColor color, float value)
{
    return change_hsb(color, 1, value);
}

/* Returns the color with a new brightness. */
NXColor
NXChangeBrightnessComponent(NXColor color, float value)
{
    return change_hsb(color, 2, value);
}

/* Returns the color with a new cyan component. */
NXColor
NXChangeCyanComponent(NXColor color, float value)
{
    return change_cmyk(color, 0, value);
}

/* Returns the color with a new magenta component. */
NXColor
NXChangeMagentaComponent(NXColor color, float value)
{
    return change_cmyk(color, 1, value);
}

/* Returns the color with a new yellow component. */
NXColor
NXChangeYellowComponent(NXColor color, float value)
{
    return change_cmyk(color, 2, value);
}

/* Returns the color with a new black component. */
NXColor
NXChangeBlackComponent(NXColor color, float value)
{
    return change_cmyk(color, 3, value);
}

/* Returns the color with a new alpha value. NX_NOALPHA removes the alpha. */
NXColor
NXChangeAlphaComponent(NXColor color, float value)
{
    if (value < 0) {
        color.colorField[0] &= ~HAS_ALPHA;
        color.colorField[5] = 0;
    } else {
        color.colorField[0] |= HAS_ALPHA;
        color.colorField[5] = to_field(value);
    }
    color.str = NULL;
    return color;
}

/* Writes a color to a typed stream: the six fields. */
void
NXWriteColor(NXTypedStream *stream, NXColor color)
{
    NXWriteArray(stream, "s", 6, color.colorField);
}

/* Reads a color from a typed stream. */
NXColor
NXReadColor(NXTypedStream *stream)
{
    NXColor color;
    memset(&color, 0, sizeof(color));
    NXReadArray(stream, "s", 6, color.colorField);
    return color;
}

/* Returns YES if the two colors have the same fields. */
BOOL
NXEqualColor(NXColor a, NXColor b)
{
    if ((a.colorField[0] & MODEL_MASK) == 0)
        a.colorField[0] |= MODEL_GRAY;
    if ((b.colorField[0] & MODEL_MASK) == 0)
        b.colorField[0] |= MODEL_GRAY;
    return memcmp(a.colorField, b.colorField, sizeof(a.colorField)) == 0;
}

/* Sets the color of the current context in the model of the color. */
void
NXSetColor(NXColor color)
{
    float a = from_field(color.colorField[1]), b = from_field(color.colorField[2]);
    float c = from_field(color.colorField[3]), d = from_field(color.colorField[4]);
    switch (color.colorField[0] & MODEL_MASK) {
    case MODEL_RGB:
        PSsetrgbcolor(a, b, c);
        break;
    case MODEL_CMYK:
        PSsetcmykcolor(a, b, c, d);
        break;
    case MODEL_HSB:
        PSsethsbcolor(a, b, c);
        break;
    default:
        PSsetgray(a);
        break;
    }
    PSsetalpha(NXAlphaComponent(color));
}

/* The named colors of the "NeXT" color list. */
static const struct {
    const char *name;
    int model;
    float a, b, c, alpha;
} named_colors[] = {
    {"black", MODEL_GRAY, 0, 0, 0, -1},
    {"white", MODEL_GRAY, 1, 0, 0, -1},
    {"gray", MODEL_GRAY, 0.5f, 0, 0, -1},
    {"lightGray", MODEL_GRAY, 2.0f / 3.0f, 0, 0, -1},
    {"darkGray", MODEL_GRAY, 1.0f / 3.0f, 0, 0, -1},
    {"red", MODEL_RGB, 1, 0, 0, -1},
    {"green", MODEL_RGB, 0, 1, 0, -1},
    {"blue", MODEL_RGB, 0, 0, 1, -1},
    {"cyan", MODEL_RGB, 0, 1, 1, -1},
    {"yellow", MODEL_RGB, 1, 1, 0, -1},
    {"magenta", MODEL_RGB, 1, 0, 1, -1},
    {"orange", MODEL_RGB, 1, 0.5f, 0, -1},
    {"purple", MODEL_RGB, 0.5f, 0, 0.5f, -1},
    {"brown", MODEL_RGB, 0.6f, 0.4f, 0.2f, -1},
    {"clear", MODEL_GRAY, 0, 0, 0, 0},
};

/* Returns the color list name of a named color, or NULL. */
const char *
NXColorListName(NXColor color)
{
    return color.str ? "NeXT" : NULL;
}

/* Returns the name of a named color, or NULL. */
const char *
NXColorName(NXColor color)
{
    return color.str;
}

/* Finds a color of the "NeXT" color list. */
BOOL
NXFindColorNamed(const char *colorList, const char *colorName, NXColor *color)
{
    unsigned int i;
    if (!colorName || (colorList && strcmp(colorList, "NeXT") != 0))
        return NO;
    for (i = 0; i < sizeof(named_colors) / sizeof(named_colors[0]); i++)
        if (strcmp(named_colors[i].name, colorName) == 0) {
            if (color) {
                *color = make(named_colors[i].model, named_colors[i].a, named_colors[i].b,
                              named_colors[i].c, 0, named_colors[i].alpha);
                color->str = named_colors[i].name;
            }
            return YES;
        }
    return NO;
}
