/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Tracking timers: timed entries that put NX_TIMER events in the event queue. */
#include <appkit/timer.h>
#include <stdlib.h>
#include <string.h>

/* Puts an NX_TIMER event in the queue. After the first event, uses the period. */
static void
timer_fired(DPSTimedEntry te, double now, void *userData)
{
    NXTrackingTimer *timer = userData;
    NXEvent ev;
    (void)te;
    memset(&ev, 0, sizeof(ev));
    ev.type = NX_TIMER;
    ev.time = (long)(now * 68); /* vertical intervals: 68 each second */
    ev.ctxt = DPSGetCurrentContext();
    DPSPostEvent(&ev, 0);
    if (timer->firstTime) {
        timer->firstTime = NO;
        if (timer->period != timer->delay) {
            DPSRemoveTimedEntry(timer->te);
            timer->te = DPSAddTimedEntry(timer->period, timer_fired, timer, 0);
        }
    }
}

/* Starts a timer. If timer is NULL, the function allocates it. */
NXTrackingTimer *
NXBeginTimer(NXTrackingTimer *timer, double delay, double period)
{
    BOOL freeMe = NO;
    if (!timer) {
        timer = malloc(sizeof(*timer));
        if (!timer)
            return NULL;
        freeMe = YES;
    }
    memset(timer, 0, sizeof(*timer));
    timer->delay = delay;
    timer->period = period;
    timer->freeMe = freeMe;
    timer->firstTime = YES;
    timer->te = DPSAddTimedEntry(delay, timer_fired, timer, 0);
    return timer;
}

/* Stops a timer, and releases it if NXBeginTimer allocated it. */
void
NXEndTimer(NXTrackingTimer *timer)
{
    if (!timer)
        return;
    if (timer->te)
        DPSRemoveTimedEntry(timer->te);
    timer->te = NULL;
    if (timer->freeMe)
        free(timer);
}
