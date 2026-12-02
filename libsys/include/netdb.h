/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Network data base functions (NeXTSTEP SDK). The functions read the
 * files /etc/hosts, /etc/networks, /etc/services, /etc/protocols and
 * /etc/rpc. */
#ifndef _NETDB_H_
#define _NETDB_H_

#include <netinet/in.h>

/* A host. */
struct hostent {
    char *h_name;
    char **h_aliases;
    int h_addrtype;
    int h_length;
    char **h_addr_list;
};
#define h_addr h_addr_list[0]

/* A network. */
struct netent {
    char *n_name;
    char **n_aliases;
    int n_addrtype;
    unsigned long n_net;
};

/* A service. The port is in network byte order. */
struct servent {
    char *s_name;
    char **s_aliases;
    int s_port;
    char *s_proto;
};

/* A protocol. */
struct protoent {
    char *p_name;
    char **p_aliases;
    int p_proto;
};

/* An RPC program. */
struct rpcent {
    char *r_name;
    char **r_aliases;
    int r_number;
};

/* The error of the last host look-up. */
extern int h_errno;

#define HOST_NOT_FOUND 1
#define TRY_AGAIN      2
#define NO_RECOVERY    3
#define NO_DATA        4
#define NO_ADDRESS     NO_DATA

#ifdef __cplusplus
extern "C" {
#endif
struct hostent *gethostbyname(const char *);
struct hostent *gethostbyaddr(const void *, int, int);
struct hostent *gethostent(void);
void sethostent(int);
void endhostent(void);
struct netent *getnetbyname(const char *);
struct netent *getnetbyaddr(unsigned long, int);
struct netent *getnetent(void);
void setnetent(int);
void endnetent(void);
struct servent *getservbyname(const char *, const char *);
struct servent *getservbyport(int, const char *);
struct servent *getservent(void);
void setservent(int);
void endservent(void);
struct protoent *getprotobyname(const char *);
struct protoent *getprotobynumber(int);
struct protoent *getprotoent(void);
void setprotoent(int);
void endprotoent(void);
struct rpcent *getrpcbyname(const char *);
struct rpcent *getrpcbynumber(int);
struct rpcent *getrpcent(void);
void setrpcent(int);
void endrpcent(void);
int rresvport(int *);
int ruserok(const char *, int, const char *, const char *);
int rcmd(char **, unsigned short, const char *, const char *, const char *, int *);
int rexec(char **, int, const char *, const char *, const char *, int *);
#ifdef __cplusplus
}
#endif

#endif /* _NETDB_H_ */
