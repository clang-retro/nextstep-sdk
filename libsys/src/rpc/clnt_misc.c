/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * clnt_create and the error messages of the RPC client: clnt_sperrno,
 * clnt_perrno, clnt_sperror, clnt_perror, clnt_spcreateerror,
 * clnt_pcreateerror and clnt_syslog.
 */
#include <errno.h>
#include <netdb.h>
#include <rpc/rpc.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <syslog.h>

/* Return the message for the status stat. */
char *
clnt_sperrno(enum clnt_stat stat)
{
    switch (stat) {
    case RPC_SUCCESS:
        return "RPC: Success";
    case RPC_CANTENCODEARGS:
        return "RPC: Can't encode arguments";
    case RPC_CANTDECODERES:
        return "RPC: Can't decode result";
    case RPC_CANTSEND:
        return "RPC: Unable to send";
    case RPC_CANTRECV:
        return "RPC: Unable to receive";
    case RPC_TIMEDOUT:
        return "RPC: Timed out";
    case RPC_INTR:
        return "RPC: Interrupted";
    case RPC_VERSMISMATCH:
        return "RPC: Incompatible versions of RPC";
    case RPC_AUTHERROR:
        return "RPC: Authentication error";
    case RPC_PROGUNAVAIL:
        return "RPC: Program unavailable";
    case RPC_PROGVERSMISMATCH:
        return "RPC: Program/version mismatch";
    case RPC_PROCUNAVAIL:
        return "RPC: Procedure unavailable";
    case RPC_CANTDECODEARGS:
        return "RPC: Server can't decode arguments";
    case RPC_SYSTEMERROR:
        return "RPC: Remote system error";
    case RPC_UNKNOWNHOST:
        return "RPC: Unknown host";
    case RPC_UNKNOWNPROTO:
        return "RPC: Unknown protocol";
    case RPC_PMAPFAILURE:
        return "RPC: Port mapper failure";
    case RPC_PROGNOTREGISTERED:
        return "RPC: Program not registered";
    case RPC_FAILED:
        return "RPC: Failed (unspecified error)";
    }
    return "RPC: (unknown error code)";
}

/* Return the message for the authentication status why. */
static const char *
auth_errmsg(enum auth_stat why)
{
    switch (why) {
    case AUTH_OK:
        return "Authentication OK";
    case AUTH_BADCRED:
        return "Invalid client credential";
    case AUTH_REJECTEDCRED:
        return "Server rejected credential";
    case AUTH_BADVERF:
        return "Invalid client verifier";
    case AUTH_REJECTEDVERF:
        return "Server rejected verifier";
    case AUTH_TOOWEAK:
        return "Client credential too weak";
    case AUTH_INVALIDRESP:
        return "Invalid server verifier";
    case AUTH_FAILED:
        return "Failed (unspecified error)";
    }
    return NULL;
}

/* Print the message for the status stat on the standard error. */
void
clnt_perrno(enum clnt_stat stat)
{
    fprintf(stderr, "%s\n", clnt_sperrno(stat));
}

/* Return a message for the last error of the client cl: msg, the
 * status, and the details. The message is in a static buffer. */
char *
clnt_sperror(CLIENT *cl, const char *msg)
{
    static char buf[512];
    struct rpc_err e;
    const char *why;
    int n;
    CLNT_GETERR(cl, &e);
    n = snprintf(buf, sizeof buf, "%s: %s", msg, clnt_sperrno(e.re_status));
    if (n < 0 || n >= (int)sizeof buf)
        return buf;
    switch (e.re_status) {
    case RPC_SUCCESS:
    case RPC_CANTENCODEARGS:
    case RPC_CANTDECODERES:
    case RPC_TIMEDOUT:
    case RPC_PROGUNAVAIL:
    case RPC_PROCUNAVAIL:
    case RPC_CANTDECODEARGS:
    case RPC_SYSTEMERROR:
    case RPC_UNKNOWNHOST:
    case RPC_UNKNOWNPROTO:
    case RPC_PMAPFAILURE:
    case RPC_PROGNOTREGISTERED:
    case RPC_FAILED:
    case RPC_INTR:
        break;
    case RPC_CANTSEND:
    case RPC_CANTRECV:
        snprintf(buf + n, sizeof buf - (size_t)n, "; errno = %s", strerror(e.re_errno));
        break;
    case RPC_VERSMISMATCH:
    case RPC_PROGVERSMISMATCH:
        snprintf(buf + n, sizeof buf - (size_t)n, "; low version = %lu, high version = %lu",
                 e.re_vers.low, e.re_vers.high);
        break;
    case RPC_AUTHERROR:
        why = auth_errmsg(e.re_why);
        if (why)
            snprintf(buf + n, sizeof buf - (size_t)n, "; why = %s", why);
        else
            snprintf(buf + n, sizeof buf - (size_t)n, "; why = (unknown authentication error - %d)",
                     (int)e.re_why);
        break;
    default:
        snprintf(buf + n, sizeof buf - (size_t)n, "; s1 = %ld, s2 = %ld", e.re_lb.s1, e.re_lb.s2);
        break;
    }
    return buf;
}

/* Print the message of clnt_sperror on the standard error. */
void
clnt_perror(CLIENT *cl, const char *msg)
{
    fprintf(stderr, "%s\n", clnt_sperror(cl, msg));
}

/* Send the message of clnt_sperror to the system log. */
void
clnt_syslog(CLIENT *cl, const char *msg)
{
    syslog(LOG_ERR, "%s", clnt_sperror(cl, msg));
}

/* Return a message for rpc_createerr: msg, the status, and the
 * details. The message is in a static buffer. */
char *
clnt_spcreateerror(const char *msg)
{
    static char buf[512];
    int n = snprintf(buf, sizeof buf, "%s: %s", msg, clnt_sperrno(rpc_createerr.cf_stat));
    if (n < 0 || n >= (int)sizeof buf)
        return buf;
    if (rpc_createerr.cf_stat == RPC_PMAPFAILURE)
        snprintf(buf + n, sizeof buf - (size_t)n, " - %s",
                 clnt_sperrno(rpc_createerr.cf_error.re_status));
    else if (rpc_createerr.cf_stat == RPC_SYSTEMERROR)
        snprintf(buf + n, sizeof buf - (size_t)n, " - %s",
                 strerror(rpc_createerr.cf_error.re_errno));
    return buf;
}

/* Print the message of clnt_spcreateerror on the standard error. */
void
clnt_pcreateerror(const char *msg)
{
    fprintf(stderr, "%s\n", clnt_spcreateerror(msg));
}

/* Make a client for the program prog and the version vers on the host
 * host, with the protocol proto ("udp" or "tcp"). Return NULL and set
 * rpc_createerr on failure. */
CLIENT *
clnt_create(char *host, u_long prog, u_long vers, char *proto)
{
    struct hostent *h = gethostbyname(host);
    struct protoent *p;
    struct sockaddr_in sin;
    int sock = RPC_ANYSOCK;
    if (!h) {
        rpc_createerr.cf_stat = RPC_UNKNOWNHOST;
        return NULL;
    }
    if (h->h_addrtype != AF_INET) {
        rpc_createerr.cf_stat = RPC_SYSTEMERROR;
        rpc_createerr.cf_error.re_errno = EAFNOSUPPORT;
        return NULL;
    }
    memset(&sin, 0, sizeof sin);
    sin.sin_family = AF_INET;
    memcpy(&sin.sin_addr, h->h_addr_list[0], sizeof sin.sin_addr);
    p = getprotobyname(proto);
    if (!p) {
        rpc_createerr.cf_stat = RPC_UNKNOWNPROTO;
        rpc_createerr.cf_error.re_errno = EPFNOSUPPORT;
        return NULL;
    }
    if (p->p_proto == IPPROTO_UDP) {
        struct timeval wait = {5, 0};
        CLIENT *cl = clntudp_create(&sin, prog, vers, wait, &sock);
        return cl;
    }
    if (p->p_proto == IPPROTO_TCP)
        return clnttcp_create(&sin, prog, vers, &sock, 0, 0);
    rpc_createerr.cf_stat = RPC_SYSTEMERROR;
    rpc_createerr.cf_error.re_errno = EPFNOSUPPORT;
    return NULL;
}
