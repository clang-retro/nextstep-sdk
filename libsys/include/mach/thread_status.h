/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Thread states of the processor (NeXTSTEP SDK). */
#ifndef _MACH_THREAD_STATUS_H_
#define _MACH_THREAD_STATUS_H_

typedef int *thread_state_t;
#define THREAD_STATE_MAX 1024
typedef int thread_state_data_t[THREAD_STATE_MAX];

#if defined(__m68k__)
#include <mach/m68k/thread_status.h>
#elif defined(__i386__)
#include <mach/i386/thread_status.h>
#endif

#endif /* _MACH_THREAD_STATUS_H_ */
