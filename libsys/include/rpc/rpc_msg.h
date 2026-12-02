/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The messages of remote procedure calls (RFC 1057) (NeXTSTEP SDK). */
#ifndef _RPC_RPC_MSG_H_
#define _RPC_RPC_MSG_H_

#include <rpc/auth.h>
#include <rpc/clnt.h>
#include <rpc/xdr.h>

#define RPC_MSG_VERSION ((u_long)2)
#define RPC_SERVICE_PORT ((u_short)2048)

enum msg_type { CALL = 0, REPLY = 1 };

enum reply_stat { MSG_ACCEPTED = 0, MSG_DENIED = 1 };

enum accept_stat {
    SUCCESS = 0,
    PROG_UNAVAIL = 1,
    PROG_MISMATCH = 2,
    PROC_UNAVAIL = 3,
    GARBAGE_ARGS = 4,
    SYSTEM_ERR = 5
};

enum reject_stat { RPC_MISMATCH = 0, AUTH_ERROR = 1 };

/* The body of a reply that the server accepted. */
struct accepted_reply {
    struct opaque_auth ar_verf;
    enum accept_stat ar_stat;
    union {
        struct {
            u_long low;
            u_long high;
        } AR_versions;
        struct {
            caddr_t where;
            xdrproc_t proc;
        } AR_results;
    } ru;
#define ar_results ru.AR_results
#define ar_vers ru.AR_versions
};

/* The body of a reply that the server rejected. */
struct rejected_reply {
    enum reject_stat rj_stat;
    union {
        struct {
            u_long low;
            u_long high;
        } RJ_versions;
        enum auth_stat RJ_why;
    } ru;
#define rj_vers ru.RJ_versions
#define rj_why ru.RJ_why
};

/* The body of a reply. */
struct reply_body {
    enum reply_stat rp_stat;
    union {
        struct accepted_reply RP_ar;
        struct rejected_reply RP_dr;
    } ru;
#define rp_acpt ru.RP_ar
#define rp_rjct ru.RP_dr
};

/* The body of a call. */
struct call_body {
    u_long cb_rpcvers; /* must be 2 */
    u_long cb_prog;
    u_long cb_vers;
    u_long cb_proc;
    struct opaque_auth cb_cred;
    struct opaque_auth cb_verf;
};

/* A message: a call or a reply. */
struct rpc_msg {
    u_long rm_xid;
    enum msg_type rm_direction;
    union {
        struct call_body RM_cmb;
        struct reply_body RM_rmb;
    } ru;
#define rm_call ru.RM_cmb
#define rm_reply ru.RM_rmb
};
#define acpted_rply ru.RM_rmb.ru.RP_ar
#define rjcted_rply ru.RM_rmb.ru.RP_dr

#ifdef __cplusplus
extern "C" {
#endif
bool_t xdr_callmsg(XDR *, struct rpc_msg *);
bool_t xdr_callhdr(XDR *, struct rpc_msg *);
bool_t xdr_replymsg(XDR *, struct rpc_msg *);
bool_t xdr_accepted_reply(XDR *, struct accepted_reply *);
bool_t xdr_rejected_reply(XDR *, struct rejected_reply *);
void _seterr_reply(struct rpc_msg *msg, struct rpc_err *error);
#ifdef __cplusplus
}
#endif

#endif /* _RPC_RPC_MSG_H_ */
