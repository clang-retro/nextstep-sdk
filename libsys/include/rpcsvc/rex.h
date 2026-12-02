/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The protocol of the remote execution server (NeXTSTEP SDK). */
#ifndef _RPCSVC_REX_H_
#define _RPCSVC_REX_H_

#include <rpc/rpc.h>

#define REXPROG 100017
#define REXVERS 1
#define REXPROC_NULL 0
#define REXPROC_START 1
#define REXPROC_WAIT 2
#define REXPROC_MODES 3
#define REXPROC_WINCH 4
#define REXPROC_SIGNAL 5

#define REX_INTERACTIVE 1 /* use a pseudo terminal */

#ifndef _SGTTYB_
#define _SGTTYB_
/* The basic modes of a terminal (4.3BSD). */
struct sgttyb {
    char sg_ispeed;
    char sg_ospeed;
    char sg_erase;
    char sg_kill;
    short sg_flags;
};
/* The special characters of a terminal (4.3BSD). */
struct tchars {
    char t_intrc;
    char t_quitc;
    char t_startc;
    char t_stopc;
    char t_eofc;
    char t_brkc;
};
/* The local special characters of a terminal (4.3BSD). */
struct ltchars {
    char t_suspc;
    char t_dsuspc;
    char t_rprntc;
    char t_flushc;
    char t_werasc;
    char t_lnextc;
};
#endif

/* The size of a terminal for REXPROC_WINCH. */
struct rex_ttysize {
    int ts_lines;
    int ts_cols;
};

/* The arguments of REXPROC_START. */
struct rex_start {
    char **rst_cmd;      /* the command and its arguments, NULL at the end */
    char *rst_host;      /* the host of the directory */
    char *rst_fsname;    /* the file system of the directory */
    char *rst_dirwithin; /* the directory in the file system */
    char **rst_env;      /* the environment, NULL at the end */
    u_short rst_port0;   /* the port of the standard input */
    u_short rst_port1;   /* the port of the standard output */
    u_short rst_port2;   /* the port of the standard error */
    u_long rst_flags;
};

/* The result of REXPROC_START and REXPROC_WAIT. */
struct rex_result {
    int rlt_stat;
    char *rlt_message;
};

/* The terminal modes for REXPROC_MODES. */
struct rex_ttymode {
    struct sgttyb basic;
    struct tchars more;
    struct ltchars yetmore;
    u_long andmore;
};

#ifdef __cplusplus
extern "C" {
#endif
bool_t xdr_rex_start(XDR *, struct rex_start *);
bool_t xdr_rex_result(XDR *, struct rex_result *);
bool_t xdr_rex_ttymode(XDR *, struct rex_ttymode *);
bool_t xdr_rex_ttysize(XDR *, struct rex_ttysize *);
#ifdef __cplusplus
}
#endif

#endif /* _RPCSVC_REX_H_ */
