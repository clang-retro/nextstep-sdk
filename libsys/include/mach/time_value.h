/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Time values of the Mach kernel (NeXTSTEP SDK). */
#ifndef _MACH_TIME_VALUE_H_
#define _MACH_TIME_VALUE_H_

/* A time in seconds and microseconds. */
struct time_value {
    long seconds;
    long microseconds;
};
typedef struct time_value time_value_t;

#endif /* _MACH_TIME_VALUE_H_ */
