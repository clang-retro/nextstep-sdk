/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * NXCursor: a cursor image, its hot spot and the cursor stack. There is
 * no window server: set records the current cursor, and nothing shows.
 */
#import <appkit/NXCursor.h>
#import <objc/List.h>

id NXArrow = nil;
id NXIBeam = nil;

/* The cursor stack, and the current cursor. */
static List *stack;
static id current;

@implementation NXCursor

/* Make the arrow cursor and the text cursor, one time only. */
+ initialize
{
    NXPoint ibeam = {4, 9};

    if (self != [NXCursor class] || NXArrow)
        return self;
    stack = [[List alloc] init];
    NXArrow = [[NXCursor alloc] init];
    NXIBeam = [[NXCursor alloc] init];
    [NXIBeam setHotSpot:&ibeam];
    current = NXArrow;
    return self;
}

/* Make a cursor with an image. */
+ newFromImage:newImage
{
    return [[self alloc] initFromImage:newImage];
}

/* Remove the top cursor from the stack and make it current. If the
 * stack is empty, the arrow is current. */
+ pop
{
    id c = [stack removeLastObject];

    current = c ? c : NXArrow;
    return self;
}

/* Return the current cursor. */
+ currentCursor
{
    return current;
}

/* Initialize a cursor with no image. */
- init
{
    return [self initFromImage:nil];
}

/* Initialize a cursor with an image. The hot spot is (0, 0). */
- initFromImage:newImage
{
    [super init];
    image = newImage;
    hotSpot.x = hotSpot.y = 0;
    return self;
}

/* Return the image. */
- image
{
    return image;
}

/* Set the image. */
- setImage:newImage
{
    image = newImage;
    return self;
}

/* Set the hot spot: the point in the image that is the mouse location. */
- setHotSpot:(const NXPoint *)spot
{
    if (spot)
        hotSpot = *spot;
    return self;
}

/* Get the hot spot. */
- getHotSpot:(NXPoint *)spot
{
    if (spot)
        *spot = hotSpot;
    return self;
}

/* Put the current cursor on the stack and make this cursor current. */
- push
{
    [stack addObject:current ? current : NXArrow];
    current = self;
    return self;
}

/* Remove the top cursor from the stack and make it current. */
- pop
{
    [NXCursor pop];
    return self;
}

/* Make this cursor current. */
- set
{
    current = self;
    return self;
}

/* Make this cursor current when the mouse goes out of a cursor
 * rectangle (flag YES). */
- setOnMouseExited:(BOOL)flag
{
    cFlags.onMouseExited = flag;
    return self;
}

/* Make this cursor current when the mouse goes into a cursor rectangle
 * (flag YES). */
- setOnMouseEntered:(BOOL)flag
{
    cFlags.onMouseEntered = flag;
    return self;
}

/* The mouse went into a cursor rectangle of this cursor. */
- mouseEntered:(NXEvent *)theEvent
{
    (void)theEvent;
    if (cFlags.onMouseEntered)
        [self set];
    return self;
}

/* The mouse went out of a cursor rectangle of this cursor. */
- mouseExited:(NXEvent *)theEvent
{
    (void)theEvent;
    if (cFlags.onMouseExited)
        [self set];
    return self;
}

/* Read the cursor from a typed stream. */
- read:(NXTypedStream *)stream
{
    int flags = 0;

    [super read:stream];
    NXReadPoint(stream, &hotSpot);
    NXReadTypes(stream, "i", &flags);
    cFlags.onMouseExited = (flags & 1) != 0;
    cFlags.onMouseEntered = (flags & 2) != 0;
    image = NXReadObject(stream);
    return self;
}

/* Write the cursor to a typed stream. */
- write:(NXTypedStream *)stream
{
    int flags = (cFlags.onMouseExited ? 1 : 0) | (cFlags.onMouseEntered ? 2 : 0);

    [super write:stream];
    NXWritePoint(stream, &hotSpot);
    NXWriteTypes(stream, "i", &flags);
    NXWriteObject(stream, image);
    return self;
}

@end
