/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Information about the host and its processors (NeXTSTEP SDK). */
#ifndef _MACH_HOST_INFO_H_
#define _MACH_HOST_INFO_H_

#include <mach/boolean.h>
#include <mach/machine.h>

typedef int *host_info_t;
#define HOST_INFO_MAX 1024
typedef int host_info_data_t[HOST_INFO_MAX];
typedef char kernel_version_t[512];

#define HOST_BASIC_INFO 1
/* The result of host_info with HOST_BASIC_INFO. */
struct host_basic_info {
    int max_cpus;
    int avail_cpus;
    int memory_size;
    cpu_type_t cpu_type;
    cpu_subtype_t cpu_subtype;
};
typedef struct host_basic_info host_basic_info_data_t;
typedef struct host_basic_info *host_basic_info_t;
#define HOST_BASIC_INFO_COUNT (sizeof(host_basic_info_data_t) / sizeof(int))

#define HOST_PROCESSOR_SLOTS 2

#define HOST_SCHED_INFO 3
/* The result of host_info with HOST_SCHED_INFO. */
struct host_sched_info {
    int min_timeout;
    int min_quantum;
};
typedef struct host_sched_info host_sched_info_data_t;
typedef struct host_sched_info *host_sched_info_t;
#define HOST_SCHED_INFO_COUNT (sizeof(host_sched_info_data_t) / sizeof(int))

#define HOST_LOAD_INFO 4
/* The result of host_info with HOST_LOAD_INFO. */
struct host_load_info {
    long avenrun[3];
    long mach_factor[3];
};
typedef struct host_load_info host_load_info_data_t;
typedef struct host_load_info *host_load_info_t;
#define HOST_LOAD_INFO_COUNT (sizeof(host_load_info_data_t) / sizeof(int))

typedef int *processor_info_t;
#define PROCESSOR_INFO_MAX 1024
typedef int processor_info_data_t[PROCESSOR_INFO_MAX];

#define PROCESSOR_BASIC_INFO 1
/* The result of processor_info with PROCESSOR_BASIC_INFO. */
struct processor_basic_info {
    cpu_type_t cpu_type;
    cpu_subtype_t cpu_subtype;
    boolean_t running;
    int slot_num;
    boolean_t is_master;
};
typedef struct processor_basic_info processor_basic_info_data_t;
typedef struct processor_basic_info *processor_basic_info_t;
#define PROCESSOR_BASIC_INFO_COUNT (sizeof(processor_basic_info_data_t) / sizeof(int))

typedef int *processor_set_info_t;
#define PROCESSOR_SET_INFO_MAX 1024
typedef int processor_set_info_data_t[PROCESSOR_SET_INFO_MAX];

#define PROCESSOR_SET_BASIC_INFO 1
/* The result of processor_set_info with PROCESSOR_SET_BASIC_INFO. */
struct processor_set_basic_info {
    int processor_count;
    int task_count;
    int thread_count;
    int load_average;
    int mach_factor;
};
typedef struct processor_set_basic_info processor_set_basic_info_data_t;
typedef struct processor_set_basic_info *processor_set_basic_info_t;
#define PROCESSOR_SET_BASIC_INFO_COUNT (sizeof(processor_set_basic_info_data_t) / sizeof(int))

#define PROCESSOR_SET_SCHED_INFO 2
/* The result of processor_set_info with PROCESSOR_SET_SCHED_INFO. */
struct processor_set_sched_info {
    int policies;
    int max_priority;
};
typedef struct processor_set_sched_info processor_set_sched_info_data_t;
typedef struct processor_set_sched_info *processor_set_sched_info_t;
#define PROCESSOR_SET_SCHED_INFO_COUNT (sizeof(processor_set_sched_info_data_t) / sizeof(int))

/* The result of xxx_host_info. */
struct machine_info {
    int major_version;
    int minor_version;
    int max_cpus;
    int avail_cpus;
    int memory_size;
};
typedef struct machine_info machine_info_data_t;
typedef struct machine_info *machine_info_t;

/* The result of xxx_slot_info. */
struct machine_slot {
    boolean_t is_cpu;
    cpu_type_t cpu_type;
    cpu_subtype_t cpu_subtype;
    boolean_t running;
    long cpu_ticks[3];
    long clock_freq;
};
typedef struct machine_slot machine_slot_data_t;
typedef struct machine_slot *machine_slot_t;

#endif /* _MACH_HOST_INFO_H_ */
