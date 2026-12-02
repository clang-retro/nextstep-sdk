/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Domain name system resolver (NeXTSTEP SDK). */
#ifndef _RESOLV_H_
#define _RESOLV_H_

#include <arpa/nameser.h>
#include <netinet/in.h>
#include <stdio.h>

#define MAXNS 3      /* largest number of name servers */
#define MAXDFLSRCH 3 /* default domains from the domain name */
#define MAXDNSRCH 3  /* largest number of search domains */
#define LOCALDOMAINPARTS 2
#define RES_TIMEOUT 4 /* first retry interval in seconds */

#ifndef _PATH_RESCONF
#define _PATH_RESCONF "/etc/resolv.conf"
#endif

/* The state of the resolver. */
struct state {
    int retrans;  /* retry interval */
    int retry;    /* number of tries */
    long options; /* RES_ flags */
    int nscount;  /* number of name servers */
    struct sockaddr_in nsaddr_list[MAXNS];
#define nsaddr nsaddr_list[0]
    unsigned short id;           /* identifier of the last query */
    char defdname[MAXDNAME];     /* default domain */
    char *dnsrch[MAXDNSRCH + 1]; /* search domains, null at the end */
};

/* Options. */
#define RES_INIT 0x0001     /* res_init was called */
#define RES_DEBUG 0x0002    /* print debug messages */
#define RES_AAONLY 0x0004   /* only authoritative answers */
#define RES_USEVC 0x0008    /* use TCP */
#define RES_PRIMARY 0x0010  /* query the primary server only */
#define RES_IGNTC 0x0020    /* ignore truncation */
#define RES_RECURSE 0x0040  /* ask for recursion */
#define RES_DEFNAMES 0x0080 /* add the default domain */
#define RES_STAYOPEN 0x0100 /* keep the TCP socket open */
#define RES_DNSRCH 0x0200   /* use the search list */
#define RES_DEFAULT (RES_RECURSE | RES_DEFNAMES | RES_DNSRCH)

extern struct state _res;

#ifdef __cplusplus
extern "C" {
#endif
int res_init(void);
int res_mkquery(int op, const char *dname, int cls, int type, const char *data, int datalen,
                struct rrec *newrr, char *buf, int buflen);
int res_send(const char *msg, int msglen, char *answer, int anslen);
int res_query(const char *dname, int cls, int type, unsigned char *answer, int anslen);
int res_search(const char *dname, int cls, int type, unsigned char *answer, int anslen);
int dn_comp(const char *exp_dn, char *comp_dn, int length, char **dnptrs, char **lastdnptr);
int dn_expand(const unsigned char *msg, const unsigned char *eomorig, const unsigned char *comp_dn,
              unsigned char *exp_dn, int length);
int dn_skipname(const unsigned char *comp_dn, const unsigned char *eom);
char *p_cdname(char *cp, char *msg, FILE *fp);
char *p_rr(char *cp, char *msg, FILE *fp);
char *p_type(int type);
char *p_class(int cls);
#ifdef __cplusplus
}
#endif

#endif /* _RESOLV_H_ */
