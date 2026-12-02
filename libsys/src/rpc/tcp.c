/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Remote procedure calls over TCP: the client (clnttcp_create) and the
 * server (svctcp_create and svcfd_create). The messages use the record
 * marking of RFC 1057 (xdrrec_create).
 */
#include <errno.h>
#include <netinet/in.h>
#include <rpc/pmap_clnt.h>
#include <rpc/rpc.h>
#include <stdlib.h>
#include <string.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

u_long _rpc_new_xid(void);
int _rpc_bound_socket(int sock, int type, u_short *port, int *madesock);

#define MCALL_MSG_SIZE 24 /* the size of the call header */

/* The private data of a TCP client. */
struct ct_data {
    int ct_sock;
    bool_t ct_closeit;
    struct timeval ct_wait;
    bool_t ct_waitset; /* the time-out was set with clnt_control */
    struct sockaddr_in ct_addr;
    struct rpc_err ct_error;
    char ct_mcall[MCALL_MSG_SIZE];
    u_int ct_mpos;
    XDR ct_xdrs;
};

/* Read up to len bytes from the server into buf. Wait for the time-out
 * of the client. Return the number of bytes, or -1. */
static int
readtcp(void *handle, void *buf, int len)
{
    struct ct_data *ct = handle;
    fd_set fds;
    int n;
    if (len == 0)
        return 0;
    for (;;) {
        struct timeval tv = ct->ct_wait;
        FD_ZERO(&fds);
        FD_SET(ct->ct_sock, &fds);
        n = select(ct->ct_sock + 1, &fds, NULL, NULL, &tv);
        if (n > 0)
            break;
        if (n == 0) {
            ct->ct_error.re_status = RPC_TIMEDOUT;
            return -1;
        }
        if (errno != EINTR) {
            ct->ct_error.re_status = RPC_CANTRECV;
            ct->ct_error.re_errno = errno;
            return -1;
        }
    }
    n = (int)read(ct->ct_sock, buf, (size_t)len);
    if (n == 0) {
        /* The server closed the connection. */
        ct->ct_error.re_errno = ECONNRESET;
        ct->ct_error.re_status = RPC_CANTRECV;
        return -1;
    }
    if (n < 0) {
        ct->ct_error.re_errno = errno;
        ct->ct_error.re_status = RPC_CANTRECV;
    }
    return n;
}

/* Write len bytes from buf to the server. Return len, or -1. */
static int
writetcp(void *handle, void *buf, int len)
{
    struct ct_data *ct = handle;
    int left = len;
    char *p = buf;
    while (left > 0) {
        int n = (int)write(ct->ct_sock, p, (size_t)left);
        if (n < 0) {
            ct->ct_error.re_errno = errno;
            ct->ct_error.re_status = RPC_CANTSEND;
            return -1;
        }
        p += n;
        left -= n;
    }
    return len;
}

/* Make a call over TCP. */
static enum clnt_stat
clnttcp_call(CLIENT *cl, u_long proc, xdrproc_t xargs, caddr_t argsp, xdrproc_t xresults,
             caddr_t resultsp, struct timeval timeout)
{
    struct ct_data *ct = (struct ct_data *)cl->cl_private;
    XDR *xdrs = &ct->ct_xdrs;
    struct rpc_msg reply_msg;
    u_long xid, rxid;
    int refreshes = 2;
    bool_t shipnow;

    if (!ct->ct_waitset)
        ct->ct_wait = timeout;
    shipnow = !(xresults == NULL && timeout.tv_sec == 0 && timeout.tv_usec == 0);
call_again:
    xdrs->x_op = XDR_ENCODE;
    ct->ct_error.re_status = RPC_SUCCESS;
    xid = _rpc_new_xid();
    {
        XDR x;
        xdrmem_create(&x, ct->ct_mcall, 4, XDR_ENCODE);
        xdr_u_long(&x, &xid);
    }
    if (!XDR_PUTBYTES(xdrs, ct->ct_mcall, ct->ct_mpos) || !XDR_PUTLONG(xdrs, (long *)&proc) ||
        !AUTH_MARSHALL(cl->cl_auth, xdrs) || !(*xargs)(xdrs, argsp)) {
        if (ct->ct_error.re_status == RPC_SUCCESS)
            ct->ct_error.re_status = RPC_CANTENCODEARGS;
        (void)xdrrec_endofrecord(xdrs, TRUE);
        return ct->ct_error.re_status;
    }
    if (!xdrrec_endofrecord(xdrs, shipnow))
        return ct->ct_error.re_status = RPC_CANTSEND;
    /* A batched call (no results and no time-out) does not wait. */
    if (!shipnow)
        return RPC_SUCCESS;
    if (timeout.tv_sec == 0 && timeout.tv_usec == 0)
        return ct->ct_error.re_status = RPC_TIMEDOUT;

    /* Read replies until the reply to this call comes. */
    xdrs->x_op = XDR_DECODE;
    for (;;) {
        memset(&reply_msg, 0, sizeof reply_msg);
        reply_msg.acpted_rply.ar_verf = _null_auth;
        reply_msg.acpted_rply.ar_results.where = NULL;
        reply_msg.acpted_rply.ar_results.proc = (xdrproc_t)xdr_void;
        if (!xdrrec_skiprecord(xdrs))
            return ct->ct_error.re_status;
        if (!xdr_replymsg(xdrs, &reply_msg)) {
            if (ct->ct_error.re_status == RPC_SUCCESS)
                continue;
            return ct->ct_error.re_status;
        }
        rxid = reply_msg.rm_xid;
        if (rxid == xid)
            break;
    }

    _seterr_reply(&reply_msg, &ct->ct_error);
    if (ct->ct_error.re_status == RPC_SUCCESS) {
        if (!AUTH_VALIDATE(cl->cl_auth, &reply_msg.acpted_rply.ar_verf)) {
            ct->ct_error.re_status = RPC_AUTHERROR;
            ct->ct_error.re_why = AUTH_INVALIDRESP;
        } else if (!(*xresults)(xdrs, resultsp)) {
            if (ct->ct_error.re_status == RPC_SUCCESS)
                ct->ct_error.re_status = RPC_CANTDECODERES;
        }
        if (reply_msg.acpted_rply.ar_verf.oa_base) {
            xdrs->x_op = XDR_FREE;
            xdr_opaque_auth(xdrs, &reply_msg.acpted_rply.ar_verf);
        }
    } else if (ct->ct_error.re_status == RPC_AUTHERROR && refreshes-- > 0 &&
               AUTH_REFRESH(cl->cl_auth)) {
        goto call_again;
    }
    return ct->ct_error.re_status;
}

/* Copy the error of the last call. */
static void
clnttcp_geterr(CLIENT *cl, struct rpc_err *errp)
{
    *errp = ((struct ct_data *)cl->cl_private)->ct_error;
}

/* Release the memory of the decoded results. */
static bool_t
clnttcp_freeres(CLIENT *cl, xdrproc_t xres, caddr_t resp)
{
    XDR *xdrs = &((struct ct_data *)cl->cl_private)->ct_xdrs;
    xdrs->x_op = XDR_FREE;
    return (*xres)(xdrs, resp);
}

/* There is nothing to abort. */
static void
clnttcp_abort(CLIENT *cl)
{
    (void)cl;
}

/* Get or set the time-out, the address or the socket. */
static bool_t
clnttcp_control(CLIENT *cl, u_int request, void *info)
{
    struct ct_data *ct = (struct ct_data *)cl->cl_private;
    switch (request) {
    case CLSET_TIMEOUT:
        ct->ct_wait = *(struct timeval *)info;
        ct->ct_waitset = TRUE;
        return TRUE;
    case CLGET_TIMEOUT:
        *(struct timeval *)info = ct->ct_wait;
        return TRUE;
    case CLGET_SERVER_ADDR:
        *(struct sockaddr_in *)info = ct->ct_addr;
        return TRUE;
    case CLGET_SOCKET:
        *(int *)info = ct->ct_sock;
        return TRUE;
    }
    return FALSE;
}

/* Close the socket if the client opened it, and release the client. */
static void
clnttcp_destroy(CLIENT *cl)
{
    struct ct_data *ct = (struct ct_data *)cl->cl_private;
    if (ct->ct_closeit)
        close(ct->ct_sock);
    XDR_DESTROY(&ct->ct_xdrs);
    free(ct);
    free(cl);
}

static const struct clnt_ops clnttcp_ops = {clnttcp_call,    clnttcp_abort,   clnttcp_geterr,
                                            clnttcp_freeres, clnttcp_destroy, clnttcp_control};

/* Make a TCP client for the program prog and the version vers at the
 * address raddr. If the port of raddr is 0, ask the port mapper. If
 * *sockp is RPC_ANYSOCK, connect a new socket and put it in *sockp.
 * sendsz and recvsz are the buffer sizes (0 for the default). Return
 * NULL and set rpc_createerr on failure. */
CLIENT *
clnttcp_create(struct sockaddr_in *raddr, u_long prog, u_long vers, int *sockp, u_int sendsz,
               u_int recvsz)
{
    CLIENT *cl = calloc(1, sizeof(CLIENT));
    struct ct_data *ct = calloc(1, sizeof(struct ct_data));
    struct rpc_msg call;
    XDR xdrs;
    if (!cl || !ct) {
        rpc_createerr.cf_stat = RPC_SYSTEMERROR;
        rpc_createerr.cf_error.re_errno = ENOMEM;
        goto fail;
    }
    if (raddr->sin_port == 0) {
        u_short port = pmap_getport(raddr, prog, vers, IPPROTO_TCP);
        if (port == 0)
            goto fail;
        raddr->sin_port = htons(port);
    }
    if (*sockp < 0) {
        *sockp = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (*sockp < 0 ||
            connect(*sockp, (struct sockaddr *)raddr, sizeof(struct sockaddr_in)) < 0) {
            rpc_createerr.cf_stat = RPC_SYSTEMERROR;
            rpc_createerr.cf_error.re_errno = errno;
            if (*sockp >= 0)
                close(*sockp);
            goto fail;
        }
        ct->ct_closeit = TRUE;
    }
    ct->ct_sock = *sockp;
    ct->ct_wait.tv_usec = 0;
    ct->ct_addr = *raddr;
    memset(&call, 0, sizeof call);
    call.rm_xid = _rpc_new_xid();
    call.rm_call.cb_prog = prog;
    call.rm_call.cb_vers = vers;
    xdrmem_create(&xdrs, ct->ct_mcall, MCALL_MSG_SIZE, XDR_ENCODE);
    if (!xdr_callhdr(&xdrs, &call)) {
        if (ct->ct_closeit)
            close(*sockp);
        goto fail;
    }
    ct->ct_mpos = XDR_GETPOS(&xdrs);
    xdrrec_create(&ct->ct_xdrs, sendsz, recvsz, ct, readtcp, writetcp);
    cl->cl_ops = &clnttcp_ops;
    cl->cl_private = (caddr_t)ct;
    cl->cl_auth = authnone_create();
    return cl;
fail:
    free(ct);
    free(cl);
    return NULL;
}

/* The private data of a TCP connection of a server. */
struct cf_conn {
    enum xprt_stat strm_stat;
    u_long x_id;
    XDR xdrs;
    char verf_body[MAX_AUTH_BYTES];
};

/* The private data of a listening TCP server. */
struct tcp_rendezvous {
    u_int sendsize;
    u_int recvsize;
};

/* Read from the connection of xprt. Wait at most 35 seconds. Mark the
 * connection dead on an error or at the end of the file. */
static int
readconn(void *handle, void *buf, int len)
{
    SVCXPRT *xprt = handle;
    int sock = xprt->xp_sock;
    int n;
    for (;;) {
        fd_set fds;
        struct timeval tv = {35, 0};
        FD_ZERO(&fds);
        FD_SET(sock, &fds);
        n = select(sock + 1, &fds, NULL, NULL, &tv);
        if (n > 0)
            break;
        if (n == 0 || errno != EINTR)
            goto dead;
    }
    n = (int)read(sock, buf, (size_t)len);
    if (n > 0)
        return n;
dead:
    ((struct cf_conn *)xprt->xp_p1)->strm_stat = XPRT_DIED;
    return -1;
}

/* Write to the connection of xprt. Mark the connection dead on an
 * error. */
static int
writeconn(void *handle, void *buf, int len)
{
    SVCXPRT *xprt = handle;
    int left = len;
    char *p = buf;
    while (left > 0) {
        int n = (int)write(xprt->xp_sock, p, (size_t)left);
        if (n < 0) {
            ((struct cf_conn *)xprt->xp_p1)->strm_stat = XPRT_DIED;
            return -1;
        }
        p += n;
        left -= n;
    }
    return len;
}

/* Receive a request on a connection. */
static bool_t
svctcp_recv(SVCXPRT *xprt, struct rpc_msg *msg)
{
    struct cf_conn *cd = (struct cf_conn *)xprt->xp_p1;
    XDR *xdrs = &cd->xdrs;
    xdrs->x_op = XDR_DECODE;
    (void)xdrrec_skiprecord(xdrs);
    if (xdr_callmsg(xdrs, msg)) {
        cd->x_id = msg->rm_xid;
        return TRUE;
    }
    return FALSE;
}

/* Return the status of a connection. */
static enum xprt_stat
svctcp_stat(SVCXPRT *xprt)
{
    struct cf_conn *cd = (struct cf_conn *)xprt->xp_p1;
    if (cd->strm_stat == XPRT_DIED)
        return XPRT_DIED;
    if (!xdrrec_eof(&cd->xdrs))
        return XPRT_MOREREQS;
    return XPRT_IDLE;
}

/* Decode the arguments of the request. */
static bool_t
svctcp_getargs(SVCXPRT *xprt, xdrproc_t xdr_args, caddr_t args)
{
    return (*xdr_args)(&((struct cf_conn *)xprt->xp_p1)->xdrs, args);
}

/* Release the memory of the decoded arguments. */
static bool_t
svctcp_freeargs(SVCXPRT *xprt, xdrproc_t xdr_args, caddr_t args)
{
    XDR *xdrs = &((struct cf_conn *)xprt->xp_p1)->xdrs;
    xdrs->x_op = XDR_FREE;
    return (*xdr_args)(xdrs, args);
}

/* Send a reply on a connection. */
static bool_t
svctcp_reply(SVCXPRT *xprt, struct rpc_msg *msg)
{
    struct cf_conn *cd = (struct cf_conn *)xprt->xp_p1;
    XDR *xdrs = &cd->xdrs;
    bool_t ok;
    xdrs->x_op = XDR_ENCODE;
    msg->rm_xid = cd->x_id;
    ok = xdr_replymsg(xdrs, msg);
    (void)xdrrec_endofrecord(xdrs, TRUE);
    return ok;
}

/* Close a connection and release it. */
static void
svctcp_destroy(SVCXPRT *xprt)
{
    struct cf_conn *cd = (struct cf_conn *)xprt->xp_p1;
    xprt_unregister(xprt);
    close(xprt->xp_sock);
    if (xprt->xp_port == 0) {
        /* A connection, not a listening socket. */
        XDR_DESTROY(&cd->xdrs);
    }
    free(xprt->xp_p1);
    free(xprt);
}

static const struct xp_ops svctcp_ops = {svctcp_recv,  svctcp_stat,     svctcp_getargs,
                                         svctcp_reply, svctcp_freeargs, svctcp_destroy};

/* Make a server transport for the connection fd. */
static SVCXPRT *
makefd_xprt(int fd, u_int sendsize, u_int recvsize)
{
    SVCXPRT *xprt = calloc(1, sizeof(SVCXPRT));
    struct cf_conn *cd = calloc(1, sizeof(struct cf_conn));
    if (!xprt || !cd) {
        free(xprt);
        free(cd);
        return NULL;
    }
    cd->strm_stat = XPRT_IDLE;
    xdrrec_create(&cd->xdrs, sendsize, recvsize, xprt, readconn, writeconn);
    xprt->xp_p1 = (caddr_t)cd;
    xprt->xp_verf.oa_base = cd->verf_body;
    xprt->xp_addrlen = 0;
    xprt->xp_ops = &svctcp_ops;
    xprt->xp_port = 0;
    xprt->xp_sock = fd;
    xprt_register(xprt);
    return xprt;
}

/* Accept a connection on a listening socket, and make a transport for
 * it. Return FALSE: the listening socket has no request. */
static bool_t
rendezvous_request(SVCXPRT *xprt, struct rpc_msg *msg)
{
    struct tcp_rendezvous *r = (struct tcp_rendezvous *)xprt->xp_p1;
    struct sockaddr_in addr;
    socklen_t len;
    int sock;
    (void)msg;
    do {
        len = sizeof addr;
        sock = accept(xprt->xp_sock, (struct sockaddr *)&addr, &len);
    } while (sock < 0 && errno == EINTR);
    if (sock < 0)
        return FALSE;
    xprt = makefd_xprt(sock, r->sendsize, r->recvsize);
    if (xprt) {
        xprt->xp_raddr = addr;
        xprt->xp_addrlen = (int)len;
    } else {
        close(sock);
    }
    return FALSE;
}

/* A listening socket is always idle. */
static enum xprt_stat
rendezvous_stat(SVCXPRT *xprt)
{
    (void)xprt;
    return XPRT_IDLE;
}

/* A listening socket has no arguments. */
static bool_t
rendezvous_noargs(SVCXPRT *xprt, xdrproc_t proc, caddr_t args)
{
    (void)xprt;
    (void)proc;
    (void)args;
    return FALSE;
}

/* A listening socket sends no replies. */
static bool_t
rendezvous_noreply(SVCXPRT *xprt, struct rpc_msg *msg)
{
    (void)xprt;
    (void)msg;
    return FALSE;
}

static const struct xp_ops rendezvous_ops = {rendezvous_request, rendezvous_stat,
                                             rendezvous_noargs,  rendezvous_noreply,
                                             rendezvous_noargs,  svctcp_destroy};

/* Make a TCP server that listens on the socket sock (or on a new socket
 * if sock is RPC_ANYSOCK). Each connection gets its own transport with
 * buffers of sendsz and recvsz bytes. Return NULL on failure. */
SVCXPRT *
svctcp_create(int sock, u_int sendsz, u_int recvsz)
{
    SVCXPRT *xprt;
    struct tcp_rendezvous *r;
    u_short port;
    int madesock;
    sock = _rpc_bound_socket(sock, SOCK_STREAM, &port, &madesock);
    if (sock < 0)
        return NULL;
    if (listen(sock, 2) < 0)
        goto fail;
    xprt = calloc(1, sizeof(SVCXPRT));
    r = calloc(1, sizeof(struct tcp_rendezvous));
    if (!xprt || !r) {
        free(xprt);
        free(r);
        goto fail;
    }
    r->sendsize = sendsz;
    r->recvsize = recvsz;
    xprt->xp_p1 = (caddr_t)r;
    xprt->xp_verf = _null_auth;
    xprt->xp_ops = &rendezvous_ops;
    xprt->xp_port = port;
    xprt->xp_sock = sock;
    xprt_register(xprt);
    return xprt;
fail:
    if (madesock)
        close(sock);
    return NULL;
}

/* Make a server transport for the connected socket fd. */
SVCXPRT *
svcfd_create(int fd, u_int sendsz, u_int recvsz)
{
    return makefd_xprt(fd, sendsz, recvsz);
}
