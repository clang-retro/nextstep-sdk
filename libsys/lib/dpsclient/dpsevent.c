/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The event queue and the event loop.
 *
 * _DPSGetOrPeekEvent looks for an event in the queue. While it waits,
 * it calls the timed entries, the file descriptors and the ports that
 * have a priority of the threshold or more. The loop waits on the file
 * descriptors with select. If ports are registered, the loop also
 * examines the ports after each wait of a maximum of 10 milliseconds.
 */
#include "dpsprivate.h"

#include <mach/mach_traps.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <sys/types.h>
#include <unistd.h>

#define QUEUE_SIZE 128

/* The event queue: a ring of QUEUE_SIZE events. */
static NXEvent queue[QUEUE_SIZE];
static int q_first, q_count;

/* A timed entry. */
struct __DPSTimedEntry {
    struct __DPSTimedEntry *next;
    double period, due;
    DPSTimedEntryProc handler;
    void *userData;
    int priority;
    int removed;
};

/* A registered file descriptor. */
typedef struct fd_entry {
    struct fd_entry *next;
    int fd;
    DPSFDProc routine;
    void *data;
    int priority;
} fd_entry;

/* A registered port. */
typedef struct port_entry {
    struct port_entry *next;
    port_t port;
    DPSPortProc handler;
    int maxSize;
    void *userData;
    int priority;
} port_entry;

/* A notify port procedure. */
typedef struct notify_entry {
    struct notify_entry *next;
    DPSPortProc handler;
    void *userData;
} notify_entry;

static struct __DPSTimedEntry *timed_entries;
static fd_entry *fds;
static port_entry *ports;
static notify_entry *notify_procs;

/* Returns the time in seconds. */
double
_DPSNow(void)
{
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec + tv.tv_usec / 1e6;
}

/* Returns 1 if the event agrees with ctxt and mask. */
static int
matches(const NXEvent *ev, DPSContext ctxt, int mask)
{
    if (!(mask & NX_EVENTCODEMASK(ev->type)))
        return 0;
    return ctxt == NULL || ctxt == DPS_ALLCONTEXTS || ev->ctxt == ctxt;
}

/* Removes the event at position i of the queue. */
static void
remove_event(int i)
{
    for (; i < q_count - 1; i++)
        queue[(q_first + i) % QUEUE_SIZE] = queue[(q_first + i + 1) % QUEUE_SIZE];
    q_count--;
}

/* Writes an event to the standard error. */
static void
trace_event(const NXEvent *ev)
{
    fprintf(stderr, "event: type %d at (%g, %g) time %ld flags 0x%x window %u\n", ev->type,
            (double)ev->location.x, (double)ev->location.y, ev->time, ev->flags, ev->window);
}

/* Puts an event in the queue. Returns 0, or -1 if the queue is full. */
int
DPSPostEvent(NXEvent *event, int atStart)
{
    if (q_count == QUEUE_SIZE)
        return -1;
    if (atStart) {
        q_first = (q_first + QUEUE_SIZE - 1) % QUEUE_SIZE;
        queue[q_first] = *event;
    } else {
        queue[(q_first + q_count) % QUEUE_SIZE] = *event;
    }
    q_count++;
    return 0;
}

/* Removes the events of ctxt that agree with mask. */
void
DPSDiscardEvents(DPSContext ctxt, int mask)
{
    int i = 0;
    while (i < q_count) {
        if (matches(&queue[(q_first + i) % QUEUE_SIZE], ctxt, mask))
            remove_event(i);
        else
            i++;
    }
}

/* Looks for an event in the queue. Returns 1 if it finds one. */
static int
take_event(DPSContext ctxt, NXEvent *ev, int mask, int peek)
{
    int i;
    for (i = 0; i < q_count; i++) {
        NXEvent *e = &queue[(q_first + i) % QUEUE_SIZE];
        if (matches(e, ctxt, mask)) {
            if (ev)
                *ev = *e;
            if (e->ctxt && e->ctxt != DPS_ALLCONTEXTS && ((_DPSPrivContext *)e->ctxt)->traceEvents)
                trace_event(e);
            if (!peek)
                remove_event(i);
            return 1;
        }
    }
    return 0;
}

/* Registers a timed entry. */
DPSTimedEntry
DPSAddTimedEntry(double period, DPSTimedEntryProc handler, void *userData, int priority)
{
    struct __DPSTimedEntry *te = calloc(1, sizeof(*te));
    if (!te) {
        _DPSError(DPSGetCurrentContext(), dps_err_outOfMemory, sizeof(*te), 0);
        return NULL;
    }
    te->period = period > 0 ? period : 0;
    te->due = _DPSNow() + te->period;
    te->handler = handler;
    te->userData = userData;
    te->priority = priority;
    te->next = timed_entries;
    timed_entries = te;
    return te;
}

/* Removes a timed entry. The loop releases it later. */
void
DPSRemoveTimedEntry(DPSTimedEntry te)
{
    struct __DPSTimedEntry *p;
    for (p = timed_entries; p; p = p->next)
        if (p == te) {
            p->removed = 1;
            return;
        }
    _DPSError(DPSGetCurrentContext(), dps_err_invalidTE, (unsigned long)te, 0);
}

/* Releases the timed entries that were removed. */
static void
free_removed_entries(void)
{
    struct __DPSTimedEntry **pp = &timed_entries;
    while (*pp) {
        if ((*pp)->removed) {
            struct __DPSTimedEntry *dead = *pp;
            *pp = dead->next;
            free(dead);
        } else {
            pp = &(*pp)->next;
        }
    }
}

/* Registers a file descriptor. */
void
DPSAddFD(int fd, DPSFDProc routine, void *data, int priority)
{
    fd_entry *f;
    if (fd < 0 || fd >= FD_SETSIZE) {
        _DPSError(DPSGetCurrentContext(), dps_err_invalidFD, fd, 0);
        return;
    }
    for (f = fds; f; f = f->next)
        if (f->fd == fd)
            break;
    if (!f) {
        f = calloc(1, sizeof(*f));
        if (!f) {
            _DPSError(DPSGetCurrentContext(), dps_err_outOfMemory, sizeof(*f), 0);
            return;
        }
        f->next = fds;
        fds = f;
    }
    f->fd = fd;
    f->routine = routine;
    f->data = data;
    f->priority = priority;
}

/* Removes a file descriptor. */
void
DPSRemoveFD(int fd)
{
    fd_entry **pp;
    for (pp = &fds; *pp; pp = &(*pp)->next)
        if ((*pp)->fd == fd) {
            fd_entry *dead = *pp;
            *pp = dead->next;
            free(dead);
            return;
        }
    _DPSError(DPSGetCurrentContext(), dps_err_invalidFD, fd, 0);
}

/* Registers a port. */
void
DPSAddPort(port_t newPort, DPSPortProc handler, int maxSize, void *userData, int priority)
{
    port_entry *p;
    for (p = ports; p; p = p->next)
        if (p->port == newPort)
            break;
    if (!p) {
        p = calloc(1, sizeof(*p));
        if (!p) {
            _DPSError(DPSGetCurrentContext(), dps_err_outOfMemory, sizeof(*p), 0);
            return;
        }
        p->next = ports;
        ports = p;
    }
    p->port = newPort;
    p->handler = handler;
    p->maxSize = maxSize > (int)sizeof(msg_header_t) ? maxSize : 8192;
    p->userData = userData;
    p->priority = priority;
}

/* Removes a port. */
void
DPSRemovePort(port_t port)
{
    port_entry **pp;
    for (pp = &ports; *pp; pp = &(*pp)->next)
        if ((*pp)->port == port) {
            port_entry *dead = *pp;
            *pp = dead->next;
            free(dead);
            return;
        }
    _DPSError(DPSGetCurrentContext(), dps_err_invalidPort, port, 0);
}

/* Registers a procedure for the messages of the notify port. */
void
DPSAddNotifyPortProc(DPSPortProc handler, void *userData)
{
    notify_entry *n = calloc(1, sizeof(*n));
    if (!n) {
        _DPSError(DPSGetCurrentContext(), dps_err_outOfMemory, sizeof(*n), 0);
        return;
    }
    n->handler = handler;
    n->userData = userData;
    n->next = notify_procs;
    notify_procs = n;
}

/* Removes a notify port procedure. */
void
DPSRemoveNotifyPortProc(DPSPortProc handler)
{
    notify_entry **pp;
    for (pp = &notify_procs; *pp; pp = &(*pp)->next)
        if ((*pp)->handler == handler) {
            notify_entry *dead = *pp;
            *pp = dead->next;
            free(dead);
            return;
        }
}

/* Calls the timed entries that are due. Returns 1 if it called one. */
static int
run_timed_entries(int threshold)
{
    struct __DPSTimedEntry *te;
    double now = _DPSNow();
    int ran = 0;
    for (te = timed_entries; te; te = te->next) {
        if (te->removed || te->priority < threshold || te->due > now)
            continue;
        te->due += te->period;
        if (te->due <= now)
            te->due = now + te->period;
        if (te->handler)
            te->handler(te, now, te->userData);
        ran = 1;
    }
    free_removed_entries();
    return ran;
}

/* Returns the time of the next timed entry, or a very late time. */
static double
next_due(int threshold)
{
    struct __DPSTimedEntry *te;
    double due = 1e300;
    for (te = timed_entries; te; te = te->next)
        if (!te->removed && te->priority >= threshold && te->due < due)
            due = te->due;
    return due;
}

/* Receives the messages of one port. Returns 1 if it got a message. */
static int
poll_port(port_t port, int maxSize, DPSPortProc handler, void *userData)
{
    msg_header_t *msg = malloc(maxSize);
    int got = 0;
    if (!msg)
        return 0;
    msg->msg_size = maxSize;
    msg->msg_local_port = port;
    if (msg_receive(msg, RCV_TIMEOUT, 0) == RCV_SUCCESS) {
        if (handler)
            handler(msg, userData);
        got = 1;
    }
    free(msg);
    return got;
}

/* Gives a notify port message to each notify port procedure. */
static void
notify_dispatch(msg_header_t *msg, void *unused)
{
    notify_entry *n, *next;
    (void)unused;
    for (n = notify_procs; n; n = next) {
        next = n->next;
        if (n->handler)
            n->handler(msg, n->userData);
    }
}

/* Examines the ports and the notify port. Returns 1 if it got a message. */
static int
poll_ports(int threshold)
{
    port_entry *p, *next;
    int got = 0;
    for (p = ports; p; p = next) {
        next = p->next;
        if (p->priority >= threshold)
            got |= poll_port(p->port, p->maxSize, p->handler, p->userData);
    }
    if (notify_procs)
        got |= poll_port(task_notify(), 8192, notify_dispatch, NULL);
    return got;
}

/* Waits for the file descriptors for a maximum of timeout seconds. */
static int
wait_fds(double timeout, int threshold)
{
    fd_set set;
    fd_entry *f, *next;
    struct timeval tv;
    int max = -1, n;

    FD_ZERO(&set);
    for (f = fds; f; f = f->next)
        if (f->priority >= threshold) {
            FD_SET(f->fd, &set);
            if (f->fd > max)
                max = f->fd;
        }
    if (timeout < 0)
        timeout = 0;
    tv.tv_sec = (long)timeout;
    tv.tv_usec = (long)((timeout - tv.tv_sec) * 1e6);
    n = select(max + 1, max >= 0 ? &set : NULL, NULL, NULL, &tv);
    if (n <= 0)
        return 0;
    for (f = fds; f; f = next) {
        next = f->next;
        if (f->priority >= threshold && FD_ISSET(f->fd, &set) && f->routine)
            f->routine(f->fd, f->data);
    }
    return 1;
}

/*
 * Gets or examines the first event that agrees with ctxt and mask.
 * Waits for a maximum of wait seconds. Returns 1 if it finds an event.
 */
int
_DPSGetOrPeekEvent(DPSContext ctxt, NXEvent *eventStorage, int mask, double wait, int threshold,
                   int peek)
{
    double deadline = _DPSNow() + (wait > 0 ? wait : 0);
    for (;;) {
        double now, until;
        if (take_event(ctxt, eventStorage, mask, peek))
            return 1;
        if (run_timed_entries(threshold) || ((ports || notify_procs) && poll_ports(threshold)))
            if (take_event(ctxt, eventStorage, mask, peek))
                return 1;
        now = _DPSNow();
        if (now >= deadline)
            return 0;
        until = next_due(threshold);
        if (until > deadline)
            until = deadline;
        if ((ports || notify_procs) && until > now + 0.01)
            until = now + 0.01;
        wait_fds(until - now, threshold);
    }
}
