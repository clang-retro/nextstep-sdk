/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Tracking timers. A tracking timer puts NX_TIMER events in the event
 * queue: the first event after delay seconds, then one event each
 * period seconds.
 */
#ifndef TIMER_H
#define TIMER_H

#include <dpsclient/dpsclient.h>
#include <objc/error.h>
#include <objc/objc.h>

/* The data of a timer. Do not use the fields. */
typedef struct _NXTrackingTimer {
    double delay;
    double period;
    DPSTimedEntry te;
    BOOL freeMe;
    BOOL firstTime;
    NXHandler *errorData;
    int reserved1;
    int reserved2;
} NXTrackingTimer;

#ifdef __cplusplus
extern "C" {
#endif

/* Starts a timer. If timer is NULL, the function allocates it. */
extern NXTrackingTimer *NXBeginTimer(NXTrackingTimer *timer, double delay, double period);

/* Stops a timer, and releases it if NXBeginTimer allocated it. */
extern void NXEndTimer(NXTrackingTimer *timer);

#ifdef __cplusplus
}
#endif

#endif /* TIMER_H */
