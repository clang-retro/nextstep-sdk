/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Responder: an object that gets events. A responder that does not
 * handle an event gives it to its next responder.
 */
#ifndef RESPONDER_H
#define RESPONDER_H

#import <dpsclient/dpsclient.h>
#import <dpsclient/event.h>
#import <objc/Object.h>
#import <objc/hashtable.h>
#import <objc/typedstream.h>

@interface Responder : Object {
    id nextResponder;
    id _reserved;
}

/* The responder chain. */
- nextResponder;
- setNextResponder:aResponder;
- (BOOL)tryToPerform:(SEL)anAction with:anObject;
- (BOOL)performKeyEquivalent:(NXEvent *)theEvent;
- validRequestorForSendType:(NXAtom)sendType andReturnType:(NXAtom)returnType;

/* The event methods. Each one gives the event to the next responder. */
- mouseDown:(NXEvent *)theEvent;
- rightMouseDown:(NXEvent *)theEvent;
- mouseUp:(NXEvent *)theEvent;
- rightMouseUp:(NXEvent *)theEvent;
- mouseMoved:(NXEvent *)theEvent;
- mouseDragged:(NXEvent *)theEvent;
- rightMouseDragged:(NXEvent *)theEvent;
- mouseEntered:(NXEvent *)theEvent;
- mouseExited:(NXEvent *)theEvent;
- keyDown:(NXEvent *)theEvent;
- keyUp:(NXEvent *)theEvent;
- flagsChanged:(NXEvent *)theEvent;
- noResponderFor:(const char *)eventType;
- helpRequested:(NXEvent *)eventPtr;

/* The first responder. */
- (BOOL)acceptsFirstResponder;
- becomeFirstResponder;
- resignFirstResponder;

/* Archiving. */
- write:(NXTypedStream *)stream;
- read:(NXTypedStream *)stream;
- free;
@end

#endif /* RESPONDER_H */
