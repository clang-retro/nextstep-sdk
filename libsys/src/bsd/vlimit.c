/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The 4.2BSD call vlimit, on top of getrlimit and setrlimit. */
#include <errno.h>
#include <sys/resource.h>
#include <sys/vlimit.h>

/* Set the current limit of resource (LIM_CPU to LIM_MAXRSS) to value. If
 * value is -1, do not change the limit. Return the old limit, or -1 on
 * an error. */
int
vlimit(int resource, int value)
{
    struct rlimit rl;
    int old;
    if (resource == LIM_NORAISE)
        return 0;
    if (resource < LIM_CPU || resource > LIM_MAXRSS) {
        errno = EINVAL;
        return -1;
    }
    /* The kernel numbers are the LIM_ numbers minus 1. */
    if (getrlimit(resource - 1, &rl) < 0)
        return -1;
    old = rl.rlim_cur > 0x7fffffff ? 0x7fffffff : (int)rl.rlim_cur;
    if (value == -1)
        return old;
    rl.rlim_cur = (rlim_t)value;
    if (setrlimit(resource - 1, &rl) < 0)
        return -1;
    return old;
}
