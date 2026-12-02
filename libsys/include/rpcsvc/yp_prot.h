/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The protocols of the YP (NIS) servers: ypserv, ypbind and yppush
 * (NeXTSTEP SDK). */
#ifndef _RPCSVC_YP_PROT_H_
#define _RPCSVC_YP_PROT_H_

#include <netinet/in.h>
#include <rpc/rpc.h>

/* NeXT's type bool. It is not defined for C++, for C23, or after
 * <stdbool.h>, where bool is already a type. */
#if !defined(BOOL_DEFINED) && !defined(__cplusplus) && !defined(__bool_true_false_are_defined) &&  \
    !(defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L)
typedef unsigned int bool;
#define BOOL_DEFINED
#endif

#define YPPROG ((u_long)100004)
#define YPVERS ((u_long)2)
#define YPVERS_ORIG ((u_long)1)
#define YPMAXRECORD ((u_long)1024)
#define YPMAXDOMAIN ((u_long)64)
#define YPMAXMAP ((u_long)64)
#define YPMAXPEER ((u_long)256)
#define YPMSGSZ 1600

#ifndef DATUM
/* A key or a value of a map. */
typedef struct {
    char *dptr;
    int dsize;
} datum;
#define DATUM
#endif

struct ypmap_parms {
    char *domain;
    char *map;
    unsigned long ordernum;
    char *owner;
};

struct ypreq_key {
    char *domain;
    char *map;
    datum keydat;
};

struct ypreq_nokey {
    char *domain;
    char *map;
};

struct ypreq_xfr {
    struct ypmap_parms map_parms;
    unsigned long transid;
    unsigned long proto;
    unsigned short port;
};
#define ypxfr_domain map_parms.domain
#define ypxfr_map map_parms.map
#define ypxfr_ordernum map_parms.ordernum
#define ypxfr_owner map_parms.owner

struct ypresp_val {
    unsigned long status;
    datum valdat;
};

struct ypresp_key_val {
    unsigned long status;
    datum keydat;
    datum valdat;
};

struct ypresp_master {
    unsigned long status;
    char *master;
};

struct ypresp_order {
    unsigned long status;
    unsigned long ordernum;
};

struct ypmaplist {
    char ypml_name[YPMAXMAP + 1];
    struct ypmaplist *ypml_next;
};

struct ypresp_maplist {
    unsigned long status;
    struct ypmaplist *list;
};

#define YPPROC_NULL ((u_long)0)
#define YPPROC_DOMAIN ((u_long)1)
#define YPPROC_DOMAIN_NONACK ((u_long)2)
#define YPPROC_MATCH ((u_long)3)
#define YPPROC_FIRST ((u_long)4)
#define YPPROC_NEXT ((u_long)5)
#define YPPROC_XFR ((u_long)6)
#define YPPROC_CLEAR ((u_long)7)
#define YPPROC_ALL ((u_long)8)
#define YPPROC_MASTER ((u_long)9)
#define YPPROC_ORDER ((u_long)10)
#define YPPROC_MAPLIST ((u_long)11)

/* The status values of the replies. */
#define YP_TRUE ((long)1)
#define YP_NOMORE ((long)2)
#define YP_FALSE ((long)0)
#define YP_NOMAP ((long)-1)
#define YP_NODOM ((long)-2)
#define YP_NOKEY ((long)-3)
#define YP_BADOP ((long)-4)
#define YP_BADDB ((long)-5)
#define YP_YPERR ((long)-6)
#define YP_BADARGS ((long)-7)
#define YP_VERS ((long)-8)

/* The binding of a domain to a server, in the client. */
struct dom_binding {
    struct dom_binding *dom_pnext;
    char dom_domain[YPMAXDOMAIN + 1];
    struct sockaddr_in dom_server_addr;
    unsigned short dom_server_port;
    int dom_socket;
    CLIENT *dom_client;
    unsigned short dom_local_port;
    long dom_vers;
};

#define YPBINDPROG ((u_long)100007)
#define YPBINDVERS ((u_long)2)
#define YPBINDVERS_ORIG ((u_long)1)
#define YPBINDPROC_NULL ((u_long)0)
#define YPBINDPROC_DOMAIN ((u_long)1)
#define YPBINDPROC_SETDOM ((u_long)2)

enum ypbind_resptype { YPBIND_SUCC_VAL = 1, YPBIND_FAIL_VAL = 2 };

/* The address and the port of a server. */
struct ypbind_binding {
    struct in_addr ypbind_binding_addr;
    unsigned short ypbind_binding_port;
};

struct ypbind_resp {
    enum ypbind_resptype ypbind_status;
    union {
        unsigned long ypbind_error;
        struct ypbind_binding ypbind_bindinfo;
    } ypbind_respbody;
};

#define YPBIND_ERR_ERR 1
#define YPBIND_ERR_NOSERV 2
#define YPBIND_ERR_RESC 3

struct ypbind_setdom {
    char ypsetdom_domain[YPMAXDOMAIN + 1];
    struct ypbind_binding ypsetdom_binding;
    unsigned short ypsetdom_vers;
};
#define ypsetdom_addr ypsetdom_binding.ypbind_binding_addr
#define ypsetdom_port ypsetdom_binding.ypbind_binding_port

#define YPPUSHVERS ((u_long)1)
#define YPPUSHVERS_ORIG ((u_long)1)
#define YPPUSHPROC_NULL ((u_long)0)
#define YPPUSHPROC_XFRRESP ((u_long)1)

struct yppushresp_xfr {
    unsigned long transid;
    unsigned long status;
};

#define YPPUSH_SUCC ((long)1)
#define YPPUSH_AGE ((long)2)
#define YPPUSH_NOMAP ((long)-1)
#define YPPUSH_NODOM ((long)-2)
#define YPPUSH_RSRC ((long)-3)
#define YPPUSH_RPC ((long)-4)
#define YPPUSH_MADDR ((long)-5)
#define YPPUSH_YPERR ((long)-6)
#define YPPUSH_BADARGS ((long)-7)
#define YPPUSH_DBM ((long)-8)
#define YPPUSH_FILE ((long)-9)
#define YPPUSH_SKEW ((long)-10)
#define YPPUSH_CLEAR ((long)-11)
#define YPPUSH_FORCE ((long)-12)
#define YPPUSH_XFRERR ((long)-13)
#define YPPUSH_REFUSED ((long)-14)

struct ypall_callback;

#ifdef __cplusplus
extern "C" {
#endif
bool_t xdr_datum(XDR *, datum *);
bool_t xdr_ypdomain_wrap_string(XDR *, char **);
bool_t xdr_ypmap_wrap_string(XDR *, char **);
bool_t xdr_ypowner_wrap_string(XDR *, char **);
bool_t xdr_ypreq_key(XDR *, struct ypreq_key *);
bool_t xdr_ypreq_nokey(XDR *, struct ypreq_nokey *);
bool_t xdr_ypreq_xfr(XDR *, struct ypreq_xfr *);
bool_t xdr_ypresp_val(XDR *, struct ypresp_val *);
bool_t xdr_ypresp_key_val(XDR *, struct ypresp_key_val *);
bool_t xdr_ypbind_resp(XDR *, struct ypbind_resp *);
bool_t xdr_ypbind_setdom(XDR *, struct ypbind_setdom *);
bool_t xdr_yp_inaddr(XDR *, struct in_addr *);
bool_t xdr_ypmap_parms(XDR *, struct ypmap_parms *);
bool_t xdr_yppushresp_xfr(XDR *, struct yppushresp_xfr *);
bool_t xdr_ypresp_order(XDR *, struct ypresp_order *);
bool_t xdr_ypresp_master(XDR *, struct ypresp_master *);
bool_t xdr_ypall(XDR *, struct ypall_callback *);
bool_t xdr_ypresp_maplist(XDR *, struct ypresp_maplist *);
#ifdef __cplusplus
}
#endif

#endif /* _RPCSVC_YP_PROT_H_ */
