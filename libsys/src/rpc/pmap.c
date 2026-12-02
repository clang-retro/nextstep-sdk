/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The client of the port mapper (program 100000, version 2, port 111):
 * pmap_set, pmap_unset, pmap_getport, pmap_getmaps, pmap_rmtcall and
 * clnt_broadcast.
 */
#include <errno.h>
#include <netinet/in.h>
#include <rpc/pmap_clnt.h>
#include <rpc/pmap_rmt.h>
#include <rpc/rpc.h>
#include <string.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

u_long _rpc_new_xid(void);

static const struct timeval pmap_retry = {5, 0};
static const struct timeval pmap_total = {60, 0};

/* Set *addr to the port mapper of the local host. */
static void
local_pmap(struct sockaddr_in *addr)
{
    memset(addr, 0, sizeof *addr);
    addr->sin_family = AF_INET;
    addr->sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    addr->sin_port = htons(PMAPPORT);
}

/* Call the procedure proc of the local port mapper with the mapping
 * map. Return the boolean result, or FALSE on failure. */
static bool_t
pmap_local_call(u_long proc, struct pmap *map)
{
    struct sockaddr_in addr;
    int sock = RPC_ANYSOCK;
    bool_t result = FALSE;
    CLIENT *cl;
    local_pmap(&addr);
    cl = clntudp_bufcreate(&addr, PMAPPROG, PMAPVERS, pmap_retry, &sock, RPCSMALLMSGSIZE,
                           RPCSMALLMSGSIZE);
    if (!cl)
        return FALSE;
    if (CLNT_CALL(cl, proc, xdr_pmap, map, xdr_bool, &result, pmap_total) != RPC_SUCCESS) {
        clnt_perror(cl, "Cannot register service");
        result = FALSE;
    }
    CLNT_DESTROY(cl);
    return result;
}

/* Tell the local port mapper that the program prog, version vers, is at
 * the port port for the protocol protocol. */
bool_t
pmap_set(u_long prog, u_long vers, int protocol, u_short port)
{
    struct pmap map;
    map.pm_prog = prog;
    map.pm_vers = vers;
    map.pm_prot = (u_long)protocol;
    map.pm_port = port;
    return pmap_local_call(PMAPPROC_SET, &map);
}

/* Remove the entries of the program prog, version vers, from the local
 * port mapper. */
bool_t
pmap_unset(u_long prog, u_long vers)
{
    struct pmap map;
    map.pm_prog = prog;
    map.pm_vers = vers;
    map.pm_prot = 0;
    map.pm_port = 0;
    return pmap_local_call(PMAPPROC_UNSET, &map);
}

/* Ask the port mapper at address for the port of the program prog,
 * version vers, protocol protocol. Return the port, or 0 and set
 * rpc_createerr. */
u_short
pmap_getport(struct sockaddr_in *address, u_long prog, u_long vers, u_int protocol)
{
    u_short port = 0;
    int sock = RPC_ANYSOCK;
    struct pmap map;
    CLIENT *cl;
    address->sin_port = htons(PMAPPORT);
    cl = clntudp_bufcreate(address, PMAPPROG, PMAPVERS, pmap_retry, &sock, RPCSMALLMSGSIZE,
                           RPCSMALLMSGSIZE);
    if (cl) {
        map.pm_prog = prog;
        map.pm_vers = vers;
        map.pm_prot = protocol;
        map.pm_port = 0;
        if (CLNT_CALL(cl, PMAPPROC_GETPORT, xdr_pmap, &map, xdr_u_short, &port, pmap_total) !=
            RPC_SUCCESS) {
            rpc_createerr.cf_stat = RPC_PMAPFAILURE;
            CLNT_GETERR(cl, &rpc_createerr.cf_error);
            port = 0;
        } else if (port == 0) {
            rpc_createerr.cf_stat = RPC_PROGNOTREGISTERED;
        }
        CLNT_DESTROY(cl);
    }
    address->sin_port = 0;
    return port;
}

/* Return the list of all the mappings of the port mapper at address,
 * or NULL. Release the list with xdr_free(xdr_pmaplist, &list). */
struct pmaplist *
pmap_getmaps(struct sockaddr_in *address)
{
    struct pmaplist *head = NULL;
    int sock = RPC_ANYSOCK;
    struct timeval tout = {60, 0};
    CLIENT *cl;
    address->sin_port = htons(PMAPPORT);
    cl = clnttcp_create(address, PMAPPROG, PMAPVERS, &sock, 50, 500);
    if (cl) {
        if (CLNT_CALL(cl, PMAPPROC_DUMP, xdr_void, NULL, xdr_pmaplist, &head, tout) != RPC_SUCCESS)
            clnt_perror(cl, "pmap_getmaps rpc problem");
        CLNT_DESTROY(cl);
    }
    address->sin_port = 0;
    return head;
}

/* Encode the arguments of PMAPPROC_CALLIT. The size of the encoded
 * arguments comes before them, so encode a 0, encode the arguments,
 * and then write the size at its position. */
bool_t
xdr_rmtcall_args(XDR *xdrs, struct rmtcallargs *cap)
{
    u_int lenpos, argpos, endpos;
    if (!xdr_u_long(xdrs, &cap->prog) || !xdr_u_long(xdrs, &cap->vers) ||
        !xdr_u_long(xdrs, &cap->proc))
        return FALSE;
    lenpos = XDR_GETPOS(xdrs);
    if (!xdr_u_long(xdrs, &cap->arglen))
        return FALSE;
    argpos = XDR_GETPOS(xdrs);
    if (!(*cap->xdr_args)(xdrs, cap->args_ptr))
        return FALSE;
    endpos = XDR_GETPOS(xdrs);
    cap->arglen = (u_long)(endpos - argpos);
    XDR_SETPOS(xdrs, lenpos);
    if (!xdr_u_long(xdrs, &cap->arglen))
        return FALSE;
    XDR_SETPOS(xdrs, endpos);
    return TRUE;
}

/* Decode the results of PMAPPROC_CALLIT: the port, the size of the
 * results, and the results. */
bool_t
xdr_rmtcallres(XDR *xdrs, struct rmtcallres *crp)
{
    caddr_t port_ptr = (caddr_t)crp->port_ptr;
    if (xdr_reference(xdrs, &port_ptr, sizeof(u_long), (xdrproc_t)xdr_u_long) &&
        xdr_u_long(xdrs, &crp->resultslen)) {
        crp->port_ptr = (u_long *)(void *)port_ptr;
        return (*crp->xdr_results)(xdrs, crp->results_ptr);
    }
    return FALSE;
}

/* Call the procedure proc of the program prog, version vers, through
 * the port mapper at addr. Put the port of the program in *port_ptr. */
enum clnt_stat
pmap_rmtcall(struct sockaddr_in *addr, u_long prog, u_long vers, u_long proc, xdrproc_t xdrargs,
             caddr_t argsp, xdrproc_t xdrres, caddr_t resp, struct timeval tout, u_long *port_ptr)
{
    int sock = RPC_ANYSOCK;
    enum clnt_stat stat;
    struct rmtcallargs a;
    struct rmtcallres r;
    CLIENT *cl;
    addr->sin_port = htons(PMAPPORT);
    cl = clntudp_create(addr, PMAPPROG, PMAPVERS, pmap_retry, &sock);
    if (!cl) {
        addr->sin_port = 0;
        return RPC_FAILED;
    }
    a.prog = prog;
    a.vers = vers;
    a.proc = proc;
    a.arglen = 0;
    a.args_ptr = argsp;
    a.xdr_args = xdrargs;
    r.port_ptr = port_ptr;
    r.resultslen = 0;
    r.results_ptr = resp;
    r.xdr_results = xdrres;
    stat = CLNT_CALL(cl, PMAPPROC_CALLIT, xdr_rmtcall_args, &a, xdr_rmtcallres, &r, tout);
    CLNT_DESTROY(cl);
    addr->sin_port = 0;
    return stat;
}

/* Send a call to the port mappers of all the hosts on the local network
 * (INADDR_BROADCAST), and call eachresult for each reply. Stop when
 * eachresult returns TRUE, or after about one minute. */
enum clnt_stat
clnt_broadcast(u_long prog, u_long vers, u_long proc, xdrproc_t xargs, caddr_t argsp,
               xdrproc_t xresults, caddr_t resultsp, resultproc_t eachresult)
{
    char outbuf[UDPMSGSIZE], inbuf[UDPMSGSIZE];
    struct sockaddr_in baddr, raddr;
    struct rmtcallargs a;
    struct rmtcallres r;
    struct rpc_msg msg;
    AUTH *auth = authunix_create_default();
    enum clnt_stat stat = RPC_SUCCESS;
    u_long port, xid;
    XDR xdrs;
    int sock, on = 1, outlen, t;

    if (!auth)
        return RPC_SYSTEMERROR;
    sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (sock < 0) {
        AUTH_DESTROY(auth);
        return RPC_CANTSEND;
    }
    (void)setsockopt(sock, SOL_SOCKET, SO_BROADCAST, &on, sizeof on);
    memset(&baddr, 0, sizeof baddr);
    baddr.sin_family = AF_INET;
    baddr.sin_port = htons(PMAPPORT);
    baddr.sin_addr.s_addr = htonl(INADDR_BROADCAST);

    /* Encode the call once. */
    memset(&msg, 0, sizeof msg);
    xid = _rpc_new_xid();
    msg.rm_xid = xid;
    msg.rm_direction = CALL;
    msg.rm_call.cb_rpcvers = RPC_MSG_VERSION;
    msg.rm_call.cb_prog = PMAPPROG;
    msg.rm_call.cb_vers = PMAPVERS;
    msg.rm_call.cb_proc = PMAPPROC_CALLIT;
    msg.rm_call.cb_cred = auth->ah_cred;
    msg.rm_call.cb_verf = auth->ah_verf;
    a.prog = prog;
    a.vers = vers;
    a.proc = proc;
    a.arglen = 0;
    a.xdr_args = xargs;
    a.args_ptr = argsp;
    xdrmem_create(&xdrs, outbuf, sizeof outbuf, XDR_ENCODE);
    if (!xdr_callmsg(&xdrs, &msg) || !xdr_rmtcall_args(&xdrs, &a)) {
        stat = RPC_CANTENCODEARGS;
        goto done;
    }
    outlen = (int)XDR_GETPOS(&xdrs);

    /* Send the call again with longer waits: 4, 6, 8, ... seconds. */
    for (t = 4; t <= 14; t += 2) {
        struct timeval tv;
        if (sendto(sock, outbuf, (size_t)outlen, 0, (struct sockaddr *)&baddr, sizeof baddr) !=
            outlen) {
            stat = RPC_CANTSEND;
            goto done;
        }
        tv.tv_sec = t;
        tv.tv_usec = 0;
        for (;;) {
            fd_set fds;
            socklen_t len = sizeof raddr;
            int n;
            FD_ZERO(&fds);
            FD_SET(sock, &fds);
            n = select(sock + 1, &fds, NULL, NULL, &tv);
            if (n == 0)
                break;
            if (n < 0) {
                if (errno == EINTR)
                    continue;
                stat = RPC_CANTRECV;
                goto done;
            }
            n = (int)recvfrom(sock, inbuf, sizeof inbuf, 0, (struct sockaddr *)&raddr, &len);
            if (n < 4)
                continue;
            memset(&msg, 0, sizeof msg);
            msg.acpted_rply.ar_verf = _null_auth;
            r.port_ptr = &port;
            r.resultslen = 0;
            r.results_ptr = resultsp;
            r.xdr_results = xresults;
            msg.acpted_rply.ar_results.where = (caddr_t)&r;
            msg.acpted_rply.ar_results.proc = (xdrproc_t)xdr_rmtcallres;
            xdrmem_create(&xdrs, inbuf, (u_int)n, XDR_DECODE);
            if (xdr_replymsg(&xdrs, &msg) && msg.rm_xid == xid &&
                msg.rm_reply.rp_stat == MSG_ACCEPTED && msg.acpted_rply.ar_stat == SUCCESS) {
                raddr.sin_port = htons((u_short)port);
                if ((*eachresult)(resultsp, &raddr))
                    goto done;
            }
            xdrs.x_op = XDR_FREE;
            msg.acpted_rply.ar_results.proc = (xdrproc_t)xdr_void;
            (void)xdr_replymsg(&xdrs, &msg);
            (*xresults)(&xdrs, resultsp);
        }
    }
    stat = RPC_TIMEDOUT;
done:
    close(sock);
    AUTH_DESTROY(auth);
    return stat;
}
