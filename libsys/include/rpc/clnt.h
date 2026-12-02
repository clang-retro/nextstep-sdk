/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Remote procedure calls, client side (NeXTSTEP SDK). */
#ifndef _RPC_CLNT_H_
#define _RPC_CLNT_H_

#include <netinet/in.h>
#include <rpc/auth.h>
#include <rpc/types.h>
#include <sys/time.h>

/* The status of a call. */
enum clnt_stat {
    RPC_SUCCESS = 0,
    /* Local errors. */
    RPC_CANTENCODEARGS = 1,
    RPC_CANTDECODERES = 2,
    RPC_CANTSEND = 3,
    RPC_CANTRECV = 4,
    RPC_TIMEDOUT = 5,
    RPC_INTR = 18,
    /* Remote errors. */
    RPC_VERSMISMATCH = 6,
    RPC_AUTHERROR = 7,
    RPC_PROGUNAVAIL = 8,
    RPC_PROGVERSMISMATCH = 9,
    RPC_PROCUNAVAIL = 10,
    RPC_CANTDECODEARGS = 11,
    RPC_SYSTEMERROR = 12,
    /* Errors of clnt_create. */
    RPC_UNKNOWNHOST = 13,
    RPC_UNKNOWNPROTO = 17,
    /* Errors of the port mapper. */
    RPC_PMAPFAILURE = 14,
    RPC_PROGNOTREGISTERED = 15,
    /* Other errors. */
    RPC_FAILED = 16
};

/* The details of an error. */
struct rpc_err {
    enum clnt_stat re_status;
    union {
        int RE_errno;          /* the system error */
        enum auth_stat RE_why; /* the authentication error */
        struct {
            u_long low;  /* lowest version that the server knows */
            u_long high; /* highest version that the server knows */
        } RE_vers;
        struct {
            long s1;
            long s2;
        } RE_lb;
    } ru;
#define re_errno ru.RE_errno
#define re_why ru.RE_why
#define re_vers ru.RE_vers
#define re_lb ru.RE_lb
};

/* A client handle. */
typedef struct __rpc_client {
    AUTH *cl_auth;
    const struct clnt_ops {
        enum clnt_stat (*cl_call)(struct __rpc_client *, u_long, xdrproc_t, caddr_t, xdrproc_t,
                                  caddr_t, struct timeval);
        void (*cl_abort)(struct __rpc_client *);
        void (*cl_geterr)(struct __rpc_client *, struct rpc_err *);
        bool_t (*cl_freeres)(struct __rpc_client *, xdrproc_t, caddr_t);
        void (*cl_destroy)(struct __rpc_client *);
        bool_t (*cl_control)(struct __rpc_client *, u_int, void *);
    } *cl_ops;
    caddr_t cl_private;
} CLIENT;

#define CLNT_CALL(rh, proc, xargs, argsp, xres, resp, secs)                                        \
    ((*(rh)->cl_ops->cl_call)(rh, proc, (xdrproc_t)(xargs), (caddr_t)(argsp), (xdrproc_t)(xres),   \
                              (caddr_t)(resp), secs))
#define clnt_call(rh, proc, xargs, argsp, xres, resp, secs)                                        \
    CLNT_CALL(rh, proc, xargs, argsp, xres, resp, secs)
#define CLNT_ABORT(rh) ((*(rh)->cl_ops->cl_abort)(rh))
#define clnt_abort(rh) CLNT_ABORT(rh)
#define CLNT_GETERR(rh, errp) ((*(rh)->cl_ops->cl_geterr)(rh, errp))
#define clnt_geterr(rh, errp) CLNT_GETERR(rh, errp)
#define CLNT_FREERES(rh, xres, resp)                                                               \
    ((*(rh)->cl_ops->cl_freeres)(rh, (xdrproc_t)(xres), (caddr_t)(resp)))
#define clnt_freeres(rh, xres, resp) CLNT_FREERES(rh, xres, resp)
#define CLNT_CONTROL(cl, rq, in) ((*(cl)->cl_ops->cl_control)(cl, rq, (void *)(in)))
#define clnt_control(cl, rq, in) CLNT_CONTROL(cl, rq, in)
#define CLNT_DESTROY(rh) ((*(rh)->cl_ops->cl_destroy)(rh))
#define clnt_destroy(rh) CLNT_DESTROY(rh)

/* Requests of clnt_control. */
#define CLSET_TIMEOUT 1       /* set the total time-out (struct timeval) */
#define CLGET_TIMEOUT 2       /* get the total time-out (struct timeval) */
#define CLGET_SERVER_ADDR 3   /* get the address of the server (struct sockaddr_in) */
#define CLSET_RETRY_TIMEOUT 4 /* set the retry interval (struct timeval) */
#define CLGET_RETRY_TIMEOUT 5 /* get the retry interval (struct timeval) */
#define CLGET_SOCKET 6        /* get the socket (int) */

#define RPCTEST_PROGRAM ((u_long)1)
#define RPCTEST_VERSION ((u_long)1)
#define RPCTEST_NULL_PROC ((u_long)2)
#define RPCTEST_NULL_BATCH_PROC ((u_long)3)

/* Procedure 0 of each program does nothing. */
#define NULLPROC ((u_long)0)

/* The error of the last failed create call. */
struct rpc_createerr {
    enum clnt_stat cf_stat;
    struct rpc_err cf_error; /* for RPC_PMAPFAILURE */
};
extern struct rpc_createerr rpc_createerr;

#define UDPMSGSIZE 8800 /* largest UDP message */
#define RPCSMALLMSGSIZE 400

#ifdef __cplusplus
extern "C" {
#endif
CLIENT *clntraw_create(u_long prog, u_long vers);
CLIENT *clnt_create(char *host, u_long prog, u_long vers, char *proto);
CLIENT *clnttcp_create(struct sockaddr_in *raddr, u_long prog, u_long vers, int *sockp,
                       u_int sendsz, u_int recvsz);
CLIENT *clntudp_create(struct sockaddr_in *raddr, u_long prog, u_long vers, struct timeval wait,
                       int *sockp);
CLIENT *clntudp_bufcreate(struct sockaddr_in *raddr, u_long prog, u_long vers, struct timeval wait,
                          int *sockp, u_int sendsz, u_int recvsz);
void clnt_pcreateerror(const char *msg);
char *clnt_spcreateerror(const char *msg);
void clnt_perrno(enum clnt_stat num);
char *clnt_sperrno(enum clnt_stat num);
void clnt_perror(CLIENT *clnt, const char *msg);
char *clnt_sperror(CLIENT *clnt, const char *msg);
void clnt_syslog(CLIENT *clnt, const char *msg);
#ifdef __cplusplus
}
#endif

#endif /* _RPC_CLNT_H_ */
