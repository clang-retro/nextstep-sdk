/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Time, timer, resource and wait calls of the 4.3BSD layer of the
 * NeXTSTEP kernel. picolibc has a 64-bit time_t, so these functions change
 * each time value to and from the 32-bit 4.3BSD form.
 */
#include "../libsys.h"
#include <sys/resource.h>
#include <sys/select.h>
#include <sys/time.h>
#include <sys/times.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>
#include <utime.h>

/* Change a picolibc time value to the kernel form. Return -1 and set
 * errno if the value does not fit. */
static int
to_nx(struct nx_timeval *n, const struct timeval *t)
{
    if ((long)t->tv_sec != t->tv_sec) {
        errno = EOVERFLOW;
        return -1;
    }
    n->tv_sec = (long)t->tv_sec;
    n->tv_usec = (long)t->tv_usec;
    return 0;
}

/* Change a kernel time value to the picolibc form. */
static void
from_nx(struct timeval *t, const struct nx_timeval *n)
{
    t->tv_sec = n->tv_sec;
    t->tv_usec = n->tv_usec;
}

/* Get the value of interval timer which. */
int
getitimer(int which, struct itimerval *v)
{
    struct nx_timeval n[2];
    if (NX2(NX_SYS_getitimer, which, n) < 0)
        return -1;
    from_nx(&v->it_interval, &n[0]);
    from_nx(&v->it_value, &n[1]);
    return 0;
}

/* Set interval timer which to v. Put the old value in *ov if ov is not
 * null. */
int
setitimer(int which, const struct itimerval *restrict v, struct itimerval *restrict ov)
{
    struct nx_timeval n[2], o[2];
    if (to_nx(&n[0], &v->it_interval) < 0 || to_nx(&n[1], &v->it_value) < 0)
        return -1;
    if (NX3(NX_SYS_setitimer, which, n, ov ? o : NULL) < 0)
        return -1;
    if (ov) {
        from_nx(&ov->it_interval, &o[0]);
        from_nx(&ov->it_value, &o[1]);
    }
    return 0;
}

/* Set the access and the modification times of the file at path. A null
 * times gives the current time. */
int
utimes(const char *path, const struct timeval times[2])
{
    struct nx_timeval n[2];
    if (!times) {
        struct timeval now[2];
        gettimeofday(&now[0], NULL);
        now[1] = now[0];
        return utimes(path, now);
    }
    if (to_nx(&n[0], &times[0]) < 0 || to_nx(&n[1], &times[1]) < 0)
        return -1;
    return (int)NX2(NX_SYS_utimes, path, n);
}

/* Set the access and the modification times of the file at path, in
 * seconds. A null t gives the current time. */
int
utime(const char *path, const struct utimbuf *t)
{
    struct timeval tv[2];
    if (!t)
        return utimes(path, NULL);
    tv[0].tv_sec = t->actime;
    tv[0].tv_usec = 0;
    tv[1].tv_sec = t->modtime;
    tv[1].tv_usec = 0;
    return utimes(path, tv);
}

/* Set the time of day. The time zone argument is not used. */
int
settimeofday(const struct timeval *tv, const struct timezone *tz)
{
    struct nx_timeval n;
    (void)tz;
    if (to_nx(&n, tv) < 0)
        return -1;
    return (int)NX2(NX_SYS_settimeofday, &n, 0);
}

/* Change the system time slowly by delta. Put the remaining change of an
 * earlier call in *olddelta if it is not null. */
int
adjtime(const struct timeval *delta, struct timeval *olddelta)
{
    struct nx_timeval n, o;
    if (to_nx(&n, delta) < 0)
        return -1;
    if (NX2(NX_SYS_adjtime, &n, olddelta ? &o : NULL) < 0)
        return -1;
    if (olddelta)
        from_nx(olddelta, &o);
    return 0;
}

/* Copy kernel resource usage to the picolibc form. */
static void
from_nx_rusage(struct rusage *r, const struct nx_rusage *n)
{
    from_nx(&r->ru_utime, &n->ru_utime);
    from_nx(&r->ru_stime, &n->ru_stime);
}

/* Get the resource usage of the process or of its children. */
int
getrusage(int who, struct rusage *r)
{
    struct nx_rusage n;
    if (NX2(NX_SYS_getrusage, who, &n) < 0)
        return -1;
    from_nx_rusage(r, &n);
    return 0;
}

/* Get the resource limit res. */
int
getrlimit(int res, struct rlimit *rl)
{
    long l[2];
    if (NX2(NX_SYS_getrlimit, res, l) < 0)
        return -1;
    /* The kernel uses 0x7fffffff for "no limit". */
    rl->rlim_cur = l[0] == 0x7fffffff ? RLIM_INFINITY : (rlim_t)l[0];
    rl->rlim_max = l[1] == 0x7fffffff ? RLIM_INFINITY : (rlim_t)l[1];
    return 0;
}

/* Set the resource limit res. */
int
setrlimit(int res, const struct rlimit *rl)
{
    long l[2];
    l[0] = rl->rlim_cur == RLIM_INFINITY || rl->rlim_cur > 0x7fffffff ? 0x7fffffff
                                                                      : (long)rl->rlim_cur;
    l[1] = rl->rlim_max == RLIM_INFINITY || rl->rlim_max > 0x7fffffff ? 0x7fffffff
                                                                      : (long)rl->rlim_max;
    return (int)NX2(NX_SYS_setrlimit, res, l);
}

/* Wait for child process pid (or any child, if pid is -1). Put its status
 * in *status and its resource usage in *r if they are not null. */
pid_t
wait4(pid_t pid, int *status, int options, struct rusage *r)
{
    struct nx_rusage n;
    long st = 0;
    long p = NX4(NX_SYS_wait4, pid, &st, options, r ? &n : NULL);
    if (p < 0)
        return -1;
    if (status)
        *status = (int)st;
    if (r)
        from_nx_rusage(r, &n);
    return (pid_t)p;
}

/* Wait for any child process. */
pid_t
wait3(int *status, int options, struct rusage *r)
{
    return wait4(-1, status, options, r);
}

/* Wait for child process pid. */
pid_t
waitpid(pid_t pid, int *status, int options)
{
    return wait4(pid, status, options, NULL);
}

/* Wait until a descriptor in the sets is ready, or until the time in
 * timeout is over. Return the number of ready descriptors. */
int
select(int nfds, fd_set *r, fd_set *w, fd_set *e, struct timeval *timeout)
{
    struct nx_timeval n;
    if (timeout && to_nx(&n, timeout) < 0)
        return -1;
    long ret = NX5(NX_SYS_select, nfds, r, w, e, timeout ? &n : NULL);
    if (ret >= 0 && timeout)
        from_nx(timeout, &n);
    return (int)ret;
}

/* Stop the process for usec microseconds. */
int
usleep(useconds_t usec)
{
    struct timeval tv;
    tv.tv_sec = usec / 1000000;
    tv.tv_usec = usec % 1000000;
    return select(0, NULL, NULL, NULL, &tv) < 0 ? -1 : 0;
}

/* Send SIGALRM to the process after secs seconds. Return the number of
 * seconds that remained on an earlier alarm. */
unsigned
alarm(unsigned secs)
{
    struct itimerval v = { { 0, 0 }, { (time_t)secs, 0 } }, o;
    if (setitimer(ITIMER_REAL, &v, &o) < 0)
        return (unsigned)-1;
    return (unsigned)o.it_value.tv_sec + (o.it_value.tv_usec ? 1 : 0);
}

/* Send SIGALRM to the process after usec microseconds, and then each
 * interval microseconds. Return the microseconds that remained on an
 * earlier alarm. */
useconds_t
ualarm(useconds_t usec, useconds_t interval)
{
    struct itimerval v, o;
    v.it_value.tv_sec = usec / 1000000;
    v.it_value.tv_usec = usec % 1000000;
    v.it_interval.tv_sec = interval / 1000000;
    v.it_interval.tv_usec = interval % 1000000;
    if (setitimer(ITIMER_REAL, &v, &o) < 0)
        return (useconds_t)-1;
    return (useconds_t)(o.it_value.tv_sec * 1000000 + o.it_value.tv_usec);
}

/* Get the processor times of the process and of its children, in
 * CLK_TCK units. Return the real time in the same units. */
clock_t
times(struct tms *t)
{
    struct rusage self, child;
    struct timeval now;
    if (getrusage(RUSAGE_SELF, &self) < 0 || getrusage(RUSAGE_CHILDREN, &child) < 0)
        return (clock_t)-1;
#define TICKS(tv) ((clock_t)(tv).tv_sec * CLK_TCK + (clock_t)(tv).tv_usec * CLK_TCK / 1000000)
    t->tms_utime = TICKS(self.ru_utime);
    t->tms_stime = TICKS(self.ru_stime);
    t->tms_cutime = TICKS(child.ru_utime);
    t->tms_cstime = TICKS(child.ru_stime);
    gettimeofday(&now, NULL);
    return TICKS(now);
#undef TICKS
}
