/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The 4.2BSD resource limits of vlimit. Use setrlimit in new programs.
 */
#ifndef _SYS_VLIMIT_H_
#define _SYS_VLIMIT_H_

#define LIM_NORAISE 0 /* not used */
#define LIM_CPU 1     /* CPU time */
#define LIM_FSIZE 2   /* file size */
#define LIM_DATA 3    /* data size */
#define LIM_STACK 4   /* stack size */
#define LIM_CORE 5    /* core file size */
#define LIM_MAXRSS 6  /* resident set size */

#define NLIMITS 6

#ifdef __cplusplus
extern "C" {
#endif
int vlimit(int resource, int value);
#ifdef __cplusplus
}
#endif

#endif /* _SYS_VLIMIT_H_ */
