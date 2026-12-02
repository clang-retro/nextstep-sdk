/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Remote procedure calls over UDP: the client (clntudp_create) and the
 * server (svcudp_create). The client sends the call again after each
 * retry interval until a reply comes or the total time-out ends.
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

/* Make a new transaction ID. */
u_long
_rpc_new_xid(void)
{
    static u_long xid;
    struct timeval now;
    if (xid == 0) {
        gettimeofday(&now, NULL);
        xid = (u_long)getpid() ^ (u_long)now.tv_sec ^ (u_long)now.tv_usec;
    }
    return ++xid;
}

/* The private data of a UDP client. */
struct cu_data {
    int cu_sock;
    bool_t cu_closeit;
    struct sockaddr_in cu_raddr;
    struct timeval cu_wait;  /* the retry interval */
    struct timeval cu_total; /* the total time-out, or -1 */
    struct rpc_err cu_error;
    XDR cu_outxdrs;
    u_int cu_xdrpos; /* the size of the call header */
    u_int cu_sendsz;
    char *cu_outbuf;
    u_int cu_recvsz;
    char cu_inbuf[1];
};

/* Return the milliseconds in tv. */
static long
tv_ms(const struct timeval *tv)
{
    return tv->tv_sec * 1000L + tv->tv_usec / 1000;
}

/* Make a call over UDP. */
static enum clnt_stat
clntudp_call(CLIENT *cl, u_long proc, xdrproc_t xargs, caddr_t argsp, xdrproc_t xresults,
             caddr_t resultsp, struct timeval utimeout)
{
    struct cu_data *cu = (struct cu_data *)cl->cl_private;
    XDR *xdrs = &cu->cu_outxdrs;
    XDR reply_xdrs;
    struct rpc_msg reply_msg;
    long total_ms, waited = 0;
    int outlen, inlen, refreshes = 2;
    u_long xid;

    total_ms = cu->cu_total.tv_sec == -1 ? tv_ms(&utimeout) : tv_ms(&cu->cu_total);
call_again:
    xdrs->x_op = XDR_ENCODE;
    XDR_SETPOS(xdrs, cu->cu_xdrpos);
    /* A new transaction ID for each call. */
    xid = _rpc_new_xid();
    {
        XDR x;
        xdrmem_create(&x, cu->cu_outbuf, 4, XDR_ENCODE);
        xdr_u_long(&x, &xid);
    }
    if (!XDR_PUTLONG(xdrs, (long *)&proc) || !AUTH_MARSHALL(cl->cl_auth, xdrs) ||
        !(*xargs)(xdrs, argsp))
        return cu->cu_error.re_status = RPC_CANTENCODEARGS;
    outlen = (int)XDR_GETPOS(xdrs);

send_again:
    if (sendto(cu->cu_sock, cu->cu_outbuf, (size_t)outlen, 0, (struct sockaddr *)&cu->cu_raddr,
               sizeof cu->cu_raddr) != outlen) {
        cu->cu_error.re_errno = errno;
        return cu->cu_error.re_status = RPC_CANTSEND;
    }
    /* A time-out of zero sends the call and does not wait. */
    if (total_ms == 0)
        return cu->cu_error.re_status = RPC_TIMEDOUT;

    for (;;) {
        fd_set readfds;
        struct timeval tv = cu->cu_wait;
        int n;
        FD_ZERO(&readfds);
        FD_SET(cu->cu_sock, &readfds);
        n = select(cu->cu_sock + 1, &readfds, NULL, NULL, &tv);
        if (n == 0) {
            waited += tv_ms(&cu->cu_wait);
            if (waited >= total_ms)
                return cu->cu_error.re_status = RPC_TIMEDOUT;
            goto send_again;
        }
        if (n < 0) {
            if (errno == EINTR)
                continue;
            cu->cu_error.re_errno = errno;
            return cu->cu_error.re_status = RPC_CANTRECV;
        }
        do {
            inlen = (int)recvfrom(cu->cu_sock, cu->cu_inbuf, cu->cu_recvsz, 0, NULL, NULL);
        } while (inlen < 0 && errno == EINTR);
        if (inlen < 0) {
            if (errno == EWOULDBLOCK)
                continue;
            cu->cu_error.re_errno = errno;
            return cu->cu_error.re_status = RPC_CANTRECV;
        }
        /* Ignore a reply to an earlier call. */
        if (inlen >= 4 && memcmp(cu->cu_inbuf, cu->cu_outbuf, 4) == 0)
            break;
    }

    memset(&reply_msg, 0, sizeof reply_msg);
    xdrmem_create(&reply_xdrs, cu->cu_inbuf, (u_int)inlen, XDR_DECODE);
    reply_msg.acpted_rply.ar_verf = _null_auth;
    reply_msg.acpted_rply.ar_results.where = resultsp;
    reply_msg.acpted_rply.ar_results.proc = xresults;
    if (xdr_replymsg(&reply_xdrs, &reply_msg)) {
        _seterr_reply(&reply_msg, &cu->cu_error);
        if (cu->cu_error.re_status == RPC_SUCCESS) {
            if (!AUTH_VALIDATE(cl->cl_auth, &reply_msg.acpted_rply.ar_verf)) {
                cu->cu_error.re_status = RPC_AUTHERROR;
                cu->cu_error.re_why = AUTH_INVALIDRESP;
            }
            if (reply_msg.acpted_rply.ar_verf.oa_base) {
                reply_xdrs.x_op = XDR_FREE;
                xdr_opaque_auth(&reply_xdrs, &reply_msg.acpted_rply.ar_verf);
            }
        } else if (cu->cu_error.re_status == RPC_AUTHERROR && refreshes-- > 0 &&
                   AUTH_REFRESH(cl->cl_auth)) {
            goto call_again;
        }
    } else {
        cu->cu_error.re_status = RPC_CANTDECODERES;
    }
    return cu->cu_error.re_status;
}

/* Copy the error of the last call. */
static void
clntudp_geterr(CLIENT *cl, struct rpc_err *errp)
{
    *errp = ((struct cu_data *)cl->cl_private)->cu_error;
}

/* Release the memory of the decoded results. */
static bool_t
clntudp_freeres(CLIENT *cl, xdrproc_t xres, caddr_t resp)
{
    XDR *xdrs = &((struct cu_data *)cl->cl_private)->cu_outxdrs;
    xdrs->x_op = XDR_FREE;
    return (*xres)(xdrs, resp);
}

/* There is nothing to abort. */
static void
clntudp_abort(CLIENT *cl)
{
    (void)cl;
}

/* Get or set the time-outs, the address or the socket. */
static bool_t
clntudp_control(CLIENT *cl, u_int request, void *info)
{
    struct cu_data *cu = (struct cu_data *)cl->cl_private;
    switch (request) {
    case CLSET_TIMEOUT:
        cu->cu_total = *(struct timeval *)info;
        return TRUE;
    case CLGET_TIMEOUT:
        *(struct timeval *)info = cu->cu_total;
        return TRUE;
    case CLSET_RETRY_TIMEOUT:
        cu->cu_wait = *(struct timeval *)info;
        return TRUE;
    case CLGET_RETRY_TIMEOUT:
        *(struct timeval *)info = cu->cu_wait;
        return TRUE;
    case CLGET_SERVER_ADDR:
        *(struct sockaddr_in *)info = cu->cu_raddr;
        return TRUE;
    case CLGET_SOCKET:
        *(int *)info = cu->cu_sock;
        return TRUE;
    }
    return FALSE;
}

/* Close the socket if the client opened it, and release the client. */
static void
clntudp_destroy(CLIENT *cl)
{
    struct cu_data *cu = (struct cu_data *)cl->cl_private;
    if (cu->cu_closeit)
        close(cu->cu_sock);
    XDR_DESTROY(&cu->cu_outxdrs);
    free(cu);
    free(cl);
}

static const struct clnt_ops clntudp_ops = {clntudp_call,    clntudp_abort,   clntudp_geterr,
                                            clntudp_freeres, clntudp_destroy, clntudp_control};

/* Make a UDP client for the program prog and the version vers at the
 * address raddr. If the port of raddr is 0, ask the port mapper. If
 * *sockp is RPC_ANYSOCK, open a socket and put it in *sockp. wait is the
 * retry interval. sendsz and recvsz are the buffer sizes. Return NULL
 * and set rpc_createerr on failure. */
CLIENT *
clntudp_bufcreate(struct sockaddr_in *raddr, u_long prog, u_long vers, struct timeval wait,
                  int *sockp, u_int sendsz, u_int recvsz)
{
    CLIENT *cl = calloc(1, sizeof(CLIENT));
    struct cu_data *cu;
    struct rpc_msg call;
    sendsz = (sendsz + 3) & ~3U;
    recvsz = (recvsz + 3) & ~3U;
    cu = calloc(1, sizeof(struct cu_data) + sendsz + recvsz);
    if (!cl || !cu) {
        rpc_createerr.cf_stat = RPC_SYSTEMERROR;
        rpc_createerr.cf_error.re_errno = ENOMEM;
        goto fail;
    }
    cu->cu_outbuf = &cu->cu_inbuf[recvsz];
    if (raddr->sin_port == 0) {
        u_short port = pmap_getport(raddr, prog, vers, IPPROTO_UDP);
        if (port == 0)
            goto fail;
        raddr->sin_port = htons(port);
    }
    cl->cl_ops = &clntudp_ops;
    cl->cl_private = (caddr_t)cu;
    cu->cu_raddr = *raddr;
    cu->cu_wait = wait;
    cu->cu_total.tv_sec = -1;
    cu->cu_total.tv_usec = -1;
    cu->cu_sendsz = sendsz;
    cu->cu_recvsz = recvsz;
    memset(&call, 0, sizeof call);
    call.rm_xid = _rpc_new_xid();
    call.rm_call.cb_prog = prog;
    call.rm_call.cb_vers = vers;
    xdrmem_create(&cu->cu_outxdrs, cu->cu_outbuf, sendsz, XDR_ENCODE);
    if (!xdr_callhdr(&cu->cu_outxdrs, &call))
        goto fail;
    cu->cu_xdrpos = XDR_GETPOS(&cu->cu_outxdrs);
    if (*sockp < 0) {
        *sockp = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
        if (*sockp < 0) {
            rpc_createerr.cf_stat = RPC_SYSTEMERROR;
            rpc_createerr.cf_error.re_errno = errno;
            goto fail;
        }
        cu->cu_closeit = TRUE;
    }
    cu->cu_sock = *sockp;
    cl->cl_auth = authnone_create();
    return cl;
fail:
    free(cu);
    free(cl);
    return NULL;
}

/* Make a UDP client with buffers of UDPMSGSIZE bytes. */
CLIENT *
clntudp_create(struct sockaddr_in *raddr, u_long prog, u_long vers, struct timeval wait, int *sockp)
{
    return clntudp_bufcreate(raddr, prog, vers, wait, sockp, UDPMSGSIZE, UDPMSGSIZE);
}

/* The private data of a UDP server. */
struct su_data {
    u_int su_iosz;
    u_long su_xid;
    XDR su_xdrs;
    char su_verfbody[MAX_AUTH_BYTES];
    char su_buf[1];
};

/* Receive a request. */
static bool_t
svcudp_recv(SVCXPRT *xprt, struct rpc_msg *msg)
{
    struct su_data *su = (struct su_data *)xprt->xp_p2;
    XDR *xdrs = &su->su_xdrs;
    socklen_t len;
    int n;
    do {
        len = sizeof(struct sockaddr_in);
        n = (int)recvfrom(xprt->xp_sock, su->su_buf, su->su_iosz, 0,
                          (struct sockaddr *)&xprt->xp_raddr, &len);
    } while (n < 0 && errno == EINTR);
    if (n < 4 * (int)sizeof(u_long))
        return FALSE;
    xprt->xp_addrlen = (int)len;
    xdrs->x_op = XDR_DECODE;
    XDR_SETPOS(xdrs, 0);
    if (!xdr_callmsg(xdrs, msg))
        return FALSE;
    su->su_xid = msg->rm_xid;
    return TRUE;
}

/* Send a reply to the caller of the last request. */
static bool_t
svcudp_reply(SVCXPRT *xprt, struct rpc_msg *msg)
{
    struct su_data *su = (struct su_data *)xprt->xp_p2;
    XDR *xdrs = &su->su_xdrs;
    int len;
    xdrs->x_op = XDR_ENCODE;
    XDR_SETPOS(xdrs, 0);
    msg->rm_xid = su->su_xid;
    if (!xdr_replymsg(xdrs, msg))
        return FALSE;
    len = (int)XDR_GETPOS(xdrs);
    return sendto(xprt->xp_sock, su->su_buf, (size_t)len, 0, (struct sockaddr *)&xprt->xp_raddr,
                  (socklen_t)xprt->xp_addrlen) == len;
}

/* A UDP server has one request in each message. */
static enum xprt_stat
svcudp_stat(SVCXPRT *xprt)
{
    (void)xprt;
    return XPRT_IDLE;
}

/* Decode the arguments of the request. */
static bool_t
svcudp_getargs(SVCXPRT *xprt, xdrproc_t xdr_args, caddr_t args)
{
    return (*xdr_args)(&((struct su_data *)xprt->xp_p2)->su_xdrs, args);
}

/* Release the memory of the decoded arguments. */
static bool_t
svcudp_freeargs(SVCXPRT *xprt, xdrproc_t xdr_args, caddr_t args)
{
    XDR *xdrs = &((struct su_data *)xprt->xp_p2)->su_xdrs;
    xdrs->x_op = XDR_FREE;
    return (*xdr_args)(xdrs, args);
}

/* Close the socket and release the server. */
static void
svcudp_destroy(SVCXPRT *xprt)
{
    xprt_unregister(xprt);
    close(xprt->xp_sock);
    free(xprt->xp_p2);
    free(xprt);
}

static const struct xp_ops svcudp_ops = {svcudp_recv,  svcudp_stat,     svcudp_getargs,
                                         svcudp_reply, svcudp_freeargs, svcudp_destroy};

/* Open a socket of type type if sock is RPC_ANYSOCK, and bind it to a
 * port. Put the port in *port and whether the socket is new in
 * *madesock. Return the socket, or -1. */
int
_rpc_bound_socket(int sock, int type, u_short *port, int *madesock)
{
    struct sockaddr_in addr;
    socklen_t len = sizeof addr;
    *madesock = 0;
    if (sock == RPC_ANYSOCK) {
        sock = socket(AF_INET, type, type == SOCK_DGRAM ? IPPROTO_UDP : IPPROTO_TCP);
        if (sock < 0)
            return -1;
        *madesock = 1;
    }
    memset(&addr, 0, sizeof addr);
    addr.sin_family = AF_INET;
    (void)bind(sock, (struct sockaddr *)&addr, sizeof addr);
    if (getsockname(sock, (struct sockaddr *)&addr, &len) < 0) {
        if (*madesock)
            close(sock);
        return -1;
    }
    *port = ntohs(addr.sin_port);
    return sock;
}

/* Make a UDP server on the socket sock (or on a new socket if sock is
 * RPC_ANYSOCK). sendsz and recvsz are the buffer sizes; the larger one
 * is used. Return NULL on failure. */
SVCXPRT *
svcudp_bufcreate(int sock, u_int sendsz, u_int recvsz)
{
    SVCXPRT *xprt;
    struct su_data *su;
    u_short port;
    int madesock;
    u_int size = ((sendsz > recvsz ? sendsz : recvsz) + 3) & ~3U;
    sock = _rpc_bound_socket(sock, SOCK_DGRAM, &port, &madesock);
    if (sock < 0)
        return NULL;
    xprt = calloc(1, sizeof(SVCXPRT));
    su = calloc(1, sizeof(struct su_data) + size);
    if (!xprt || !su) {
        free(xprt);
        free(su);
        if (madesock)
            close(sock);
        return NULL;
    }
    su->su_iosz = size;
    xdrmem_create(&su->su_xdrs, su->su_buf, size, XDR_DECODE);
    xprt->xp_p2 = (caddr_t)su;
    xprt->xp_verf.oa_base = su->su_verfbody;
    xprt->xp_ops = &svcudp_ops;
    xprt->xp_port = port;
    xprt->xp_sock = sock;
    xprt_register(xprt);
    return xprt;
}

/* Make a UDP server with buffers of UDPMSGSIZE bytes. */
SVCXPRT *
svcudp_create(int sock)
{
    return svcudp_bufcreate(sock, UDPMSGSIZE, UDPMSGSIZE);
}
