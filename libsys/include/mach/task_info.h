/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Information about a task (NeXTSTEP SDK). */
#ifndef _MACH_TASK_INFO_H_
#define _MACH_TASK_INFO_H_

#include <mach/time_value.h>

typedef int *task_info_t;
#define TASK_INFO_MAX 1024
typedef int task_info_data_t[TASK_INFO_MAX];

#define TASK_BASIC_INFO 1
/* The result of task_info with TASK_BASIC_INFO. */
struct task_basic_info {
    int suspend_count;
    int base_priority;
    unsigned int virtual_size;
    unsigned int resident_size;
    time_value_t user_time;
    time_value_t system_time;
};
typedef struct task_basic_info task_basic_info_data_t;
typedef struct task_basic_info *task_basic_info_t;
#define TASK_BASIC_INFO_COUNT (sizeof(task_basic_info_data_t) / sizeof(int))

#define TASK_THREAD_TIMES_INFO 3
/* The result of task_info with TASK_THREAD_TIMES_INFO. */
struct task_thread_times_info {
    time_value_t user_time;
    time_value_t system_time;
};
typedef struct task_thread_times_info task_thread_times_info_data_t;
typedef struct task_thread_times_info *task_thread_times_info_t;
#define TASK_THREAD_TIMES_INFO_COUNT (sizeof(task_thread_times_info_data_t) / sizeof(int))

#endif /* _MACH_TASK_INFO_H_ */
