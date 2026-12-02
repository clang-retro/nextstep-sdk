/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The protocol of the remote users server (NeXTSTEP SDK). */
#ifndef _RPCSVC_RUSERS_H_
#define _RPCSVC_RUSERS_H_

#include <rpc/rpc.h>
#include <utmp.h>

#define RUSERSPROG 100002
#define RUSERSVERS_ORIG 1
#define RUSERSVERS_IDLE 2
#define RUSERSVERS 2
#define RUSERSPROC_NUM 1
#define RUSERSPROC_NAMES 2
#define RUSERSPROC_ALLNAMES 3
#define MAXUSERS 100

/* The users of version 1. */
struct utmparr {
    struct utmp **uta_arr;
    int uta_cnt;
};

/* A user and the idle time of the terminal. */
struct utmpidle {
    struct utmp ui_utmp;
    unsigned ui_idle;
};

/* The users of version 2. */
struct utmpidlearr {
    struct utmpidle **uia_arr;
    int uia_cnt;
};

#ifdef __cplusplus
extern "C" {
#endif
bool_t xdr_utmparr(XDR *, struct utmparr *);
bool_t xdr_utmpidlearr(XDR *, struct utmpidlearr *);
#ifdef __cplusplus
}
#endif

#endif /* _RPCSVC_RUSERS_H_ */
