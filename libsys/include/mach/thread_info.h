/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Information about a thread (NeXTSTEP SDK). */
#ifndef _MACH_THREAD_INFO_H_
#define _MACH_THREAD_INFO_H_

#include <mach/boolean.h>
#include <mach/time_value.h>

typedef int *thread_info_t;
#define THREAD_INFO_MAX 1024
typedef int thread_info_data_t[THREAD_INFO_MAX];

#define THREAD_BASIC_INFO 1
/* The result of thread_info with THREAD_BASIC_INFO. */
struct thread_basic_info {
    time_value_t user_time;
    time_value_t system_time;
    int cpu_usage;
    int base_priority;
    int cur_priority;
    int run_state;
    int flags;
    int suspend_count;
    long sleep_time;
};
typedef struct thread_basic_info thread_basic_info_data_t;
typedef struct thread_basic_info *thread_basic_info_t;
#define THREAD_BASIC_INFO_COUNT (sizeof(thread_basic_info_data_t) / sizeof(int))

#define TH_USAGE_SCALE 1000
#define TH_STATE_RUNNING         1
#define TH_STATE_STOPPED         2
#define TH_STATE_WAITING         3
#define TH_STATE_UNINTERRUPTIBLE 4
#define TH_STATE_HALTED          5
#define TH_FLAGS_SWAPPED 0x1
#define TH_FLAGS_IDLE    0x2

#define THREAD_SCHED_INFO 2
/* The result of thread_info with THREAD_SCHED_INFO. */
struct thread_sched_info {
    int policy;
    int data;
    int base_priority;
    int max_priority;
    int cur_priority;
    boolean_t depressed;
    int depress_priority;
};
typedef struct thread_sched_info thread_sched_info_data_t;
typedef struct thread_sched_info *thread_sched_info_t;
#define THREAD_SCHED_INFO_COUNT (sizeof(thread_sched_info_data_t) / sizeof(int))

#endif /* _MACH_THREAD_INFO_H_ */
