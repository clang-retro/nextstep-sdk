/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The protocol of the port mapper (NeXTSTEP SDK). */
#ifndef _RPC_PMAP_PROT_H_
#define _RPC_PMAP_PROT_H_

#include <rpc/types.h>
#include <rpc/xdr.h>

#define PMAPPORT ((u_short)111)
#define PMAPPROG ((u_long)100000)
#define PMAPVERS ((u_long)2)
#define PMAPVERS_PROTO ((u_long)2)
#define PMAPVERS_ORIG ((u_long)1)
#define PMAPPROC_NULL ((u_long)0)
#define PMAPPROC_SET ((u_long)1)
#define PMAPPROC_UNSET ((u_long)2)
#define PMAPPROC_GETPORT ((u_long)3)
#define PMAPPROC_DUMP ((u_long)4)
#define PMAPPROC_CALLIT ((u_long)5)

/* One mapping: a program, version and protocol to a port. */
struct pmap {
    u_long pm_prog;
    u_long pm_vers;
    u_long pm_prot;
    u_long pm_port;
};

/* A list of mappings. */
struct pmaplist {
    struct pmap pml_map;
    struct pmaplist *pml_next;
};

#ifdef __cplusplus
extern "C" {
#endif
bool_t xdr_pmap(XDR *, struct pmap *);
bool_t xdr_pmaplist(XDR *, struct pmaplist **);
#ifdef __cplusplus
}
#endif

#endif /* _RPC_PMAP_PROT_H_ */
