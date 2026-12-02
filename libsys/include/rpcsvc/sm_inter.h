/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The protocol of the network status monitor (NeXTSTEP SDK). */
#ifndef _RPCSVC_SM_INTER_H_
#define _RPCSVC_SM_INTER_H_

#include <rpc/rpc.h>

#define SM_PROG 100024
#define SM_VERS 1
#define SM_STAT 1
#define SM_MON 2
#define SM_UNMON 3
#define SM_UNMON_ALL 4
#define SM_SIMU_CRASH 5
#define SM_MAXSTRLEN 1024

struct sm_name {
    char *mon_name;
};
typedef struct sm_name sm_name;

/* The procedure that the monitor calls when a host changes state. */
struct my_id {
    char *my_name;
    int my_prog;
    int my_vers;
    int my_proc;
};
typedef struct my_id my_id;

struct mon_id {
    char *mon_name; /* the host to monitor */
    struct my_id my_id;
};
typedef struct mon_id mon_id;

struct mon {
    struct mon_id mon_id;
    char priv[16]; /* private data that the monitor gives back */
};
typedef struct mon mon;

struct sm_stat {
    int state;
};
typedef struct sm_stat sm_stat;

enum res { stat_succ = 0, stat_fail = 1 };
typedef enum res res;

struct sm_stat_res {
    res res_stat;
    int state;
};
typedef struct sm_stat_res sm_stat_res;

/* The message that the monitor sends when a host changes state. */
struct status {
    char *mon_name;
    int state;
    char priv[16];
};
typedef struct status status;

#ifdef __cplusplus
extern "C" {
#endif
bool_t xdr_sm_name(XDR *, sm_name *);
bool_t xdr_my_id(XDR *, my_id *);
bool_t xdr_mon_id(XDR *, mon_id *);
bool_t xdr_mon(XDR *, mon *);
bool_t xdr_sm_stat(XDR *, sm_stat *);
bool_t xdr_res(XDR *, res *);
bool_t xdr_sm_stat_res(XDR *, sm_stat_res *);
bool_t xdr_status(XDR *, status *);
#ifdef __cplusplus
}
#endif

#endif /* _RPCSVC_SM_INTER_H_ */
