/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The YP (NIS) name service: the XDR functions of the protocols of
 * ypserv, ypbind and yppush, the client functions (yp_bind, yp_match and
 * the others), yppasswd and havedisk.
 */
#include <errno.h>
#include <netinet/in.h>
#include <rpc/pmap_clnt.h>
#include <rpc/rpc.h>
#include <rpcsvc/rstat.h>
#include <rpcsvc/yp_prot.h>
#include <rpcsvc/ypclnt.h>
#include <rpcsvc/yppasswd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

/* Encode or decode a key or a value of YPMAXRECORD bytes or less. */
bool_t
xdr_datum(XDR *xdrs, datum *pdatum)
{
    u_int n = (u_int)pdatum->dsize;
    bool_t ok = xdr_bytes(xdrs, &pdatum->dptr, &n, YPMAXRECORD);
    pdatum->dsize = (int)n;
    return ok;
}

/* Encode or decode a domain name. */
bool_t
xdr_ypdomain_wrap_string(XDR *xdrs, char **ppstring)
{
    return xdr_string(xdrs, ppstring, YPMAXDOMAIN);
}

/* Encode or decode a map name. */
bool_t
xdr_ypmap_wrap_string(XDR *xdrs, char **ppstring)
{
    return xdr_string(xdrs, ppstring, YPMAXMAP);
}

/* Encode or decode the name of the owner of a map. */
bool_t
xdr_ypowner_wrap_string(XDR *xdrs, char **ppstring)
{
    return xdr_string(xdrs, ppstring, YPMAXPEER);
}

/* Encode or decode a request with a key. */
bool_t
xdr_ypreq_key(XDR *xdrs, struct ypreq_key *ps)
{
    return xdr_ypdomain_wrap_string(xdrs, &ps->domain) && xdr_ypmap_wrap_string(xdrs, &ps->map) &&
           xdr_datum(xdrs, &ps->keydat);
}

/* Encode or decode a request without a key. */
bool_t
xdr_ypreq_nokey(XDR *xdrs, struct ypreq_nokey *ps)
{
    return xdr_ypdomain_wrap_string(xdrs, &ps->domain) && xdr_ypmap_wrap_string(xdrs, &ps->map);
}

/* Encode or decode the parameters of a map. */
bool_t
xdr_ypmap_parms(XDR *xdrs, struct ypmap_parms *ps)
{
    return xdr_ypdomain_wrap_string(xdrs, &ps->domain) && xdr_ypmap_wrap_string(xdrs, &ps->map) &&
           xdr_u_long(xdrs, &ps->ordernum) && xdr_ypowner_wrap_string(xdrs, &ps->owner);
}

/* Encode or decode a request to transfer a map. */
bool_t
xdr_ypreq_xfr(XDR *xdrs, struct ypreq_xfr *ps)
{
    return xdr_ypmap_parms(xdrs, &ps->map_parms) && xdr_u_long(xdrs, &ps->transid) &&
           xdr_u_long(xdrs, &ps->proto) && xdr_u_short(xdrs, &ps->port);
}

/* Encode or decode a reply with a value. */
bool_t
xdr_ypresp_val(XDR *xdrs, struct ypresp_val *ps)
{
    return xdr_u_long(xdrs, &ps->status) && xdr_datum(xdrs, &ps->valdat);
}

/* Encode or decode a reply with a key and a value. The value comes
 * before the key, as in Sun's protocol. */
bool_t
xdr_ypresp_key_val(XDR *xdrs, struct ypresp_key_val *ps)
{
    return xdr_u_long(xdrs, &ps->status) && xdr_datum(xdrs, &ps->valdat) &&
           xdr_datum(xdrs, &ps->keydat);
}

/* Encode or decode an internet address as four bytes. */
bool_t
xdr_yp_inaddr(XDR *xdrs, struct in_addr *ps)
{
    return xdr_opaque(xdrs, (char *)&ps->s_addr, 4);
}

/* Encode or decode the address and the port of a server. The port is
 * two bytes in network order. */
static bool_t
xdr_ypbind_binding(XDR *xdrs, struct ypbind_binding *ps)
{
    return xdr_yp_inaddr(xdrs, &ps->ypbind_binding_addr) &&
           xdr_opaque(xdrs, (char *)&ps->ypbind_binding_port, 2);
}

/* Encode or decode the reply of ypbind. */
bool_t
xdr_ypbind_resp(XDR *xdrs, struct ypbind_resp *ps)
{
    if (!xdr_enum(xdrs, (enum_t *)&ps->ypbind_status))
        return FALSE;
    switch (ps->ypbind_status) {
    case YPBIND_SUCC_VAL:
        return xdr_ypbind_binding(xdrs, &ps->ypbind_respbody.ypbind_bindinfo);
    case YPBIND_FAIL_VAL:
        return xdr_u_long(xdrs, &ps->ypbind_respbody.ypbind_error);
    }
    return FALSE;
}

/* Encode or decode a string into the fixed buffer buf of size bytes. */
static bool_t
xdr_fixed_string(XDR *xdrs, char *buf, u_int size)
{
    char *p = buf;
    if (xdrs->x_op == XDR_FREE)
        return TRUE;
    return xdr_string(xdrs, &p, size - 1);
}

/* Encode or decode the arguments of YPBINDPROC_SETDOM. */
bool_t
xdr_ypbind_setdom(XDR *xdrs, struct ypbind_setdom *ps)
{
    return xdr_fixed_string(xdrs, ps->ypsetdom_domain, sizeof ps->ypsetdom_domain) &&
           xdr_ypbind_binding(xdrs, &ps->ypsetdom_binding) && xdr_u_short(xdrs, &ps->ypsetdom_vers);
}

/* Encode or decode the result of a map transfer. */
bool_t
xdr_yppushresp_xfr(XDR *xdrs, struct yppushresp_xfr *ps)
{
    return xdr_u_long(xdrs, &ps->transid) && xdr_u_long(xdrs, &ps->status);
}

/* Encode or decode a reply with the order number of a map. */
bool_t
xdr_ypresp_order(XDR *xdrs, struct ypresp_order *ps)
{
    return xdr_u_long(xdrs, &ps->status) && xdr_u_long(xdrs, &ps->ordernum);
}

/* Encode or decode a reply with the master of a map. */
bool_t
xdr_ypresp_master(XDR *xdrs, struct ypresp_master *ps)
{
    return xdr_u_long(xdrs, &ps->status) && xdr_ypowner_wrap_string(xdrs, &ps->master);
}

/* Encode, decode or release a list of map names. */
static bool_t
xdr_ypmaplist(XDR *xdrs, struct ypmaplist **lp)
{
    bool_t more;
    if (xdrs->x_op == XDR_FREE) {
        struct ypmaplist *l = *lp;
        while (l) {
            struct ypmaplist *next = l->ypml_next;
            free(l);
            l = next;
        }
        *lp = NULL;
        return TRUE;
    }
    for (;;) {
        more = *lp != NULL;
        if (!xdr_bool(xdrs, &more))
            return FALSE;
        if (!more)
            return TRUE;
        if (xdrs->x_op == XDR_DECODE) {
            *lp = calloc(1, sizeof(struct ypmaplist));
            if (!*lp)
                return FALSE;
        }
        if (!xdr_fixed_string(xdrs, (*lp)->ypml_name, sizeof(*lp)->ypml_name))
            return FALSE;
        lp = &(*lp)->ypml_next;
    }
}

/* Encode or decode a reply with a list of maps. */
bool_t
xdr_ypresp_maplist(XDR *xdrs, struct ypresp_maplist *ps)
{
    return xdr_u_long(xdrs, &ps->status) && xdr_ypmaplist(xdrs, &ps->list);
}

/* Decode the reply of YPPROC_ALL. Each entry has a boolean "more" and a
 * key and value reply. Call the function of callback for each entry,
 * until it returns nonzero or the status is not YP_TRUE. */
bool_t
xdr_ypall(XDR *xdrs, struct ypall_callback *callback)
{
    struct ypresp_key_val kv;
    bool_t more;
    char keybuf[YPMAXRECORD], valbuf[YPMAXRECORD];
    if (xdrs->x_op != XDR_DECODE)
        return xdrs->x_op == XDR_FREE;
    for (;;) {
        if (!xdr_bool(xdrs, &more))
            return FALSE;
        if (!more)
            return TRUE;
        kv.keydat.dptr = keybuf;
        kv.valdat.dptr = valbuf;
        kv.keydat.dsize = kv.valdat.dsize = 0;
        if (!xdr_ypresp_key_val(xdrs, &kv))
            return FALSE;
        if ((long)kv.status != YP_TRUE) {
            (*callback->foreach)(ypprot_err((long)kv.status), NULL, 0, NULL, 0, callback->data);
            return TRUE;
        }
        if ((*callback->foreach)((int)kv.status, kv.keydat.dptr, kv.keydat.dsize, kv.valdat.dptr,
                                 kv.valdat.dsize, callback->data))
            return TRUE;
    }
}

/* Return the message for the yp_ error code. */
char *
yperr_string(int code)
{
    switch (code) {
    case 0:
        return "yp operation succeeded";
    case YPERR_BADARGS:
        return "args to yp function are bad";
    case YPERR_RPC:
        return "RPC failure on yp operation";
    case YPERR_DOMAIN:
        return "can't bind to a server which serves domain";
    case YPERR_MAP:
        return "no such map in server's domain";
    case YPERR_KEY:
        return "no such key in map";
    case YPERR_YPERR:
        return "internal yp server or client error";
    case YPERR_RESRC:
        return "local resource allocation failure";
    case YPERR_NOMORE:
        return "no more records in map database";
    case YPERR_PMAP:
        return "can't communicate with portmapper";
    case YPERR_YPBIND:
        return "can't communicate with ypbind";
    case YPERR_YPSERV:
        return "can't communicate with ypserv";
    case YPERR_NODOM:
        return "local domain name not set";
    case YPERR_BADDB:
        return "yp map data base is bad";
    case YPERR_VERS:
        return "yp client/server version mismatch";
    case YPERR_ACCESS:
        return "permission denied";
    case YPERR_BUSY:
        return "database is busy";
    }
    return "unknown yp client error code";
}

/* Return the yp_ error code for the status code of a reply. */
int
ypprot_err(long code)
{
    switch (code) {
    case YP_TRUE:
        return 0;
    case YP_FALSE:
        return YPERR_YPBIND;
    case YP_NOMORE:
        return YPERR_NOMORE;
    case YP_NOMAP:
        return YPERR_MAP;
    case YP_NODOM:
        return YPERR_NODOM;
    case YP_NOKEY:
        return YPERR_KEY;
    case YP_BADOP:
        return YPERR_YPERR;
    case YP_BADDB:
        return YPERR_BADDB;
    case YP_YPERR:
        return YPERR_YPERR;
    case YP_BADARGS:
        return YPERR_BADARGS;
    case YP_VERS:
        return YPERR_VERS;
    }
    return YPERR_YPERR;
}

static struct dom_binding *bindings;
static const struct timeval yp_timeout = {20, 0};
static const struct timeval yp_retry = {5, 0};

/* Return the default domain (the domain name of the host). */
int
yp_get_default_domain(char **domain)
{
    static char name[YPMAXDOMAIN + 1];
    if (!domain)
        return YPERR_BADARGS;
    if (name[0] == '\0' && (getdomainname(name, sizeof name) < 0 || name[0] == '\0'))
        return YPERR_NODOM;
    *domain = name;
    return 0;
}

/* Check a domain or map name. Return 0, or YPERR_BADARGS. */
static int
check_name(const char *name, size_t max)
{
    return name && name[0] && strlen(name) <= max ? 0 : YPERR_BADARGS;
}

/* Find the binding of domain, or ask ypbind on this host for a server
 * and make a binding. Put it in *bp. Return 0 or an error code. */
static int
do_bind(const char *domain, struct dom_binding **bp)
{
    struct dom_binding *b;
    struct ypbind_resp resp;
    struct sockaddr_in addr;
    CLIENT *cl;
    char *dom = (char *)domain;
    int sock = RPC_ANYSOCK;
    if (check_name(domain, YPMAXDOMAIN))
        return YPERR_BADARGS;
    for (b = bindings; b; b = b->dom_pnext)
        if (!strcmp(b->dom_domain, domain)) {
            *bp = b;
            return 0;
        }

    /* Ask ypbind. */
    memset(&addr, 0, sizeof addr);
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    cl = clntudp_create(&addr, YPBINDPROG, YPBINDVERS, yp_retry, &sock);
    if (!cl)
        return rpc_createerr.cf_stat == RPC_PROGNOTREGISTERED ? YPERR_YPBIND : YPERR_PMAP;
    memset(&resp, 0, sizeof resp);
    if (CLNT_CALL(cl, YPBINDPROC_DOMAIN, xdr_ypdomain_wrap_string, &dom, xdr_ypbind_resp, &resp,
                  yp_timeout) != RPC_SUCCESS) {
        CLNT_DESTROY(cl);
        return YPERR_YPBIND;
    }
    CLNT_DESTROY(cl);
    if (resp.ypbind_status != YPBIND_SUCC_VAL)
        return YPERR_DOMAIN;

    /* Make a client for ypserv on the server. */
    b = calloc(1, sizeof *b);
    if (!b)
        return YPERR_RESRC;
    strcpy(b->dom_domain, domain);
    b->dom_server_addr.sin_family = AF_INET;
    b->dom_server_addr.sin_addr = resp.ypbind_respbody.ypbind_bindinfo.ypbind_binding_addr;
    b->dom_server_addr.sin_port = resp.ypbind_respbody.ypbind_bindinfo.ypbind_binding_port;
    b->dom_server_port = ntohs(b->dom_server_addr.sin_port);
    b->dom_socket = RPC_ANYSOCK;
    b->dom_vers = YPVERS;
    b->dom_client = clntudp_create(&b->dom_server_addr, YPPROG, YPVERS, yp_retry, &b->dom_socket);
    if (!b->dom_client) {
        free(b);
        return YPERR_YPSERV;
    }
    b->dom_pnext = bindings;
    bindings = b;
    *bp = b;
    return 0;
}

/* Bind the domain to a server. Return 0 or an error code. */
int
yp_bind(char *domain)
{
    struct dom_binding *b;
    return do_bind(domain, &b);
}

/* Remove the binding of the domain. */
void
yp_unbind(char *domain)
{
    struct dom_binding **pp, *b;
    for (pp = &bindings; (b = *pp) != NULL; pp = &b->dom_pnext) {
        if (!strcmp(b->dom_domain, domain)) {
            *pp = b->dom_pnext;
            CLNT_DESTROY(b->dom_client);
            free(b);
            return;
        }
    }
}

/* Call the procedure proc of ypserv for the domain. Return 0 or an
 * error code. */
static int
yp_call(const char *domain, u_long proc, xdrproc_t xargs, void *args, xdrproc_t xres, void *res)
{
    struct dom_binding *b;
    int err = do_bind(domain, &b);
    if (err)
        return err;
    if (CLNT_CALL(b->dom_client, proc, xargs, args, xres, res, yp_timeout) != RPC_SUCCESS) {
        yp_unbind((char *)domain);
        return YPERR_RPC;
    }
    return 0;
}

/* Copy len bytes of data into a new buffer with a newline and a null
 * at the end, as Sun's functions do. Return the buffer, or NULL. */
static char *
copy_datum(const char *data, int len)
{
    char *p = malloc((size_t)len + 2);
    if (p) {
        memcpy(p, data, (size_t)len);
        p[len] = '\n';
        p[len + 1] = '\0';
    }
    return p;
}

/* Find the key in the map. Put a new copy of the value in *val and its
 * size in *vallen. Return 0 or an error code. */
int
yp_match(char *domain, char *map, char *key, int keylen, char **val, int *vallen)
{
    struct ypreq_key req;
    struct ypresp_val resp;
    int err;
    if (check_name(map, YPMAXMAP) || !key || keylen <= 0 || !val || !vallen)
        return YPERR_BADARGS;
    req.domain = domain;
    req.map = map;
    req.keydat.dptr = key;
    req.keydat.dsize = keylen;
    memset(&resp, 0, sizeof resp);
    err = yp_call(domain, YPPROC_MATCH, (xdrproc_t)xdr_ypreq_key, &req, (xdrproc_t)xdr_ypresp_val,
                  &resp);
    if (err)
        return err;
    err = ypprot_err((long)resp.status);
    if (!err) {
        *val = copy_datum(resp.valdat.dptr, resp.valdat.dsize);
        *vallen = resp.valdat.dsize;
        if (!*val)
            err = YPERR_RESRC;
    }
    xdr_free((xdrproc_t)xdr_ypresp_val, &resp);
    return err;
}

/* Copy the key and the value of a reply. Return 0 or an error code. */
static int
copy_key_val(struct ypresp_key_val *resp, char **key, int *keylen, char **val, int *vallen)
{
    int err = ypprot_err((long)resp->status);
    if (!err) {
        *key = copy_datum(resp->keydat.dptr, resp->keydat.dsize);
        *keylen = resp->keydat.dsize;
        *val = copy_datum(resp->valdat.dptr, resp->valdat.dsize);
        *vallen = resp->valdat.dsize;
        if (!*key || !*val) {
            free(*key);
            free(*val);
            err = YPERR_RESRC;
        }
    }
    xdr_free((xdrproc_t)xdr_ypresp_key_val, resp);
    return err;
}

/* Get the first entry of the map. Return 0 or an error code. */
int
yp_first(char *domain, char *map, char **key, int *keylen, char **val, int *vallen)
{
    struct ypreq_nokey req;
    struct ypresp_key_val resp;
    int err;
    if (check_name(map, YPMAXMAP) || !key || !keylen || !val || !vallen)
        return YPERR_BADARGS;
    req.domain = domain;
    req.map = map;
    memset(&resp, 0, sizeof resp);
    err = yp_call(domain, YPPROC_FIRST, (xdrproc_t)xdr_ypreq_nokey, &req,
                  (xdrproc_t)xdr_ypresp_key_val, &resp);
    return err ? err : copy_key_val(&resp, key, keylen, val, vallen);
}

/* Get the entry after the key inkey in the map. Return 0 or an error
 * code (YPERR_NOMORE after the last entry). */
int
yp_next(char *domain, char *map, char *inkey, int inkeylen, char **outkey, int *outkeylen,
        char **val, int *vallen)
{
    struct ypreq_key req;
    struct ypresp_key_val resp;
    int err;
    if (check_name(map, YPMAXMAP) || !inkey || inkeylen <= 0 || !outkey || !outkeylen || !val ||
        !vallen)
        return YPERR_BADARGS;
    req.domain = domain;
    req.map = map;
    req.keydat.dptr = inkey;
    req.keydat.dsize = inkeylen;
    memset(&resp, 0, sizeof resp);
    err = yp_call(domain, YPPROC_NEXT, (xdrproc_t)xdr_ypreq_key, &req,
                  (xdrproc_t)xdr_ypresp_key_val, &resp);
    return err ? err : copy_key_val(&resp, outkey, outkeylen, val, vallen);
}

/* Get the name of the master server of the map. Return 0 or an error
 * code. */
int
yp_master(char *domain, char *map, char **master)
{
    struct ypreq_nokey req;
    struct ypresp_master resp;
    int err;
    if (check_name(map, YPMAXMAP) || !master)
        return YPERR_BADARGS;
    req.domain = domain;
    req.map = map;
    memset(&resp, 0, sizeof resp);
    err = yp_call(domain, YPPROC_MASTER, (xdrproc_t)xdr_ypreq_nokey, &req,
                  (xdrproc_t)xdr_ypresp_master, &resp);
    if (err)
        return err;
    err = ypprot_err((long)resp.status);
    if (!err) {
        *master = strdup(resp.master ? resp.master : "");
        if (!*master)
            err = YPERR_RESRC;
    }
    xdr_free((xdrproc_t)xdr_ypresp_master, &resp);
    return err;
}

/* Get the order number of the map. Return 0 or an error code. */
int
yp_order(char *domain, char *map, int *order)
{
    struct ypreq_nokey req;
    struct ypresp_order resp;
    int err;
    if (check_name(map, YPMAXMAP) || !order)
        return YPERR_BADARGS;
    req.domain = domain;
    req.map = map;
    memset(&resp, 0, sizeof resp);
    err = yp_call(domain, YPPROC_ORDER, (xdrproc_t)xdr_ypreq_nokey, &req,
                  (xdrproc_t)xdr_ypresp_order, &resp);
    if (err)
        return err;
    err = ypprot_err((long)resp.status);
    if (!err)
        *order = (int)resp.ordernum;
    return err;
}

/* Get all the entries of the map over TCP, and call the function of
 * callback for each one. Return 0 or an error code. */
int
yp_all(char *domain, char *map, struct ypall_callback *callback)
{
    struct dom_binding *b;
    struct ypreq_nokey req;
    struct sockaddr_in addr;
    struct timeval tout = {120, 0};
    int sock = RPC_ANYSOCK, err;
    CLIENT *cl;
    if (check_name(map, YPMAXMAP) || !callback)
        return YPERR_BADARGS;
    err = do_bind(domain, &b);
    if (err)
        return err;
    addr = b->dom_server_addr;
    addr.sin_port = 0;
    cl = clnttcp_create(&addr, YPPROG, YPVERS, &sock, 0, 0);
    if (!cl)
        return YPERR_RPC;
    req.domain = domain;
    req.map = map;
    if (CLNT_CALL(cl, YPPROC_ALL, xdr_ypreq_nokey, &req, xdr_ypall, callback, tout) != RPC_SUCCESS)
        err = YPERR_RPC;
    CLNT_DESTROY(cl);
    return err;
}

/* Change the password entry newpw on the YP master of passwd.byname.
 * oldpass is the old password, not encrypted. Return 0 on success, or
 * a nonzero value. */
int
yppasswd(char *oldpass, struct passwd *newpw)
{
    struct yppasswd args;
    struct timeval tout = {25, 0};
    char *domain, *master = NULL;
    int status = 1;
    CLIENT *cl;
    if (yp_get_default_domain(&domain) || yp_master(domain, "passwd.byname", &master))
        return -1;
    cl = clnt_create(master, YPPASSWDPROG, YPPASSWDVERS, "udp");
    free(master);
    if (!cl)
        return -1;
    args.oldpass = oldpass;
    args.newpw = *newpw;
    if (CLNT_CALL(cl, YPPASSWDPROC_UPDATE, xdr_yppasswd, &args, xdr_int, &status, tout) !=
        RPC_SUCCESS)
        status = -1;
    CLNT_DESTROY(cl);
    return status;
}

/* Ask the rstat server on host if the host has disks. Return 1 if it
 * has, 0 if not, or -1 on failure. */
int
havedisk(char *host)
{
    struct timeval tout = {25, 0};
    long have = 0;
    CLIENT *cl = clnt_create(host, RSTATPROG, RSTATVERS_SWTCH, "udp");
    if (!cl)
        return -1;
    if (CLNT_CALL(cl, RSTATPROC_HAVEDISK, xdr_void, NULL, xdr_long, &have, tout) != RPC_SUCCESS)
        have = -1;
    CLNT_DESTROY(cl);
    return have > 0 ? 1 : (int)have;
}
