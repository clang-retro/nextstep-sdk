/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The event record and the event types, masks and flags. */
#ifndef EVENT_H
#define EVENT_H

#include <dpsclient/dpsfriends.h>

typedef float NXCoord;

/* A point. */
typedef struct _NXPoint {
    NXCoord x, y;
} NXPoint;

/* A size. */
typedef struct _NXSize {
    NXCoord width, height;
} NXSize;

/* Event types. */
#define NX_NULLEVENT 0
#define NX_LMOUSEDOWN 1
#define NX_LMOUSEUP 2
#define NX_RMOUSEDOWN 3
#define NX_RMOUSEUP 4
#define NX_MOUSEMOVED 5
#define NX_LMOUSEDRAGGED 6
#define NX_RMOUSEDRAGGED 7
#define NX_MOUSEENTERED 8
#define NX_MOUSEEXITED 9
#define NX_KEYDOWN 10
#define NX_KEYUP 11
#define NX_FLAGSCHANGED 12
#define NX_KITDEFINED 13
#define NX_SYSDEFINED 14
#define NX_APPDEFINED 15
#define NX_TIMER 16
#define NX_CURSORUPDATE 17
#define NX_JOURNALEVENT 18
#define NX_RESERVEDEVENT4 19
#define NX_RESERVEDEVENT5 20
#define NX_RESERVEDEVENT6 21
#define NX_RESERVEDEVENT7 22
#define NX_RESERVEDEVENT8 23
#define NX_RESERVEDEVENT9 24
#define NX_RESERVEDEVENT10 25
#define NX_RESERVEDEVENT11 26
#define NX_RESERVEDEVENT12 27
#define NX_RESERVEDEVENT13 28
#define NX_RESERVEDEVENT14 29
#define NX_RESERVEDEVENT15 30
#define NX_RESERVEDEVENT16 31

#define NX_FIRSTEVENT 0
#define NX_LASTEVENT 18

#define NX_MOUSEDOWN NX_LMOUSEDOWN
#define NX_MOUSEUP NX_LMOUSEUP
#define NX_MOUSEDRAGGED NX_LMOUSEDRAGGED

/* Event masks: one bit for each event type. */
#define NX_EVENTCODEMASK(type) (1 << (type))
#define NX_NULLEVENTMASK (1 << NX_NULLEVENT)
#define NX_LMOUSEDOWNMASK (1 << NX_LMOUSEDOWN)
#define NX_LMOUSEUPMASK (1 << NX_LMOUSEUP)
#define NX_RMOUSEDOWNMASK (1 << NX_RMOUSEDOWN)
#define NX_RMOUSEUPMASK (1 << NX_RMOUSEUP)
#define NX_MOUSEMOVEDMASK (1 << NX_MOUSEMOVED)
#define NX_LMOUSEDRAGGEDMASK (1 << NX_LMOUSEDRAGGED)
#define NX_RMOUSEDRAGGEDMASK (1 << NX_RMOUSEDRAGGED)
#define NX_MOUSEENTEREDMASK (1 << NX_MOUSEENTERED)
#define NX_MOUSEEXITEDMASK (1 << NX_MOUSEEXITED)
#define NX_KEYDOWNMASK (1 << NX_KEYDOWN)
#define NX_KEYUPMASK (1 << NX_KEYUP)
#define NX_FLAGSCHANGEDMASK (1 << NX_FLAGSCHANGED)
#define NX_KITDEFINEDMASK (1 << NX_KITDEFINED)
#define NX_APPDEFINEDMASK (1 << NX_APPDEFINED)
#define NX_SYSDEFINEDMASK (1 << NX_SYSDEFINED)
#define NX_TIMERMASK (1 << NX_TIMER)
#define NX_CURSORUPDATEMASK (1 << NX_CURSORUPDATE)
#define NX_JOURNALEVENTMASK (1 << NX_JOURNALEVENT)
#define NX_RESERVEDEVENT4MASK (1 << NX_RESERVEDEVENT4)
#define NX_RESERVEDEVENT5MASK (1 << NX_RESERVEDEVENT5)
#define NX_RESERVEDEVENT6MASK (1 << NX_RESERVEDEVENT6)
#define NX_RESERVEDEVENT7MASK (1 << NX_RESERVEDEVENT7)
#define NX_RESERVEDEVENT8MASK (1 << NX_RESERVEDEVENT8)
#define NX_RESERVEDEVENT9MASK (1 << NX_RESERVEDEVENT9)
#define NX_RESERVEDEVENT10MASK (1 << NX_RESERVEDEVENT10)
#define NX_RESERVEDEVENT11MASK (1 << NX_RESERVEDEVENT11)
#define NX_RESERVEDEVENT12MASK (1 << NX_RESERVEDEVENT12)
#define NX_RESERVEDEVENT13MASK (1 << NX_RESERVEDEVENT13)
#define NX_RESERVEDEVENT14MASK (1 << NX_RESERVEDEVENT14)
#define NX_RESERVEDEVENT15MASK (1 << NX_RESERVEDEVENT15)
#define NX_RESERVEDEVENT16MASK (1 << NX_RESERVEDEVENT16)
#define NX_MOUSEDOWNMASK NX_LMOUSEDOWNMASK
#define NX_MOUSEUPMASK NX_LMOUSEUPMASK
#define NX_MOUSEDRAGGEDMASK NX_LMOUSEDRAGGEDMASK
#define NX_ALLEVENTS -1

/* Flags: the state of the modifier keys. */
#define NX_ALPHASHIFTMASK (1 << 16)
#define NX_SHIFTMASK (1 << 17)
#define NX_CONTROLMASK (1 << 18)
#define NX_ALTERNATEMASK (1 << 19)
#define NX_COMMANDMASK (1 << 20)
#define NX_NUMERICPADMASK (1 << 21)
#define NX_HELPMASK (1 << 22)

/* Flags that are specific to the device. */
#define NX_NEXTCTRLKEYMASK (1 << 0)
#define NX_NEXTLSHIFTKEYMASK (1 << 1)
#define NX_NEXTRSHIFTKEYMASK (1 << 2)
#define NX_NEXTLCMDKEYMASK (1 << 3)
#define NX_NEXTRCMDKEYMASK (1 << 4)
#define NX_NEXTLALTKEYMASK (1 << 5)
#define NX_NEXTRALTKEYMASK (1 << 6)
#define NX_STYLUSPROXIMITYMASK (1 << 7)
#define NX_NONCOALSESCEDMASK (1 << 8)

/* Character sets of key events. */
#define NX_ASCIISET 0
#define NX_SYMBOLSET 1
#define NX_DINGBATSSET 2

/* The data of an event. The event type selects the member. */
typedef union {
    struct { /* mouse events */
        short reserved;
        short eventNum; /* identifies the button press */
        int click;      /* 1 for a single click, 2 for a double click */
        unsigned char pressure;
        char reserved1;
        short reserved2;
    } mouse;
    struct { /* key-down and key-up events */
        short reserved;
        short repeat; /* not zero if the key-down event is a repeat */
        unsigned short charSet;
        unsigned short charCode;
        unsigned short keyCode;
        short keyData;
    } key;
    struct { /* mouse-entered and mouse-exited events */
        short reserved;
        short eventNum;
        int trackingNum; /* from settrackingrect */
        int userData;    /* from settrackingrect */
    } tracking;
    struct { /* kit-defined, system-defined and application-defined events */
        short reserved;
        short subtype;
        union {
            float F[2];
            long L[2];
            short S[4];
            char C[8];
        } misc;
    } compound;
} NXEventData;

/* An event. */
typedef struct _NXEvent {
    int type;            /* the event type */
    NXPoint location;    /* base coordinates in the window */
    long time;           /* time of the event, in vertical intervals */
    int flags;           /* modifier key flags */
    unsigned int window; /* the window number */
    NXEventData data;    /* data for the event type */
    DPSContext ctxt;     /* the context of the event */
} NXEvent, *NXEventPtr;

#endif /* EVENT_H */
