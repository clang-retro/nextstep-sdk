/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The server side of remote procedure calls: the table of transports and
 * services, the dispatch of requests, the replies and the error replies.
 */
#include <errno.h>
#include <rpc/pmap_clnt.h>
#include <rpc/rpc.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/select.h>

/* One registered service. */
struct svc_callout {
    struct svc_callout *next;
    u_long prog;
    u_long vers;
    void (*dispatch)(struct svc_req *, SVCXPRT *);
};

static struct svc_callout *svc_head;
static SVCXPRT *xports[FD_SETSIZE];

/* Add xprt to the table of transports, so that svc_run reads its
 * socket. */
void
xprt_register(SVCXPRT *xprt)
{
    int sock = xprt->xp_sock;
    if (sock >= 0 && sock < FD_SETSIZE) {
        xports[sock] = xprt;
        FD_SET(sock, &svc_fdset);
    }
}

/* Remove xprt from the table of transports. */
void
xprt_unregister(SVCXPRT *xprt)
{
    int sock = xprt->xp_sock;
    if (sock >= 0 && sock < FD_SETSIZE && xports[sock] == xprt) {
        xports[sock] = NULL;
        FD_CLR(sock, &svc_fdset);
    }
}

/* Find the service for prog and vers. Put the previous entry in *prev.
 * Return the entry, or NULL. */
static struct svc_callout *
svc_find(u_long prog, u_long vers, struct svc_callout **prev)
{
    struct svc_callout *s, *p = NULL;
    for (s = svc_head; s; p = s, s = s->next)
        if (s->prog == prog && s->vers == vers)
            break;
    *prev = p;
    return s;
}

/* Register dispatch for the program prog and the version vers. If
 * protocol is not 0, also tell the port mapper the port of xprt. Return
 * FALSE if a different function has the program, or on failure. */
bool_t
svc_register(SVCXPRT *xprt, u_long prog, u_long vers, void (*dispatch)(struct svc_req *, SVCXPRT *),
             int protocol)
{
    struct svc_callout *prev, *s = svc_find(prog, vers, &prev);
    if (s) {
        if (s->dispatch != dispatch)
            return FALSE;
    } else {
        s = malloc(sizeof *s);
        if (!s)
            return FALSE;
        s->prog = prog;
        s->vers = vers;
        s->dispatch = dispatch;
        s->next = svc_head;
        svc_head = s;
    }
    if (protocol)
        return pmap_set(prog, vers, protocol, xprt->xp_port);
    return TRUE;
}

/* Remove the service for prog and vers, and its port mapper entry. */
void
svc_unregister(u_long prog, u_long vers)
{
    struct svc_callout *prev, *s = svc_find(prog, vers, &prev);
    if (!s)
        return;
    if (prev)
        prev->next = s->next;
    else
        svc_head = s->next;
    free(s);
    (void)pmap_unset(prog, vers);
}

/* Send an accepted reply with the status stat. For SUCCESS, the results
 * are at where, and proc encodes them. */
static bool_t
send_accepted(SVCXPRT *xprt, enum accept_stat stat, xdrproc_t proc, caddr_t where, u_long low,
              u_long high)
{
    struct rpc_msg rply;
    memset(&rply, 0, sizeof rply);
    rply.rm_direction = REPLY;
    rply.rm_reply.rp_stat = MSG_ACCEPTED;
    rply.acpted_rply.ar_verf = xprt->xp_verf;
    rply.acpted_rply.ar_stat = stat;
    if (stat == SUCCESS) {
        rply.acpted_rply.ar_results.where = where;
        rply.acpted_rply.ar_results.proc = proc;
    } else if (stat == PROG_MISMATCH) {
        rply.acpted_rply.ar_vers.low = low;
        rply.acpted_rply.ar_vers.high = high;
    }
    return SVC_REPLY(xprt, &rply);
}

/* Send the results of a call. xdr_results encodes the results at
 * xdr_location. */
bool_t
svc_sendreply(SVCXPRT *xprt, xdrproc_t xdr_results, caddr_t xdr_location)
{
    return send_accepted(xprt, SUCCESS, xdr_results, xdr_location, 0, 0);
}

/* Reply that the procedure does not exist. */
void
svcerr_noproc(SVCXPRT *xprt)
{
    send_accepted(xprt, PROC_UNAVAIL, NULL, NULL, 0, 0);
}

/* Reply that the server cannot decode the arguments. */
void
svcerr_decode(SVCXPRT *xprt)
{
    send_accepted(xprt, GARBAGE_ARGS, NULL, NULL, 0, 0);
}

/* Reply that a system error occurred. */
void
svcerr_systemerr(SVCXPRT *xprt)
{
    send_accepted(xprt, SYSTEM_ERR, NULL, NULL, 0, 0);
}

/* Reply that the program is not registered. */
void
svcerr_noprog(SVCXPRT *xprt)
{
    send_accepted(xprt, PROG_UNAVAIL, NULL, NULL, 0, 0);
}

/* Reply that the program has only the versions from low to high. */
void
svcerr_progvers(SVCXPRT *xprt, u_long low, u_long high)
{
    send_accepted(xprt, PROG_MISMATCH, NULL, NULL, low, high);
}

/* Reply that the authentication failed for the reason why. */
void
svcerr_auth(SVCXPRT *xprt, enum auth_stat why)
{
    struct rpc_msg rply;
    memset(&rply, 0, sizeof rply);
    rply.rm_direction = REPLY;
    rply.rm_reply.rp_stat = MSG_DENIED;
    rply.rjcted_rply.rj_stat = AUTH_ERROR;
    rply.rjcted_rply.rj_why = why;
    SVC_REPLY(xprt, &rply);
}

/* Reply that the credentials are not sufficient. */
void
svcerr_weakauth(SVCXPRT *xprt)
{
    svcerr_auth(xprt, AUTH_TOOWEAK);
}

/* Read the requests that are available on xprt and give each one to
 * its service. Destroy the transport if it died. */
void
_svc_getreq_xprt(SVCXPRT *xprt)
{
    char cred_area[2 * MAX_AUTH_BYTES + 400];
    struct rpc_msg msg;
    struct svc_req r;
    enum xprt_stat stat;
    do {
        memset(&msg, 0, sizeof msg);
        msg.rm_call.cb_cred.oa_base = cred_area;
        msg.rm_call.cb_verf.oa_base = cred_area + MAX_AUTH_BYTES;
        r.rq_clntcred = cred_area + 2 * MAX_AUTH_BYTES;
        if (SVC_RECV(xprt, &msg)) {
            struct svc_callout *s;
            enum auth_stat why;
            u_long low = (u_long)-1, high = 0;
            int prog_found = 0;
            r.rq_xprt = xprt;
            r.rq_prog = msg.rm_call.cb_prog;
            r.rq_vers = msg.rm_call.cb_vers;
            r.rq_proc = msg.rm_call.cb_proc;
            why = _authenticate(&r, &msg);
            if (why != AUTH_OK) {
                svcerr_auth(xprt, why);
                goto next;
            }
            for (s = svc_head; s; s = s->next) {
                if (s->prog != r.rq_prog)
                    continue;
                if (s->vers == r.rq_vers) {
                    (*s->dispatch)(&r, xprt);
                    goto next;
                }
                prog_found = 1;
                if (s->vers < low)
                    low = s->vers;
                if (s->vers > high)
                    high = s->vers;
            }
            if (prog_found)
                svcerr_progvers(xprt, low, high);
            else
                svcerr_noprog(xprt);
        }
    next:
        stat = SVC_STAT(xprt);
        if (stat == XPRT_DIED) {
            SVC_DESTROY(xprt);
            break;
        }
    } while (stat == XPRT_MOREREQS);
}

/* Do the requests on the sockets that are set in readfds. */
void
svc_getreqset(fd_set *readfds)
{
    int sock;
    for (sock = 0; sock < FD_SETSIZE; sock++)
        if (FD_ISSET(sock, readfds) && xports[sock])
            _svc_getreq_xprt(xports[sock]);
}

/* Do the requests on the sockets 0 to 31 that are set in the mask
 * rdfds. */
void
svc_getreq(int rdfds)
{
    fd_set set;
    int sock;
    FD_ZERO(&set);
    for (sock = 0; sock < 32; sock++)
        if (rdfds & (1 << sock))
            FD_SET(sock, &set);
    svc_getreqset(&set);
}

/* Wait for requests and do them. Return only on an error of select. */
void
svc_run(void)
{
    for (;;) {
        fd_set readfds = svc_fdset;
        switch (select(FD_SETSIZE, &readfds, NULL, NULL, NULL)) {
        case -1:
            if (errno == EINTR)
                continue;
            perror("svc_run: select failed");
            return;
        case 0:
            continue;
        default:
            svc_getreqset(&readfds);
        }
    }
}
