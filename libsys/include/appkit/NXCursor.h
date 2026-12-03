/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * NXCursor: a cursor image and its hot spot. The cursors make a stack.
 * With no window server, set records the current cursor only.
 */
#ifndef NXCURSOR_H
#define NXCURSOR_H

#import <appkit/graphics.h>
#import <dpsclient/event.h>
#import <objc/Object.h>
#import <objc/typedstream.h>

#define NXarrow NXArrow
#define NXiBeam NXIBeam

#ifdef __cplusplus
extern "C" {
#endif

/* The arrow cursor and the text cursor. They exist after the first
 * message to NXCursor (Application makes them). */
extern id NXArrow;
extern id NXIBeam;

#ifdef __cplusplus
}
#endif

@interface NXCursor : Object {
    NXPoint hotSpot;
    struct _csrFlags {
        unsigned int onMouseExited : 1;
        unsigned int onMouseEntered : 1;
        unsigned int _RESERVED : 14;
    } cFlags;
    id image;
    unsigned int _reservedInt;
}

+ initialize;
+ newFromImage:newImage;
/* Pop the cursor stack, and get the current cursor. */
+ pop;
+ currentCursor;
- init;
- initFromImage:newImage;
- image;
- setImage:newImage;
- setHotSpot:(const NXPoint *)spot;
- getHotSpot:(NXPoint *)spot;
/* Push the cursor on the stack and make it current, or pop it. */
- push;
- pop;
/* Make the cursor current. */
- set;
/* Set the cursor when the mouse goes out of or into a cursor rectangle. */
- setOnMouseExited:(BOOL)flag;
- setOnMouseEntered:(BOOL)flag;
- mouseEntered:(NXEvent *)theEvent;
- mouseExited:(NXEvent *)theEvent;
- read:(NXTypedStream *)stream;
- write:(NXTypedStream *)stream;
@end

#endif /* NXCURSOR_H */
