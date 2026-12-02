/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Internet protocol family (NeXTSTEP SDK). */
#ifndef _NETINET_IN_H_
#define _NETINET_IN_H_

#include <stdint.h>
#include <sys/types.h>
#include <sys/socket.h>

#define IPPROTO_IP   0
#define IPPROTO_ICMP 1
#define IPPROTO_IGMP 2
#define IPPROTO_GGP  3
#define IPPROTO_TCP  6
#define IPPROTO_EGP  8
#define IPPROTO_PUP  12
#define IPPROTO_UDP  17
#define IPPROTO_IDP  22
#define IPPROTO_RAW  255
#define IPPROTO_MAX  256

#define IPPORT_RESERVED     1024
#define IPPORT_USERRESERVED 5000

typedef uint16_t in_port_t;
#ifndef _IN_ADDR_T_DECLARED
typedef __uint32_t in_addr_t;
#define _IN_ADDR_T_DECLARED
#endif

/* An internet address, in network byte order. */
struct in_addr {
    in_addr_t s_addr;
};

#define IN_CLASSA(i)       (((uint32_t)(i) & 0x80000000) == 0)
#define IN_CLASSA_NET      0xff000000
#define IN_CLASSA_NSHIFT   24
#define IN_CLASSA_HOST     0x00ffffff
#define IN_CLASSA_MAX      128
#define IN_CLASSB(i)       (((uint32_t)(i) & 0xc0000000) == 0x80000000)
#define IN_CLASSB_NET      0xffff0000
#define IN_CLASSB_NSHIFT   16
#define IN_CLASSB_HOST     0x0000ffff
#define IN_CLASSB_MAX      65536
#define IN_CLASSC(i)       (((uint32_t)(i) & 0xe0000000) == 0xc0000000)
#define IN_CLASSC_NET      0xffffff00
#define IN_CLASSC_NSHIFT   8
#define IN_CLASSC_HOST     0x000000ff
#define IN_CLASSD(i)       (((uint32_t)(i) & 0xf0000000) == 0xe0000000)
#define IN_MULTICAST(i)    IN_CLASSD(i)
#define IN_LOOPBACKNET     127

#define INADDR_ANY       ((in_addr_t)0x00000000)
#define INADDR_LOOPBACK  ((in_addr_t)0x7f000001)
#define INADDR_BROADCAST ((in_addr_t)0xffffffff)
#define INADDR_NONE      0xffffffff

/* An internet socket address. */
struct sockaddr_in {
    short sin_family;
    in_port_t sin_port;
    struct in_addr sin_addr;
    char sin_zero[8];
};

#define IP_OPTIONS          1
#define IP_TIMETOLIVE       2
#define IP_MULTICAST_IF     3
#define IP_MULTICAST_TTL    4
#define IP_MULTICAST_LOOP   5
#define IP_ADD_MEMBERSHIP   6
#define IP_DROP_MEMBERSHIP  7

#ifdef __cplusplus
extern "C" {
#endif
uint32_t htonl(uint32_t);
uint16_t htons(uint16_t);
uint32_t ntohl(uint32_t);
uint16_t ntohs(uint16_t);
#ifdef __cplusplus
}
#endif

#ifdef __BIG_ENDIAN__
#define htonl(x) ((uint32_t)(x))
#define htons(x) ((uint16_t)(x))
#define ntohl(x) ((uint32_t)(x))
#define ntohs(x) ((uint16_t)(x))
#else
#define htonl(x) __builtin_bswap32((uint32_t)(x))
#define htons(x) __builtin_bswap16((uint16_t)(x))
#define ntohl(x) __builtin_bswap32((uint32_t)(x))
#define ntohs(x) __builtin_bswap16((uint16_t)(x))
#endif

#endif /* _NETINET_IN_H_ */
