/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The XDR functions of the messages of remote procedure calls (RFC
 * 1057), and the global data of the RPC library.
 */
#include <rpc/pmap_clnt.h>
#include <rpc/rpc.h>
#include <stdlib.h>
#include <string.h>

struct opaque_auth _null_auth;
struct rpc_createerr rpc_createerr;
fd_set svc_fdset;

/* Encode or decode the credentials or the verifier ap. */
bool_t
xdr_opaque_auth(XDR *xdrs, struct opaque_auth *ap)
{
    if (!xdr_enum(xdrs, &ap->oa_flavor))
        return FALSE;
    return xdr_bytes(xdrs, &ap->oa_base, &ap->oa_length, MAX_AUTH_BYTES);
}

/* Encode or decode the DES key blkp. */
bool_t
xdr_des_block(XDR *xdrs, des_block *blkp)
{
    return xdr_opaque(xdrs, (caddr_t)blkp, sizeof(des_block));
}

/* Encode or decode the body of an accepted reply. */
bool_t
xdr_accepted_reply(XDR *xdrs, struct accepted_reply *ar)
{
    if (!xdr_opaque_auth(xdrs, &ar->ar_verf))
        return FALSE;
    if (!xdr_enum(xdrs, (enum_t *)&ar->ar_stat))
        return FALSE;
    switch (ar->ar_stat) {
    case SUCCESS:
        return (*ar->ar_results.proc)(xdrs, ar->ar_results.where);
    case PROG_MISMATCH:
        if (!xdr_u_long(xdrs, &ar->ar_vers.low))
            return FALSE;
        return xdr_u_long(xdrs, &ar->ar_vers.high);
    default:
        return TRUE;
    }
}

/* Encode or decode the body of a rejected reply. */
bool_t
xdr_rejected_reply(XDR *xdrs, struct rejected_reply *rr)
{
    if (!xdr_enum(xdrs, (enum_t *)&rr->rj_stat))
        return FALSE;
    switch (rr->rj_stat) {
    case RPC_MISMATCH:
        if (!xdr_u_long(xdrs, &rr->rj_vers.low))
            return FALSE;
        return xdr_u_long(xdrs, &rr->rj_vers.high);
    case AUTH_ERROR:
        return xdr_enum(xdrs, (enum_t *)&rr->rj_why);
    }
    return FALSE;
}

/* Encode or decode a reply message. */
bool_t
xdr_replymsg(XDR *xdrs, struct rpc_msg *rmsg)
{
    if (!xdr_u_long(xdrs, &rmsg->rm_xid) || !xdr_enum(xdrs, (enum_t *)&rmsg->rm_direction) ||
        rmsg->rm_direction != REPLY)
        return FALSE;
    if (!xdr_enum(xdrs, (enum_t *)&rmsg->rm_reply.rp_stat))
        return FALSE;
    switch (rmsg->rm_reply.rp_stat) {
    case MSG_ACCEPTED:
        return xdr_accepted_reply(xdrs, &rmsg->acpted_rply);
    case MSG_DENIED:
        return xdr_rejected_reply(xdrs, &rmsg->rjcted_rply);
    }
    return FALSE;
}

/* Encode the fixed start of a call message: the transaction ID, the
 * direction, the RPC version, the program and the version. The client
 * calls this once, and adds the procedure and the credentials at each
 * call. */
bool_t
xdr_callhdr(XDR *xdrs, struct rpc_msg *cmsg)
{
    cmsg->rm_direction = CALL;
    cmsg->rm_call.cb_rpcvers = RPC_MSG_VERSION;
    if (xdrs->x_op != XDR_ENCODE)
        return FALSE;
    return xdr_u_long(xdrs, &cmsg->rm_xid) && xdr_enum(xdrs, (enum_t *)&cmsg->rm_direction) &&
           xdr_u_long(xdrs, &cmsg->rm_call.cb_rpcvers) &&
           xdr_u_long(xdrs, &cmsg->rm_call.cb_prog) && xdr_u_long(xdrs, &cmsg->rm_call.cb_vers);
}

/* Encode or decode a call message, without the arguments. When the
 * credentials are decoded and oa_base is null, the data goes in a buffer
 * that the function allocates. */
bool_t
xdr_callmsg(XDR *xdrs, struct rpc_msg *cmsg)
{
    if (!xdr_u_long(xdrs, &cmsg->rm_xid) || !xdr_enum(xdrs, (enum_t *)&cmsg->rm_direction))
        return FALSE;
    if (cmsg->rm_direction != CALL)
        return FALSE;
    if (!xdr_u_long(xdrs, &cmsg->rm_call.cb_rpcvers) || cmsg->rm_call.cb_rpcvers != RPC_MSG_VERSION)
        return FALSE;
    return xdr_u_long(xdrs, &cmsg->rm_call.cb_prog) && xdr_u_long(xdrs, &cmsg->rm_call.cb_vers) &&
           xdr_u_long(xdrs, &cmsg->rm_call.cb_proc) &&
           xdr_opaque_auth(xdrs, &cmsg->rm_call.cb_cred) &&
           xdr_opaque_auth(xdrs, &cmsg->rm_call.cb_verf);
}

/* Set error from the accepted reply ar. */
static void
accepted_error(const struct accepted_reply *ar, struct rpc_err *error)
{
    switch (ar->ar_stat) {
    case SUCCESS:
        error->re_status = RPC_SUCCESS;
        return;
    case PROG_UNAVAIL:
        error->re_status = RPC_PROGUNAVAIL;
        return;
    case PROG_MISMATCH:
        error->re_status = RPC_PROGVERSMISMATCH;
        error->re_vers.low = ar->ar_vers.low;
        error->re_vers.high = ar->ar_vers.high;
        return;
    case PROC_UNAVAIL:
        error->re_status = RPC_PROCUNAVAIL;
        return;
    case GARBAGE_ARGS:
        error->re_status = RPC_CANTDECODEARGS;
        return;
    case SYSTEM_ERR:
        error->re_status = RPC_SYSTEMERROR;
        return;
    }
    error->re_status = RPC_FAILED;
    error->re_lb.s1 = (long)MSG_ACCEPTED;
    error->re_lb.s2 = (long)ar->ar_stat;
}

/* Set error from the reply msg. */
void
_seterr_reply(struct rpc_msg *msg, struct rpc_err *error)
{
    switch (msg->rm_reply.rp_stat) {
    case MSG_ACCEPTED:
        accepted_error(&msg->acpted_rply, error);
        return;
    case MSG_DENIED:
        if (msg->rjcted_rply.rj_stat == AUTH_ERROR) {
            error->re_status = RPC_AUTHERROR;
            error->re_why = msg->rjcted_rply.rj_why;
        } else if (msg->rjcted_rply.rj_stat == RPC_MISMATCH) {
            error->re_status = RPC_VERSMISMATCH;
            error->re_vers.low = msg->rjcted_rply.rj_vers.low;
            error->re_vers.high = msg->rjcted_rply.rj_vers.high;
        } else {
            error->re_status = RPC_FAILED;
            error->re_lb.s1 = (long)MSG_DENIED;
            error->re_lb.s2 = (long)msg->rjcted_rply.rj_stat;
        }
        return;
    }
    error->re_status = RPC_FAILED;
    error->re_lb.s1 = (long)msg->rm_reply.rp_stat;
}

/* Encode or decode a port mapping. */
bool_t
xdr_pmap(XDR *xdrs, struct pmap *regs)
{
    return xdr_u_long(xdrs, &regs->pm_prog) && xdr_u_long(xdrs, &regs->pm_vers) &&
           xdr_u_long(xdrs, &regs->pm_prot) && xdr_u_long(xdrs, &regs->pm_port);
}

/* Encode or decode a list of port mappings. Each entry has a boolean
 * "more" before it. On XDR_FREE the function releases each entry. */
bool_t
xdr_pmaplist(XDR *xdrs, struct pmaplist **rp)
{
    bool_t more;
    if (xdrs->x_op == XDR_FREE) {
        struct pmaplist *p = *rp;
        while (p) {
            struct pmaplist *next = p->pml_next;
            free(p);
            p = next;
        }
        *rp = NULL;
        return TRUE;
    }
    for (;;) {
        more = *rp != NULL;
        if (!xdr_bool(xdrs, &more))
            return FALSE;
        if (!more)
            return TRUE;
        if (!xdr_reference(xdrs, (caddr_t *)rp, sizeof(struct pmaplist), (xdrproc_t)xdr_pmap))
            return FALSE;
        rp = &(*rp)->pml_next;
    }
}
