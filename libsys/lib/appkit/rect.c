/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Rectangle functions and the typed stream functions for points, sizes and rectangles. */
#include <appkit/graphics.h>
#include <math.h>

/* Sets the origin and the size of a rectangle. */
void
NXSetRect(NXRect *aRect, NXCoord x, NXCoord y, NXCoord w, NXCoord h)
{
    aRect->origin.x = x;
    aRect->origin.y = y;
    aRect->size.width = w;
    aRect->size.height = h;
}

/* Returns YES if the rectangle has no area. */
BOOL
NXEmptyRect(const NXRect *aRect)
{
    return !(aRect->size.width > 0 && aRect->size.height > 0);
}

/* Returns YES if the two rectangles are the same. */
BOOL
NXEqualRect(const NXRect *aRect, const NXRect *bRect)
{
    return aRect->origin.x == bRect->origin.x && aRect->origin.y == bRect->origin.y &&
           aRect->size.width == bRect->size.width && aRect->size.height == bRect->size.height;
}

/* Moves each side of the rectangle in by dX and dY. */
void
NXInsetRect(NXRect *aRect, NXCoord dX, NXCoord dY)
{
    aRect->origin.x += dX;
    aRect->origin.y += dY;
    aRect->size.width -= 2 * dX;
    aRect->size.height -= 2 * dY;
}

/* Moves the rectangle by dX and dY. */
void
NXOffsetRect(NXRect *aRect, NXCoord dX, NXCoord dY)
{
    aRect->origin.x += dX;
    aRect->origin.y += dY;
}

/*
 * Changes the rectangle to the smallest rectangle with integer
 * coordinates that contains it. An empty rectangle becomes all zeros.
 */
void
NXIntegralRect(NXRect *aRect)
{
    float x0, y0, x1, y1;
    if (NXEmptyRect(aRect)) {
        NXSetRect(aRect, 0, 0, 0, 0);
        return;
    }
    x0 = floorf(aRect->origin.x);
    y0 = floorf(aRect->origin.y);
    x1 = ceilf(NX_MAXX(aRect));
    y1 = ceilf(NX_MAXY(aRect));
    NXSetRect(aRect, x0, y0, x1 - x0, y1 - y0);
}

/* Returns YES if the point is in the rectangle (the lower and left edges are in it). */
BOOL
NXPointInRect(const NXPoint *aPoint, const NXRect *aRect)
{
    return aPoint->x >= aRect->origin.x && aPoint->x < NX_MAXX(aRect) &&
           aPoint->y >= aRect->origin.y && aPoint->y < NX_MAXY(aRect);
}

/*
 * Returns YES if the mouse point is in the rectangle. In a flipped
 * view, the upper edge (the smallest y) is in the rectangle. In a view
 * that is not flipped, the edge with the largest y is in it.
 */
BOOL
NXMouseInRect(const NXPoint *aPoint, const NXRect *aRect, BOOL flipped)
{
    if (!(aPoint->x >= aRect->origin.x && aPoint->x < NX_MAXX(aRect)))
        return NO;
    if (flipped)
        return aPoint->y >= aRect->origin.y && aPoint->y < NX_MAXY(aRect);
    return aPoint->y > aRect->origin.y && aPoint->y <= NX_MAXY(aRect);
}

/* Returns YES if a contains all of b, and b is not empty. */
BOOL
NXContainsRect(const NXRect *a, const NXRect *b)
{
    return !NXEmptyRect(b) && b->origin.x >= a->origin.x && b->origin.y >= a->origin.y &&
           NX_MAXX(b) <= NX_MAXX(a) && NX_MAXY(b) <= NX_MAXY(a);
}

/* Returns YES if the two rectangles have a common area. */
BOOL
NXIntersectsRect(const NXRect *aRect, const NXRect *bRect)
{
    return !NXEmptyRect(aRect) && !NXEmptyRect(bRect) && aRect->origin.x < NX_MAXX(bRect) &&
           bRect->origin.x < NX_MAXX(aRect) && aRect->origin.y < NX_MAXY(bRect) &&
           bRect->origin.y < NX_MAXY(aRect);
}

/*
 * Changes bRect to the common area of the two rectangles. Returns
 * bRect, or NULL (and an empty bRect) if there is no common area.
 */
NXRect *
NXIntersectionRect(const NXRect *aRect, NXRect *bRect)
{
    float x0, y0, x1, y1;
    if (!NXIntersectsRect(aRect, bRect)) {
        NXSetRect(bRect, 0, 0, 0, 0);
        return NULL;
    }
    x0 = aRect->origin.x > bRect->origin.x ? aRect->origin.x : bRect->origin.x;
    y0 = aRect->origin.y > bRect->origin.y ? aRect->origin.y : bRect->origin.y;
    x1 = NX_MAXX(aRect) < NX_MAXX(bRect) ? NX_MAXX(aRect) : NX_MAXX(bRect);
    y1 = NX_MAXY(aRect) < NX_MAXY(bRect) ? NX_MAXY(aRect) : NX_MAXY(bRect);
    NXSetRect(bRect, x0, y0, x1 - x0, y1 - y0);
    return bRect;
}

/*
 * Changes bRect to the smallest rectangle that contains the two
 * rectangles. An empty rectangle does not change the result. Returns
 * bRect.
 */
NXRect *
NXUnionRect(const NXRect *aRect, NXRect *bRect)
{
    float x0, y0, x1, y1;
    if (NXEmptyRect(aRect))
        return bRect;
    if (NXEmptyRect(bRect)) {
        *bRect = *aRect;
        return bRect;
    }
    x0 = aRect->origin.x < bRect->origin.x ? aRect->origin.x : bRect->origin.x;
    y0 = aRect->origin.y < bRect->origin.y ? aRect->origin.y : bRect->origin.y;
    x1 = NX_MAXX(aRect) > NX_MAXX(bRect) ? NX_MAXX(aRect) : NX_MAXX(bRect);
    y1 = NX_MAXY(aRect) > NX_MAXY(bRect) ? NX_MAXY(aRect) : NX_MAXY(bRect);
    NXSetRect(bRect, x0, y0, x1 - x0, y1 - y0);
    return bRect;
}

/*
 * Makes aRect larger so that it contains bRect. Returns 1 if aRect
 * changes, or 0.
 */
int
NXContainRect(NXRect *aRect, const NXRect *bRect)
{
    NXRect old = *aRect;
    if (NXEmptyRect(bRect))
        return 0;
    NXUnionRect(bRect, aRect);
    return !NXEqualRect(&old, aRect);
}

/*
 * Cuts a slice of the width slice from the edge of aRect. bRect gets
 * the slice and aRect keeps the remainder. Returns bRect.
 */
NXRect *
NXDivideRect(NXRect *aRect, NXRect *bRect, NXCoord slice, int edge)
{
    float w = aRect->size.width, h = aRect->size.height;
    *bRect = *aRect;
    if (slice < 0)
        slice = 0;
    switch (edge) {
    case NX_XMIN:
        if (slice > w)
            slice = w;
        bRect->size.width = slice;
        aRect->origin.x += slice;
        aRect->size.width -= slice;
        break;
    case NX_XMAX:
        if (slice > w)
            slice = w;
        bRect->origin.x += w - slice;
        bRect->size.width = slice;
        aRect->size.width -= slice;
        break;
    case NX_YMIN:
        if (slice > h)
            slice = h;
        bRect->size.height = slice;
        aRect->origin.y += slice;
        aRect->size.height -= slice;
        break;
    case NX_YMAX:
        if (slice > h)
            slice = h;
        bRect->origin.y += h - slice;
        bRect->size.height = slice;
        aRect->size.height -= slice;
        break;
    }
    return bRect;
}

/* Writes a point to a typed stream. */
void
NXWritePoint(NXTypedStream *s, const NXPoint *aPoint)
{
    NXWriteTypes(s, "ff", &aPoint->x, &aPoint->y);
}

/* Reads a point from a typed stream. */
void
NXReadPoint(NXTypedStream *s, NXPoint *aPoint)
{
    NXReadTypes(s, "ff", &aPoint->x, &aPoint->y);
}

/* Writes a size to a typed stream. */
void
NXWriteSize(NXTypedStream *s, const NXSize *aSize)
{
    NXWriteTypes(s, "ff", &aSize->width, &aSize->height);
}

/* Reads a size from a typed stream. */
void
NXReadSize(NXTypedStream *s, NXSize *aSize)
{
    NXReadTypes(s, "ff", &aSize->width, &aSize->height);
}

/* Writes a rectangle to a typed stream: an array of four floats. */
void
NXWriteRect(NXTypedStream *s, const NXRect *aRect)
{
    NXWriteArray(s, "f", 4, aRect);
}

/* Reads a rectangle from a typed stream. */
void
NXReadRect(NXTypedStream *s, NXRect *aRect)
{
    NXReadArray(s, "f", 4, aRect);
}
