/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The client of the YP (NIS) name service (NeXTSTEP SDK). */
#ifndef _RPCSVC_YPCLNT_H_
#define _RPCSVC_YPCLNT_H_

/* Error codes of the yp_ functions. */
#define YPERR_BADARGS 1 /* incorrect arguments */
#define YPERR_RPC 2     /* RPC failure */
#define YPERR_DOMAIN 3  /* no server for the domain */
#define YPERR_MAP 4     /* no such map */
#define YPERR_KEY 5     /* no such key */
#define YPERR_YPERR 6   /* internal error */
#define YPERR_RESRC 7   /* no memory */
#define YPERR_NOMORE 8  /* no more entries */
#define YPERR_PMAP 9    /* no port mapper */
#define YPERR_YPBIND 10 /* no ypbind */
#define YPERR_YPSERV 11 /* no ypserv */
#define YPERR_NODOM 12  /* no local domain name */
#define YPERR_BADDB 13  /* incorrect data base */
#define YPERR_VERS 14   /* version mismatch */
#define YPERR_ACCESS 15 /* access denied */
#define YPERR_BUSY 16   /* the data base is busy */

/* Operations of the update protocol. */
#define YPOP_CHANGE 1
#define YPOP_INSERT 2
#define YPOP_DELETE 3
#define YPOP_STORE 4

/* The function that yp_all calls for each entry. It returns nonzero to
 * stop. */
struct ypall_callback {
    int (*foreach)(int status, char *key, int keylen, char *val, int vallen, char *data);
    char *data; /* given to foreach */
};

#ifdef __cplusplus
extern "C" {
#endif
int yp_bind(char *domain);
void yp_unbind(char *domain);
int yp_get_default_domain(char **domain);
int yp_match(char *domain, char *map, char *key, int keylen, char **val, int *vallen);
int yp_first(char *domain, char *map, char **key, int *keylen, char **val, int *vallen);
int yp_next(char *domain, char *map, char *inkey, int inkeylen, char **outkey, int *outkeylen,
            char **val, int *vallen);
int yp_master(char *domain, char *map, char **master);
int yp_order(char *domain, char *map, int *order);
int yp_all(char *domain, char *map, struct ypall_callback *callback);
char *yperr_string(int code);
int ypprot_err(long code);
#ifdef __cplusplus
}
#endif

#endif /* _RPCSVC_YPCLNT_H_ */
