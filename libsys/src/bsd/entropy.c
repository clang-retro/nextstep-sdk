/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * getentropy for picolibc's arc4random (and thus for C++'s
 * std::random_device). The NeXTSTEP kernel has no source of random data.
 * getentropy mixes the values that change from one run to the next: the
 * time of day in microseconds, the process numbers, the virtual memory
 * statistics of the system, stack addresses and the jitter of the clock.
 * These values are hard to guess, but they are not a cryptographic
 * source. Do not use them for keys.
 */
#include <errno.h>
#include <mach/mach.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <unistd.h>

/* The state of the mixer: a 64-bit value. */
static uint64_t pool;

/* Mix the 32-bit value v into the pool (a multiply-xorshift step, as in
 * SplitMix64). */
static void
mix(uint32_t v)
{
    uint64_t z = pool + 0x9E3779B97F4A7C15ULL + v;
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
    pool = z ^ (z >> 31);
}

/* Mix the time of day and the jitter of the clock into the pool. */
static void
mix_time(void)
{
    struct timeval tv, prev;
    gettimeofday(&prev, NULL);
    mix((uint32_t)prev.tv_sec);
    mix((uint32_t)prev.tv_usec);
    /* The number of loops until the clock changes depends on the load of
     * the system and on the cache. */
    for (int i = 0; i < 4; i++) {
        uint32_t loops = 0;
        do {
            gettimeofday(&tv, NULL);
            loops++;
        } while (tv.tv_usec == prev.tv_usec && loops < 100000);
        mix(loops);
        mix((uint32_t)tv.tv_usec);
        prev = tv;
    }
}

/* Put len bytes (at most 256) of unpredictable data in buf. Return 0, or
 * -1 with EIO if len is too large. */
int
getentropy(void *buf, size_t len)
{
    static int started;
    unsigned char *p = buf;
    vm_statistics_data_t vs;
    int local;

    if (len > 256) {
        errno = EIO;
        return -1;
    }
    if (!started) {
        mix((uint32_t)getpid());
        mix((uint32_t)getppid());
        mix((uint32_t)getuid());
        mix((uint32_t)(uintptr_t)&local);
        mix((uint32_t)(uintptr_t)buf);
        started = 1;
    }
    if (vm_statistics(task_self(), &vs) == KERN_SUCCESS) {
        const long *w = (const long *)&vs;
        for (size_t i = 0; i < sizeof vs / sizeof *w; i++)
            mix((uint32_t)w[i]);
    }
    mix_time();
    while (len) {
        size_t n = len < 8 ? len : 8;
        mix((uint32_t)len);
        memcpy(p, &pool, n);
        p += n;
        len -= n;
    }
    return 0;
}

/* Return 1 if this process is a child that fork made after the last
 * call, so that arc4random starts again with new data. */
int
arc4random_fork_detect(void)
{
    static pid_t last;
    pid_t pid = getpid();
    int changed = last != 0 && last != pid;
    last = pid;
    return changed;
}

/* Stop the program: arc4random cannot get data. */
void
arc4random_abort(void)
{
    abort();
}
