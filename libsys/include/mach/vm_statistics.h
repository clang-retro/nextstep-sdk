/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Virtual memory statistics (NeXTSTEP SDK). */
#ifndef _MACH_VM_STATISTICS_H_
#define _MACH_VM_STATISTICS_H_

/* The result of vm_statistics. */
struct vm_statistics {
    long pagesize;
    long free_count;
    long active_count;
    long inactive_count;
    long wire_count;
    long zero_fill_count;
    long reactivations;
    long pageins;
    long pageouts;
    long faults;
    long cow_faults;
    long lookups;
    long hits;
};
typedef struct vm_statistics *vm_statistics_t;
typedef struct vm_statistics vm_statistics_data_t;

#endif /* _MACH_VM_STATISTICS_H_ */
