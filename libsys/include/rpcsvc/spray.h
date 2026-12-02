/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The protocol of the spray server (NeXTSTEP SDK). */
#ifndef _RPCSVC_SPRAY_H_
#define _RPCSVC_SPRAY_H_

#include <rpc/rpc.h>
#include <sys/time.h>

#define SPRAYPROG 100012
#define SPRAYPROC_SPRAY 1
#define SPRAYPROC_GET 2
#define SPRAYPROC_CLEAR 3
#define SPRAYVERS_ORIG 1
#define SPRAYVERS 1
#define SPRAYOVERHEAD 86 /* the size of the headers of a packet */
#define SPRAYMAX 8845    /* largest data */

/* The count of packets and the time. */
struct spraycumul {
    unsigned counter;
    struct timeval clock;
};

/* The data of a packet. */
struct sprayarr {
    int *data;
    int lnth;
};

#ifdef __cplusplus
extern "C" {
#endif
bool_t xdr_sprayarr(XDR *, struct sprayarr *);
bool_t xdr_spraycumul(XDR *, struct spraycumul *);
#ifdef __cplusplus
}
#endif

#endif /* _RPCSVC_SPRAY_H_ */
