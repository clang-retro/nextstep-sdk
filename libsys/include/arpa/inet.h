/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Internet address functions (NeXTSTEP SDK). */
#ifndef _ARPA_INET_H_
#define _ARPA_INET_H_
#define __ARPA_INET_H__

#include <netinet/in.h>

#ifdef __cplusplus
extern "C" {
#endif
in_addr_t inet_addr(const char *);
in_addr_t inet_network(const char *);
char *inet_ntoa(struct in_addr);
struct in_addr inet_makeaddr(in_addr_t, in_addr_t);
in_addr_t inet_lnaof(struct in_addr);
in_addr_t inet_netof(struct in_addr);
int inet_aton(const char *, struct in_addr *);
#ifdef __cplusplus
}
#endif

#endif /* _ARPA_INET_H_ */
