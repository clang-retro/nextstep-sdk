/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The protocol of the remote statistics server (NeXTSTEP SDK). */
#ifndef _RPCSVC_RSTAT_H_
#define _RPCSVC_RSTAT_H_

#include <rpc/rpc.h>
#include <sys/time.h>

#ifndef CPUSTATES
#define CPUSTATES 4
#endif
#ifndef DK_NDRIVE
#define DK_NDRIVE 4
#endif

#define RSTATPROG 100001
#define RSTATVERS_ORIG 1
#define RSTATVERS_SWTCH 2
#define RSTATVERS_TIME 3
#define RSTATVERS 3
#define RSTATPROC_STATS 1
#define RSTATPROC_HAVEDISK 2

/* The statistics of version 1. */
struct stats {
    int cp_time[CPUSTATES];
    int dk_xfer[DK_NDRIVE];
    unsigned v_pgpgin;
    unsigned v_pgpgout;
    unsigned v_pswpin;
    unsigned v_pswpout;
    unsigned v_intr;
    int if_ipackets;
    int if_ierrors;
    int if_opackets;
    int if_oerrors;
    int if_collisions;
};

/* The statistics of version 2. */
struct statsswtch {
    int cp_time[CPUSTATES];
    int dk_xfer[DK_NDRIVE];
    unsigned v_pgpgin;
    unsigned v_pgpgout;
    unsigned v_pswpin;
    unsigned v_pswpout;
    unsigned v_intr;
    int if_ipackets;
    int if_ierrors;
    int if_opackets;
    int if_oerrors;
    int if_collisions;
    unsigned v_swtch;
    long avenrun[3];
    struct timeval boottime;
};

/* The statistics of version 3. */
struct statstime {
    int cp_time[CPUSTATES];
    int dk_xfer[DK_NDRIVE];
    unsigned v_pgpgin;
    unsigned v_pgpgout;
    unsigned v_pswpin;
    unsigned v_pswpout;
    unsigned v_intr;
    int if_ipackets;
    int if_ierrors;
    int if_opackets;
    int if_oerrors;
    int if_collisions;
    unsigned v_swtch;
    long avenrun[3];
    struct timeval boottime;
    struct timeval curtime;
};

#ifdef __cplusplus
extern "C" {
#endif
bool_t xdr_timeval(XDR *, struct timeval *);
bool_t xdr_stats(XDR *, struct stats *);
bool_t xdr_statsswtch(XDR *, struct statsswtch *);
bool_t xdr_statstime(XDR *, struct statstime *);
int havedisk(char *host);
#ifdef __cplusplus
}
#endif

#endif /* _RPCSVC_RSTAT_H_ */
