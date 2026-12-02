/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The table of exported file systems (NFS): one line for each
 * directory, with the directory and its options.
 */
#ifndef _EXPORTENT_H_
#define _EXPORTENT_H_

#include <stdio.h>

#define TABFILE "/etc/xtab" /* the table */

#define ACCESS_OPT "access" /* the hosts that can mount the file system */
#define ROOT_OPT "root"     /* the hosts with root access */
#define RO_OPT "ro"         /* export read-only */
#define RW_OPT "rw"         /* export read-mostly */
#define ANON_OPT "anon"     /* the user ID for anonymous requests */
#define SECURE_OPT "secure" /* use secure NFS */
#define WINDOW_OPT "window" /* the time window of a credential */

struct exportent {
    char *xent_dirname; /* the directory or file */
    char *xent_options; /* the options, separated by commas */
};

#ifdef __cplusplus
extern "C" {
#endif
FILE *setexportent(void);
void endexportent(FILE *filep);
int remexportent(FILE *filep, char *dirname);
int addexportent(FILE *filep, char *dirname, char *options);
char *getexportopt(struct exportent *xent, char *opt);
struct exportent *getexportent(FILE *filep);
#ifdef __cplusplus
}
#endif

#endif /* _EXPORTENT_H_ */
