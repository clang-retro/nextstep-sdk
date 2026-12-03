/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Responder: the event methods give the event to the next responder. */
#import <appkit/Responder.h>
#import <appkit/publicWraps.h>
#include <string.h>

@implementation Responder

/* Return the next responder. */
- nextResponder
{
    return nextResponder;
}

/* Set the next responder. */
- setNextResponder:aResponder
{
    nextResponder = aResponder;
    return self;
}

/* Send anAction to the first responder in the chain that responds to it.
 * Return YES if one did. */
- (BOOL)tryToPerform:(SEL)anAction with:anObject
{
    if ([self respondsTo:anAction]) {
        [self perform:anAction with:anObject];
        return YES;
    }
    return nextResponder ? [nextResponder tryToPerform:anAction with:anObject] : NO;
}

/* A responder has no key equivalents. */
- (BOOL)performKeyEquivalent:(NXEvent *)theEvent
{
    (void)theEvent;
    return NO;
}

/* Find an object in the chain that can send and receive the types. */
- validRequestorForSendType:(NXAtom)sendType andReturnType:(NXAtom)returnType
{
    return nextResponder
               ? [nextResponder validRequestorForSendType:sendType andReturnType:returnType]
               : nil;
}

/* Give an event to the next responder, or report that no one took it. */
#define FORWARD(sel, name)                                                                         \
    if (nextResponder)                                                                             \
        return [nextResponder sel theEvent];                                                       \
    return [self noResponderFor:name];

/* Give a mouse-down event to the next responder. */
- mouseDown:(NXEvent *)theEvent
{
    FORWARD(mouseDown:, "mouseDown:")
}

/* Give a right mouse-down event to the next responder. */
- rightMouseDown:(NXEvent *)theEvent
{
    FORWARD(rightMouseDown:, "rightMouseDown:")
}

/* Give a mouse-up event to the next responder. */
- mouseUp:(NXEvent *)theEvent
{
    FORWARD(mouseUp:, "mouseUp:")
}

/* Give a right mouse-up event to the next responder. */
- rightMouseUp:(NXEvent *)theEvent
{
    FORWARD(rightMouseUp:, "rightMouseUp:")
}

/* Give a mouse-moved event to the next responder. */
- mouseMoved:(NXEvent *)theEvent
{
    FORWARD(mouseMoved:, "mouseMoved:")
}

/* Give a mouse-dragged event to the next responder. */
- mouseDragged:(NXEvent *)theEvent
{
    FORWARD(mouseDragged:, "mouseDragged:")
}

/* Give a right mouse-dragged event to the next responder. */
- rightMouseDragged:(NXEvent *)theEvent
{
    FORWARD(rightMouseDragged:, "rightMouseDragged:")
}

/* Give a mouse-entered event to the next responder. */
- mouseEntered:(NXEvent *)theEvent
{
    FORWARD(mouseEntered:, "mouseEntered:")
}

/* Give a mouse-exited event to the next responder. */
- mouseExited:(NXEvent *)theEvent
{
    FORWARD(mouseExited:, "mouseExited:")
}

/* Give a key-down event to the next responder. */
- keyDown:(NXEvent *)theEvent
{
    FORWARD(keyDown:, "keyDown:")
}

/* Give a key-up event to the next responder. */
- keyUp:(NXEvent *)theEvent
{
    FORWARD(keyUp:, "keyUp:")
}

/* Give a flags-changed event to the next responder. */
- flagsChanged:(NXEvent *)theEvent
{
    FORWARD(flagsChanged:, "flagsChanged:")
}

/* Give a help request to the next responder. */
- helpRequested:(NXEvent *)eventPtr
{
    return nextResponder ? [nextResponder helpRequested:eventPtr] : self;
}

/* No responder took the event. Beep for a key-down event. */
- noResponderFor:(const char *)eventType
{
    if (eventType && strcmp(eventType, "keyDown:") == 0)
        NXBeep();
    return self;
}

/* A responder does not accept the first responder status. */
- (BOOL)acceptsFirstResponder
{
    return NO;
}

/* Agree to be the first responder. */
- becomeFirstResponder
{
    return self;
}

/* Agree to stop being the first responder. */
- resignFirstResponder
{
    return self;
}

/* Write the responder. The next responder is a reference. */
- write:(NXTypedStream *)stream
{
    [super write:stream];
    NXWriteObjectReference(stream, nextResponder);
    return self;
}

/* Read the responder. */
- read:(NXTypedStream *)stream
{
    [super read:stream];
    nextResponder = NXReadObject(stream);
    return self;
}

/* Free the responder. */
- free
{
    return [super free];
}

@end
