/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The profiling functions: they count the program counter and the
 * calls, and write the data for gprof (gmon.out) or prof (mon.out).
 */
#ifndef __MONITOR_HEADER__
#define __MONITOR_HEADER__

#ifdef __cplusplus
extern "C" {
#endif
void monstartup(char *lowpc, char *highpc);
void monitor(char *lowpc, char *highpc, char *buf, int bufsiz, int cntsiz);
void moncontrol(int mode);
void monoutput(const char *filename);
void moninit(void);
void monreset(void);
void moncount(char *frompc, char *selfpc);
void monaddition(char *lowpc, char *highpc);
#ifdef __cplusplus
}
#endif

#endif /* __MONITOR_HEADER__ */
