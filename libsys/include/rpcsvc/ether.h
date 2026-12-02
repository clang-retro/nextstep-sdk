/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The protocol of the Ethernet statistics server (NeXTSTEP SDK). */
#ifndef _RPCSVC_ETHER_H_
#define _RPCSVC_ETHER_H_

#include <rpc/rpc.h>
#include <sys/time.h>

#define NPROTOS 6
#define NDPROTO 0
#define ICMPPROTO 1
#define UDPPROTO 2
#define TCPPROTO 3
#define ARPPROTO 4
#define OTHERPROTO 5
#define NBUCKETS 16
#define MINPACKETLEN 60
#define MAXPACKETLEN 1514
#define BUCKETLNTH ((MAXPACKETLEN - MINPACKETLEN + NBUCKETS - 1) / NBUCKETS)
#define HASHSIZE 256

#define ETHERSTATPROG 100010
#define ETHERSTATVERS 1
#define ETHERSTATPROC_GETDATA 1
#define ETHERSTATPROC_ON 2
#define ETHERSTATPROC_OFF 3
#define ETHERSTATPROC_GETSRCDATA 4
#define ETHERSTATPROC_GETDSTDATA 5
#define ETHERSTATPROC_SELECTSRC 6
#define ETHERSTATPROC_SELECTDST 7
#define ETHERSTATPROC_SELECTPROTO 8
#define ETHERSTATPROC_SELECTLNTH 9

/* The totals of the network. */
struct etherstat {
    struct timeval e_time;
    unsigned long e_bytes;
    unsigned long e_packets;
    unsigned long e_bcast;
    unsigned long e_size[NBUCKETS];
    unsigned long e_proto[NPROTOS];
};

/* One entry of a hash table of addresses. */
struct etherhmem {
    int ht_addr;
    unsigned ht_cnt;
    struct etherhmem *ht_nxt;
};

/* The packet counts for each address. e_addrs has HASHSIZE lists. */
struct etheraddrs {
    struct timeval e_time;
    unsigned long e_bytes;
    unsigned long e_packets;
    unsigned long e_bcast;
    struct etherhmem **e_addrs;
};

/* An address and a mask for the select procedures. */
struct addrmask {
    int a_addr;
    int a_mask;
};

#ifdef __cplusplus
extern "C" {
#endif
bool_t xdr_etherstat(XDR *, struct etherstat *);
bool_t xdr_etherhbody(XDR *, struct etherhmem *);
bool_t xdr_etherhmem(XDR *, struct etherhmem **);
bool_t xdr_etherhtable(XDR *, struct etherhmem **);
bool_t xdr_etheraddrs(XDR *, struct etheraddrs *);
bool_t xdr_addrmask(XDR *, struct addrmask *);
#ifdef __cplusplus
}
#endif

#endif /* _RPCSVC_ETHER_H_ */
