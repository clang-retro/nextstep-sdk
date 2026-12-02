/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Calls to the port mapper (NeXTSTEP SDK). */
#ifndef _RPC_PMAP_CLNT_H_
#define _RPC_PMAP_CLNT_H_

#include <rpc/clnt.h>
#include <rpc/pmap_prot.h>

/* The function that clnt_broadcast calls for each reply. It returns
 * TRUE to stop the broadcast. */
typedef bool_t (*resultproc_t)(caddr_t resp, struct sockaddr_in *raddr);

#ifdef __cplusplus
extern "C" {
#endif
bool_t pmap_set(u_long prog, u_long vers, int protocol, u_short port);
bool_t pmap_unset(u_long prog, u_long vers);
struct pmaplist *pmap_getmaps(struct sockaddr_in *address);
enum clnt_stat pmap_rmtcall(struct sockaddr_in *addr, u_long prog, u_long vers, u_long proc,
                            xdrproc_t xdrargs, caddr_t argsp, xdrproc_t xdrres, caddr_t resp,
                            struct timeval tout, u_long *port_ptr);
enum clnt_stat clnt_broadcast(u_long prog, u_long vers, u_long proc, xdrproc_t xargs, caddr_t argsp,
                              xdrproc_t xresults, caddr_t resultsp, resultproc_t eachresult);
u_short pmap_getport(struct sockaddr_in *address, u_long prog, u_long vers, u_int protocol);
#ifdef __cplusplus
}
#endif

#endif /* _RPC_PMAP_CLNT_H_ */
