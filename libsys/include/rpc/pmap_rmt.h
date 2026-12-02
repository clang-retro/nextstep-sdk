/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Indirect calls through the port mapper (NeXTSTEP SDK). */
#ifndef _RPC_PMAP_RMT_H_
#define _RPC_PMAP_RMT_H_

#include <rpc/types.h>
#include <rpc/xdr.h>

/* The arguments of PMAPPROC_CALLIT. */
struct rmtcallargs {
    u_long prog, vers, proc, arglen;
    caddr_t args_ptr;
    xdrproc_t xdr_args;
};

/* The results of PMAPPROC_CALLIT. */
struct rmtcallres {
    u_long *port_ptr;
    u_long resultslen;
    caddr_t results_ptr;
    xdrproc_t xdr_results;
};

#ifdef __cplusplus
extern "C" {
#endif
bool_t xdr_rmtcall_args(XDR *, struct rmtcallargs *);
bool_t xdr_rmtcallres(XDR *, struct rmtcallres *);
#ifdef __cplusplus
}
#endif

#endif /* _RPC_PMAP_RMT_H_ */
