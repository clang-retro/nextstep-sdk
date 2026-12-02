/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The raw transports: a client and a server in the same process. They
 * use one shared buffer. A call encodes the request in the buffer, the
 * server decodes it and encodes the reply in the same buffer, and the
 * client decodes the reply. Use them to measure or to test a service.
 */
#include <rpc/rpc.h>
#include <stdlib.h>
#include <string.h>

void _svc_getreq_xprt(SVCXPRT *xprt);

#define RAW_SIZE UDPMSGSIZE

/* The data that the client and the server share. */
static struct raw_shared {
    char buf[RAW_SIZE];
    SVCXPRT server;
    XDR server_xdrs;
    int server_made;
    CLIENT client;
    XDR client_xdrs;
    char header[MAX_AUTH_BYTES];
    u_int header_len;
} *raw;

/* Allocate the shared data. Return 0, or -1 if there is no memory. */
static int
raw_alloc(void)
{
    if (!raw)
        raw = calloc(1, sizeof *raw);
    return raw ? 0 : -1;
}

/* Receive a request from the shared buffer. */
static bool_t
svcraw_recv(SVCXPRT *xprt, struct rpc_msg *msg)
{
    XDR *xdrs = &raw->server_xdrs;
    (void)xprt;
    xdrs->x_op = XDR_DECODE;
    XDR_SETPOS(xdrs, 0);
    return xdr_callmsg(xdrs, msg);
}

/* The raw server has no more requests after each one. */
static enum xprt_stat
svcraw_stat(SVCXPRT *xprt)
{
    (void)xprt;
    return XPRT_IDLE;
}

/* Decode the arguments of the request. */
static bool_t
svcraw_getargs(SVCXPRT *xprt, xdrproc_t xdr_args, caddr_t args)
{
    (void)xprt;
    return (*xdr_args)(&raw->server_xdrs, args);
}

/* Encode the reply in the shared buffer. */
static bool_t
svcraw_reply(SVCXPRT *xprt, struct rpc_msg *msg)
{
    XDR *xdrs = &raw->server_xdrs;
    (void)xprt;
    xdrs->x_op = XDR_ENCODE;
    XDR_SETPOS(xdrs, 0);
    return xdr_replymsg(xdrs, msg);
}

/* Release the memory that the decoded arguments use. */
static bool_t
svcraw_freeargs(SVCXPRT *xprt, xdrproc_t xdr_args, caddr_t args)
{
    XDR *xdrs = &raw->server_xdrs;
    (void)xprt;
    xdrs->x_op = XDR_FREE;
    return (*xdr_args)(xdrs, args);
}

/* The raw server is static. Do nothing. */
static void
svcraw_destroy(SVCXPRT *xprt)
{
    (void)xprt;
}

static const struct xp_ops svcraw_ops = {svcraw_recv,  svcraw_stat,     svcraw_getargs,
                                         svcraw_reply, svcraw_freeargs, svcraw_destroy};

/* Return the raw server transport. Register services on it with
 * protocol 0. */
SVCXPRT *
svcraw_create(void)
{
    if (raw_alloc() < 0)
        return NULL;
    raw->server.xp_sock = -1;
    raw->server.xp_port = 0;
    raw->server.xp_ops = &svcraw_ops;
    raw->server.xp_verf = _null_auth;
    xdrmem_create(&raw->server_xdrs, raw->buf, RAW_SIZE, XDR_DECODE);
    raw->server_made = 1;
    return &raw->server;
}

/* Make a call through the shared buffer. */
static enum clnt_stat
clntraw_call(CLIENT *cl, u_long proc, xdrproc_t xargs, caddr_t argsp, xdrproc_t xresults,
             caddr_t resultsp, struct timeval timeout)
{
    XDR *xdrs = &raw->client_xdrs;
    struct rpc_msg msg;
    struct rpc_err error;
    int refreshes = 2;
    (void)timeout;
again:
    /* Encode the call. */
    xdrs->x_op = XDR_ENCODE;
    XDR_SETPOS(xdrs, 0);
    ((u_long *)(void *)raw->header)[0]++;
    if (!XDR_PUTBYTES(xdrs, raw->header, raw->header_len) || !XDR_PUTLONG(xdrs, (long *)&proc) ||
        !AUTH_MARSHALL(cl->cl_auth, xdrs) || !(*xargs)(xdrs, argsp))
        return RPC_CANTENCODEARGS;

    /* The server does the request in this process. */
    if (!raw->server_made)
        return RPC_PROGUNAVAIL;
    _svc_getreq_xprt(&raw->server);

    /* Decode the reply. */
    memset(&msg, 0, sizeof msg);
    xdrs->x_op = XDR_DECODE;
    XDR_SETPOS(xdrs, 0);
    msg.acpted_rply.ar_verf = _null_auth;
    msg.acpted_rply.ar_results.where = resultsp;
    msg.acpted_rply.ar_results.proc = xresults;
    if (!xdr_replymsg(xdrs, &msg))
        return RPC_CANTDECODERES;
    _seterr_reply(&msg, &error);
    if (error.re_status == RPC_SUCCESS) {
        if (!AUTH_VALIDATE(cl->cl_auth, &msg.acpted_rply.ar_verf))
            error.re_status = RPC_AUTHERROR;
        if (msg.acpted_rply.ar_verf.oa_base) {
            xdrs->x_op = XDR_FREE;
            xdr_opaque_auth(xdrs, &msg.acpted_rply.ar_verf);
        }
    } else if (error.re_status == RPC_AUTHERROR && refreshes-- > 0 && AUTH_REFRESH(cl->cl_auth)) {
        goto again;
    }
    return error.re_status;
}

/* The raw client has nothing to abort. */
static void
clntraw_abort(CLIENT *cl)
{
    (void)cl;
}

/* The raw client keeps no error. */
static void
clntraw_geterr(CLIENT *cl, struct rpc_err *err)
{
    (void)cl;
    memset(err, 0, sizeof *err);
}

/* Release the memory of the decoded results. */
static bool_t
clntraw_freeres(CLIENT *cl, xdrproc_t xres, caddr_t resp)
{
    XDR *xdrs = &raw->client_xdrs;
    (void)cl;
    xdrs->x_op = XDR_FREE;
    return (*xres)(xdrs, resp);
}

/* The raw client is static. Do nothing. */
static void
clntraw_destroy(CLIENT *cl)
{
    (void)cl;
}

/* The raw client has no controls. */
static bool_t
clntraw_control(CLIENT *cl, u_int request, void *info)
{
    (void)cl;
    (void)request;
    (void)info;
    return FALSE;
}

static const struct clnt_ops clntraw_ops = {clntraw_call,    clntraw_abort,   clntraw_geterr,
                                            clntraw_freeres, clntraw_destroy, clntraw_control};

/* Return a client for the program prog and the version vers on the raw
 * server in this process. Return NULL if there is no memory. */
CLIENT *
clntraw_create(u_long prog, u_long vers)
{
    struct rpc_msg call;
    XDR xdrs;
    if (raw_alloc() < 0)
        return NULL;
    memset(&call, 0, sizeof call);
    call.rm_xid = 0;
    call.rm_call.cb_prog = prog;
    call.rm_call.cb_vers = vers;
    xdrmem_create(&xdrs, raw->header, sizeof raw->header, XDR_ENCODE);
    if (!xdr_callhdr(&xdrs, &call))
        return NULL;
    raw->header_len = XDR_GETPOS(&xdrs);
    xdrmem_create(&raw->client_xdrs, raw->buf, RAW_SIZE, XDR_ENCODE);
    raw->client.cl_ops = &clntraw_ops;
    raw->client.cl_auth = authnone_create();
    return &raw->client;
}
