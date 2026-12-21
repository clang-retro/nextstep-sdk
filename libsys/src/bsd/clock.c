/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The POSIX clocks for NeXTSTEP: clock_gettime, clock_getres and
 * clock_settime, and nanosleep. The kernel has only the time of day, so all the clocks
 * use gettimeofday. The monotonic clocks are the time of day, but they do
 * not go back when the time of day is set back.
 */
#include <errno.h>
#include <mach/cthreads.h>
#include <stddef.h>
#include <sys/select.h>
#include <sys/time.h>
#include <time.h>

/* Return 1 if id is a clock that this file knows. */
static int
known_clock(clockid_t id)
{
    return id == 0 || id == 1 || id == 4 || id == 5 || id == 6 || id == 7;
}

/* Return 1 if id is a monotonic clock (CLOCK_MONOTONIC,
 * CLOCK_MONOTONIC_RAW, CLOCK_MONOTONIC_COARSE or CLOCK_BOOTTIME). */
static int
is_monotonic(clockid_t id)
{
    return id >= 4 && id <= 7;
}

/* Put the time of the clock id in *ts. Return 0, or -1 and set errno. */
int
clock_gettime(clockid_t id, struct timespec *ts)
{
    struct timeval tv;
    if (!known_clock(id)) {
        errno = EINVAL;
        return -1;
    }
    if (gettimeofday(&tv, NULL) < 0)
        return -1;
    if (is_monotonic(id)) {
        /* The monotonic clocks do not go back when the time of day is set
         * back: they keep the last time that they gave until the time of
         * day passes it. */
        static struct timeval last;
        static spin_lock_t last_lock;
        spin_lock(&last_lock);
        if (tv.tv_sec < last.tv_sec ||
            (tv.tv_sec == last.tv_sec && tv.tv_usec < last.tv_usec))
            tv = last;
        last = tv;
        spin_unlock(&last_lock);
    }
    ts->tv_sec = tv.tv_sec;
    ts->tv_nsec = tv.tv_usec * 1000L;
    return 0;
}

/* Put the resolution of the clock id (one microsecond) in *res. */
int
clock_getres(clockid_t id, struct timespec *res)
{
    if (!known_clock(id)) {
        errno = EINVAL;
        return -1;
    }
    if (res) {
        res->tv_sec = 0;
        res->tv_nsec = 1000;
    }
    return 0;
}

/* Set the real-time clock (CLOCK_REALTIME) to *ts. The other clocks
 * cannot be set. */
int
clock_settime(clockid_t id, const struct timespec *ts)
{
    struct timeval tv;
    if (id != 1) {
        errno = EINVAL;
        return -1;
    }
    tv.tv_sec = ts->tv_sec;
    tv.tv_usec = ts->tv_nsec / 1000;
    return settimeofday(&tv, NULL);
}

/* Wait for the time in *req. If a signal stops the wait, put the time
 * that is left in *rem (if it is not NULL) and return -1 with EINTR. */
int
nanosleep(const struct timespec *req, struct timespec *rem)
{
    struct timeval tv, start, end;
    if (req->tv_nsec < 0 || req->tv_nsec >= 1000000000L || req->tv_sec < 0) {
        errno = EINVAL;
        return -1;
    }
    tv.tv_sec = req->tv_sec;
    tv.tv_usec = (req->tv_nsec + 999) / 1000;
    gettimeofday(&start, NULL);
    if (select(0, NULL, NULL, NULL, &tv) < 0) {
        if (rem) {
            long long left;
            gettimeofday(&end, NULL);
            left =
                ((long long)req->tv_sec * 1000000 + (req->tv_nsec + 999) / 1000) -
                (((long long)end.tv_sec - start.tv_sec) * 1000000 + (end.tv_usec - start.tv_usec));
            if (left < 0)
                left = 0;
            rem->tv_sec = (time_t)(left / 1000000);
            rem->tv_nsec = (long)(left % 1000000) * 1000;
        }
        return -1;
    }
    return 0;
}
