/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Remote procedure calls, server side (NeXTSTEP SDK). */
#ifndef _RPC_SVC_H_
#define _RPC_SVC_H_

#include <netinet/in.h>
#include <rpc/auth.h>
#include <rpc/types.h>
#include <rpc/xdr.h>
#include <sys/select.h>

struct rpc_msg;

/* The status of a transport. */
enum xprt_stat { XPRT_DIED, XPRT_MOREREQS, XPRT_IDLE };

/* A server transport handle. */
typedef struct __rpc_svcxprt {
    int xp_sock;
    u_short xp_port; /* the port of the transport */
    const struct xp_ops {
        bool_t (*xp_recv)(struct __rpc_svcxprt *, struct rpc_msg *);
        enum xprt_stat (*xp_stat)(struct __rpc_svcxprt *);
        bool_t (*xp_getargs)(struct __rpc_svcxprt *, xdrproc_t, caddr_t);
        bool_t (*xp_reply)(struct __rpc_svcxprt *, struct rpc_msg *);
        bool_t (*xp_freeargs)(struct __rpc_svcxprt *, xdrproc_t, caddr_t);
        void (*xp_destroy)(struct __rpc_svcxprt *);
    } *xp_ops;
    int xp_addrlen;              /* the size of the address of the caller */
    struct sockaddr_in xp_raddr; /* the address of the caller */
    struct opaque_auth xp_verf;  /* the verifier of the reply */
    caddr_t xp_p1;               /* private */
    caddr_t xp_p2;               /* private */
} SVCXPRT;

#define svc_getcaller(x) (&(x)->xp_raddr)

#define SVC_RECV(xprt, msg) (*(xprt)->xp_ops->xp_recv)((xprt), (msg))
#define svc_recv(xprt, msg) SVC_RECV(xprt, msg)
#define SVC_STAT(xprt) (*(xprt)->xp_ops->xp_stat)(xprt)
#define svc_stat(xprt) SVC_STAT(xprt)
#define SVC_GETARGS(xprt, xargs, argsp)                                                            \
    (*(xprt)->xp_ops->xp_getargs)((xprt), (xdrproc_t)(xargs), (caddr_t)(argsp))
#define svc_getargs(xprt, xargs, argsp) SVC_GETARGS(xprt, xargs, argsp)
#define SVC_REPLY(xprt, msg) (*(xprt)->xp_ops->xp_reply)((xprt), (msg))
#define svc_reply(xprt, msg) SVC_REPLY(xprt, msg)
#define SVC_FREEARGS(xprt, xargs, argsp)                                                           \
    (*(xprt)->xp_ops->xp_freeargs)((xprt), (xdrproc_t)(xargs), (caddr_t)(argsp))
#define svc_freeargs(xprt, xargs, argsp) SVC_FREEARGS(xprt, xargs, argsp)
#define SVC_DESTROY(xprt) (*(xprt)->xp_ops->xp_destroy)(xprt)
#define svc_destroy(xprt) SVC_DESTROY(xprt)

/* A request that the server gives to a dispatch function. */
struct svc_req {
    u_long rq_prog;
    u_long rq_vers;
    u_long rq_proc;
    struct opaque_auth rq_cred; /* the credentials from the message */
    caddr_t rq_clntcred;        /* the decoded credentials (read only) */
    SVCXPRT *rq_xprt;
};

/* The descriptors of the server transports. */
extern fd_set svc_fdset;
#define svc_fds svc_fdset.fds_bits[0]

#define RPC_ANYSOCK -1

#ifdef __cplusplus
extern "C" {
#endif
bool_t svc_register(SVCXPRT *xprt, u_long prog, u_long vers,
                    void (*dispatch)(struct svc_req *, SVCXPRT *), int protocol);
void svc_unregister(u_long prog, u_long vers);
void xprt_register(SVCXPRT *xprt);
void xprt_unregister(SVCXPRT *xprt);
bool_t svc_sendreply(SVCXPRT *xprt, xdrproc_t xdr_results, caddr_t xdr_location);
void svcerr_decode(SVCXPRT *xprt);
void svcerr_weakauth(SVCXPRT *xprt);
void svcerr_noproc(SVCXPRT *xprt);
void svcerr_progvers(SVCXPRT *xprt, u_long low, u_long high);
void svcerr_auth(SVCXPRT *xprt, enum auth_stat why);
void svcerr_noprog(SVCXPRT *xprt);
void svcerr_systemerr(SVCXPRT *xprt);
void svc_getreq(int rdfds);
void svc_getreqset(fd_set *readfds);
void svc_run(void);
SVCXPRT *svcraw_create(void);
SVCXPRT *svcudp_create(int sock);
SVCXPRT *svcudp_bufcreate(int sock, u_int sendsz, u_int recvsz);
SVCXPRT *svctcp_create(int sock, u_int sendsz, u_int recvsz);
SVCXPRT *svcfd_create(int fd, u_int sendsz, u_int recvsz);
#ifdef __cplusplus
}
#endif

#endif /* _RPC_SVC_H_ */
