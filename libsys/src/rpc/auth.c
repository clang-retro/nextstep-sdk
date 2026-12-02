/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The authentication of remote procedure calls: AUTH_NONE and AUTH_UNIX
 * on the client side, and _authenticate on the server side.
 */
#include <rpc/rpc.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <unistd.h>

/* Encode or decode UNIX credentials. */
bool_t
xdr_authunix_parms(XDR *xdrs, struct authunix_parms *p)
{
    return xdr_u_long(xdrs, &p->aup_time) && xdr_string(xdrs, &p->aup_machname, MAX_MACHINE_NAME) &&
           xdr_int(xdrs, &p->aup_uid) && xdr_int(xdrs, &p->aup_gid) &&
           xdr_array(xdrs, (char **)&p->aup_gids, &p->aup_len, NGRPS, sizeof(int),
                     (xdrproc_t)xdr_int);
}

/* Do nothing (the next verifier of AUTH_NONE and AUTH_UNIX). */
static void
auth_nextverf_none(AUTH *auth)
{
    (void)auth;
}

/* Accept each verifier. */
static int
auth_validate_any(AUTH *auth, struct opaque_auth *verf)
{
    (void)auth;
    (void)verf;
    return TRUE;
}

/* Encode the credentials and the verifier of auth. */
static int
auth_marshal_opaque(AUTH *auth, XDR *xdrs)
{
    return xdr_opaque_auth(xdrs, &auth->ah_cred) && xdr_opaque_auth(xdrs, &auth->ah_verf);
}

/* AUTH_NONE has nothing to refresh. */
static int
auth_refresh_none(AUTH *auth)
{
    (void)auth;
    return FALSE;
}

/* The handle of AUTH_NONE is static. Do nothing. */
static void
auth_destroy_none(AUTH *auth)
{
    (void)auth;
}

static const struct auth_ops none_ops = {auth_nextverf_none, auth_marshal_opaque, auth_validate_any,
                                         auth_refresh_none, auth_destroy_none};

/* Return the handle of AUTH_NONE (no credentials). */
AUTH *
authnone_create(void)
{
    static AUTH none;
    none.ah_cred = _null_auth;
    none.ah_verf = _null_auth;
    none.ah_ops = &none_ops;
    return &none;
}

/* The private data of an AUTH_UNIX handle. */
struct unix_private {
    struct authunix_parms parms;
    char machname[MAX_MACHINE_NAME + 1];
    int gids[NGRPS];
    char cred[MAX_AUTH_BYTES];
};

/* Encode the credentials of auth again, with the current time. Return
 * TRUE if they fit. */
static int
unix_encode(AUTH *auth)
{
    struct unix_private *p = (struct unix_private *)auth->ah_private;
    struct timeval now;
    XDR xdrs;
    gettimeofday(&now, NULL);
    p->parms.aup_time = (u_long)now.tv_sec;
    xdrmem_create(&xdrs, p->cred, MAX_AUTH_BYTES, XDR_ENCODE);
    if (!xdr_authunix_parms(&xdrs, &p->parms))
        return FALSE;
    auth->ah_cred.oa_flavor = AUTH_UNIX;
    auth->ah_cred.oa_base = p->cred;
    auth->ah_cred.oa_length = XDR_GETPOS(&xdrs);
    return TRUE;
}

/* Make the credentials again with a new time. */
static int
unix_refresh(AUTH *auth)
{
    return unix_encode(auth);
}

/* Release an AUTH_UNIX handle. */
static void
unix_destroy(AUTH *auth)
{
    free(auth->ah_private);
    free(auth);
}

static const struct auth_ops unix_ops = {auth_nextverf_none, auth_marshal_opaque, auth_validate_any,
                                         unix_refresh, unix_destroy};

/* Make an AUTH_UNIX handle with the host name machname, the user uid,
 * the group gid and the len groups in aup_gids. Return NULL if there is
 * no memory. */
AUTH *
authunix_create(char *machname, int uid, int gid, int len, int *aup_gids)
{
    AUTH *auth = calloc(1, sizeof(AUTH));
    struct unix_private *p = calloc(1, sizeof(struct unix_private));
    if (!auth || !p) {
        free(auth);
        free(p);
        return NULL;
    }
    if (len > NGRPS)
        len = NGRPS;
    if (len < 0)
        len = 0;
    strncpy(p->machname, machname ? machname : "", MAX_MACHINE_NAME);
    memcpy(p->gids, aup_gids, (size_t)len * sizeof(int));
    p->parms.aup_machname = p->machname;
    p->parms.aup_uid = uid;
    p->parms.aup_gid = gid;
    p->parms.aup_len = (u_int)len;
    p->parms.aup_gids = p->gids;
    auth->ah_ops = &unix_ops;
    auth->ah_private = (caddr_t)p;
    auth->ah_verf = _null_auth;
    if (!unix_encode(auth)) {
        unix_destroy(auth);
        return NULL;
    }
    return auth;
}

/* Make an AUTH_UNIX handle for this process: the host name, the
 * effective user and group, and the groups. */
AUTH *
authunix_create_default(void)
{
    char name[MAX_MACHINE_NAME + 1];
    gid_t groups[NGRPS];
    int gids[NGRPS];
    int n, i;
    if (gethostname(name, sizeof name) < 0)
        name[0] = '\0';
    name[MAX_MACHINE_NAME] = '\0';
    n = getgroups(NGRPS, groups);
    if (n < 0)
        n = 0;
    for (i = 0; i < n; i++)
        gids[i] = (int)groups[i];
    return authunix_create(name, (int)geteuid(), (int)getegid(), n, gids);
}

/* The size of the decoded UNIX credentials in rq_clntcred. */
struct unix_area {
    struct authunix_parms parms;
    char machname[MAX_MACHINE_NAME + 1];
    int gids[NGRPS];
};

/* Decode the UNIX credentials of the request into rq_clntcred. */
static enum auth_stat
svc_auth_unix(struct svc_req *rqst, struct rpc_msg *msg)
{
    struct unix_area *area = (struct unix_area *)rqst->rq_clntcred;
    XDR xdrs;
    enum auth_stat stat = AUTH_OK;
    area->parms.aup_machname = area->machname;
    area->parms.aup_gids = area->gids;
    xdrmem_create(&xdrs, msg->rm_call.cb_cred.oa_base, msg->rm_call.cb_cred.oa_length, XDR_DECODE);
    if (!xdr_authunix_parms(&xdrs, &area->parms))
        stat = AUTH_BADCRED;
    XDR_DESTROY(&xdrs);
    return stat;
}

/* Examine the credentials of the request msg. Set the verifier of the
 * reply to AUTH_NONE. Return AUTH_OK, or the reason of the failure.
 * rq_clntcred must point to an area of 400 bytes or more. */
enum auth_stat
_authenticate(struct svc_req *rqst, struct rpc_msg *msg)
{
    rqst->rq_cred = msg->rm_call.cb_cred;
    rqst->rq_xprt->xp_verf.oa_flavor = _null_auth.oa_flavor;
    rqst->rq_xprt->xp_verf.oa_length = 0;
    switch (rqst->rq_cred.oa_flavor) {
    case AUTH_NULL:
        return AUTH_OK;
    case AUTH_UNIX:
        return svc_auth_unix(rqst, msg);
    case AUTH_SHORT:
        return AUTH_REJECTEDCRED;
    }
    return AUTH_REJECTEDCRED;
}
