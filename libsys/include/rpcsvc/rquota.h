/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The protocol of the remote quota server (NeXTSTEP SDK). */
#ifndef _RPCSVC_RQUOTA_H_
#define _RPCSVC_RQUOTA_H_

#include <rpc/rpc.h>

#define RQUOTAPROG 100011
#define RQUOTAVERS_ORIG 1
#define RQUOTAVERS 1
#define RQUOTAPROC_GETQUOTA 1
#define RQUOTAPROC_GETACTIVEQUOTA 2

/* The arguments of the procedures. */
struct getquota_args {
    char *gqa_pathp; /* a path in the file system */
    int gqa_uid;     /* the user */
};

/* The quota of a user. */
struct rquota {
    int rq_bsize; /* the size of a block */
    bool_t rq_active;
    u_long rq_bhardlimit;
    u_long rq_bsoftlimit;
    u_long rq_curblocks;
    u_long rq_fhardlimit;
    u_long rq_fsoftlimit;
    u_long rq_curfiles;
    u_long rq_btimeleft;
    u_long rq_ftimeleft;
};

enum gqr_status { Q_OK = 1, Q_NOQUOTA = 2, Q_EPERM = 3 };

/* The result of the procedures. */
struct getquota_rslt {
    enum gqr_status gqr_status;
    struct rquota gqr_rquota; /* only for Q_OK */
};

#ifdef __cplusplus
extern "C" {
#endif
bool_t xdr_getquota_args(XDR *, struct getquota_args *);
bool_t xdr_getquota_rslt(XDR *, struct getquota_rslt *);
bool_t xdr_rquota(XDR *, struct rquota *);
#ifdef __cplusplus
}
#endif

#endif /* _RPCSVC_RQUOTA_H_ */
