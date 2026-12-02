/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Checks the remote procedure calls of libsys: the XDR functions of the
 * messages and the port mapper, AUTH_UNIX, the error messages, and calls
 * from the raw client to the raw server in the same process. Prints one
 * line per failure and a summary. It also examines the XDR functions of
 * the RPC services and of YP.
 */
#include <rpc/key_prot.h>
#include <rpc/pmap_clnt.h>
#include <rpc/pmap_rmt.h>
#include <rpc/rpc.h>
#include <rpcsvc/bootparam.h>
#include <rpcsvc/mount.h>
#include <rpcsvc/nlm_prot.h>
#include <rpcsvc/rex.h>
#include <rpcsvc/rquota.h>
#include <rpcsvc/rstat.h>
#include <rpcsvc/rusers.h>
#include <rpcsvc/sm_inter.h>
#include <rpcsvc/yp_prot.h>
#include <rpcsvc/ypclnt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int failures, checks;
#define CHECK(c)                                                                                   \
    do {                                                                                           \
        ++checks;                                                                                  \
        if (!(c)) {                                                                                \
            ++failures;                                                                            \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                            \
        }                                                                                          \
    } while (0)

#define TESTPROG 0x20000099UL

/* Two integers to add. */
struct pair {
    int a, b;
};

/* Encode or decode a pair. */
static bool_t
xdr_pair(XDR *xdrs, struct pair *p)
{
    return xdr_int(xdrs, &p->a) && xdr_int(xdrs, &p->b);
}

static int last_uid = -1;
static char last_name[64];

/* The service: procedure 1 adds two integers, procedure 2 returns the
 * length of a string, procedure 3 returns the user ID of the caller. */
static void
dispatch(struct svc_req *rq, SVCXPRT *xprt)
{
    struct pair p;
    char *s = NULL;
    int result;
    switch (rq->rq_proc) {
    case NULLPROC:
        svc_sendreply(xprt, (xdrproc_t)xdr_void, NULL);
        return;
    case 1:
        if (!svc_getargs(xprt, xdr_pair, &p)) {
            svcerr_decode(xprt);
            return;
        }
        result = p.a + p.b;
        svc_sendreply(xprt, (xdrproc_t)xdr_int, (caddr_t)&result);
        return;
    case 2:
        if (!svc_getargs(xprt, xdr_wrapstring, &s)) {
            svcerr_decode(xprt);
            return;
        }
        result = (int)strlen(s);
        strncpy(last_name, s, sizeof last_name - 1);
        svc_freeargs(xprt, xdr_wrapstring, &s);
        svc_sendreply(xprt, (xdrproc_t)xdr_int, (caddr_t)&result);
        return;
    case 3:
        if (rq->rq_cred.oa_flavor != AUTH_UNIX) {
            svcerr_weakauth(xprt);
            return;
        }
        last_uid = ((struct authunix_parms *)rq->rq_clntcred)->aup_uid;
        strncpy(last_name, ((struct authunix_parms *)rq->rq_clntcred)->aup_machname,
                sizeof last_name - 1);
        svc_sendreply(xprt, (xdrproc_t)xdr_int, (caddr_t)&last_uid);
        return;
    }
    svcerr_noproc(xprt);
}

/* Check the XDR functions of the messages and of AUTH_UNIX. */
static void
check_messages(void)
{
    static const unsigned char head[] = {0,    0,    0, 7, 0, 0, 0, 0, 0, 0, 0, 2, 0, 1,
                                         0x86, 0xa0, 0, 0, 0, 2, 0, 0, 0, 3, 0, 0, 0, 1};
    int gids[2] = {5, 6};
    char buf[512];
    struct rpc_msg msg, out;
    struct authunix_parms parms;
    AUTH *auth = authunix_create("nexthost", 100, 20, 2, gids);
    XDR xdrs;

    CHECK(auth != NULL && auth->ah_cred.oa_flavor == AUTH_UNIX);
    memset(&parms, 0, sizeof parms);
    xdrmem_create(&xdrs, auth->ah_cred.oa_base, auth->ah_cred.oa_length, XDR_DECODE);
    CHECK(xdr_authunix_parms(&xdrs, &parms));
    CHECK(parms.aup_uid == 100 && parms.aup_gid == 20 && parms.aup_len == 2);
    CHECK(parms.aup_gids && parms.aup_gids[1] == 6 && !strcmp(parms.aup_machname, "nexthost"));
    xdrs.x_op = XDR_FREE;
    xdr_authunix_parms(&xdrs, &parms);

    memset(&msg, 0, sizeof msg);
    msg.rm_xid = 7;
    msg.rm_direction = CALL;
    msg.rm_call.cb_rpcvers = RPC_MSG_VERSION;
    msg.rm_call.cb_prog = PMAPPROG;
    msg.rm_call.cb_vers = 2;
    msg.rm_call.cb_proc = PMAPPROC_GETPORT;
    msg.rm_call.cb_cred = auth->ah_cred;
    msg.rm_call.cb_verf = _null_auth;
    xdrmem_create(&xdrs, buf, sizeof buf, XDR_ENCODE);
    CHECK(xdr_callmsg(&xdrs, &msg));
    CHECK(!memcmp(buf, head, sizeof head));
    CHECK(XDR_GETPOS(&xdrs) == 28 + 4 + auth->ah_cred.oa_length + 8);
    memset(&out, 0, sizeof out);
    xdrmem_create(&xdrs, buf, sizeof buf, XDR_DECODE);
    CHECK(xdr_callmsg(&xdrs, &out));
    CHECK(out.rm_xid == 7 && out.rm_call.cb_prog == PMAPPROG && out.rm_call.cb_proc == 3);
    CHECK(out.rm_call.cb_cred.oa_length == auth->ah_cred.oa_length);
    CHECK(!memcmp(out.rm_call.cb_cred.oa_base, auth->ah_cred.oa_base, auth->ah_cred.oa_length));
    xdrs.x_op = XDR_FREE;
    xdr_callmsg(&xdrs, &out);
    AUTH_DESTROY(auth);

    /* A rejected reply. */
    {
        struct rpc_err err;
        memset(&msg, 0, sizeof msg);
        msg.rm_xid = 9;
        msg.rm_direction = REPLY;
        msg.rm_reply.rp_stat = MSG_DENIED;
        msg.rjcted_rply.rj_stat = AUTH_ERROR;
        msg.rjcted_rply.rj_why = AUTH_TOOWEAK;
        xdrmem_create(&xdrs, buf, sizeof buf, XDR_ENCODE);
        CHECK(xdr_replymsg(&xdrs, &msg) && XDR_GETPOS(&xdrs) == 20);
        memset(&out, 0, sizeof out);
        xdrmem_create(&xdrs, buf, sizeof buf, XDR_DECODE);
        CHECK(xdr_replymsg(&xdrs, &out));
        _seterr_reply(&out, &err);
        CHECK(err.re_status == RPC_AUTHERROR && err.re_why == AUTH_TOOWEAK);
    }
}

/* Check the XDR functions of the port mapper. */
static void
check_pmap(void)
{
    struct pmaplist second = {{100003, 2, IPPROTO_UDP, 2049}, NULL};
    struct pmaplist first = {{100000, 2, IPPROTO_TCP, 111}, &second};
    struct pmaplist *list = &first, *got = NULL;
    struct rmtcallargs a;
    struct pair p = {3, 4};
    char buf[256];
    XDR xdrs;
    u_long v;

    xdrmem_create(&xdrs, buf, sizeof buf, XDR_ENCODE);
    CHECK(xdr_pmaplist(&xdrs, &list) && XDR_GETPOS(&xdrs) == 2 * (4 + 16) + 4);
    xdrmem_create(&xdrs, buf, sizeof buf, XDR_DECODE);
    CHECK(xdr_pmaplist(&xdrs, &got) && got != NULL);
    CHECK(got && got->pml_map.pm_port == 111 && got->pml_next &&
          got->pml_next->pml_map.pm_prog == 100003 && got->pml_next->pml_next == NULL);
    xdr_free((xdrproc_t)xdr_pmaplist, &got);
    CHECK(got == NULL);

    a.prog = TESTPROG;
    a.vers = 1;
    a.proc = 1;
    a.arglen = 0;
    a.args_ptr = (caddr_t)&p;
    a.xdr_args = (xdrproc_t)xdr_pair;
    xdrmem_create(&xdrs, buf, sizeof buf, XDR_ENCODE);
    CHECK(xdr_rmtcall_args(&xdrs, &a) && a.arglen == 8 && XDR_GETPOS(&xdrs) == 24);
    xdrmem_create(&xdrs, buf + 12, 4, XDR_DECODE);
    CHECK(xdr_u_long(&xdrs, &v) && v == 8);
}

/* Check calls from the raw client to the raw server. */
static void
check_raw(void)
{
    struct timeval tv = {10, 0};
    SVCXPRT *xprt = svcraw_create();
    struct pair p = {40, 2};
    struct rpc_err err;
    char *name = "nextstep";
    int result = 0, gids[1] = {0};
    CLIENT *cl;

    CHECK(xprt != NULL);
    CHECK(svc_register(xprt, TESTPROG, 1, dispatch, 0));
    CHECK(svc_register(xprt, TESTPROG, 3, dispatch, 0));
    cl = clntraw_create(TESTPROG, 1);
    CHECK(cl != NULL);
    CHECK(clnt_call(cl, NULLPROC, xdr_void, NULL, xdr_void, NULL, tv) == RPC_SUCCESS);
    CHECK(clnt_call(cl, 1, xdr_pair, &p, xdr_int, &result, tv) == RPC_SUCCESS && result == 42);
    CHECK(clnt_call(cl, 2, xdr_wrapstring, &name, xdr_int, &result, tv) == RPC_SUCCESS &&
          result == 8 && !strcmp(last_name, "nextstep"));
    CHECK(clnt_call(cl, 9, xdr_void, NULL, xdr_void, NULL, tv) == RPC_PROCUNAVAIL);
    CHECK(clnt_call(cl, 3, xdr_void, NULL, xdr_int, &result, tv) == RPC_AUTHERROR);

    cl->cl_auth = authunix_create("client", 1234, 5, 1, gids);
    CHECK(clnt_call(cl, 3, xdr_void, NULL, xdr_int, &result, tv) == RPC_SUCCESS && result == 1234 &&
          last_uid == 1234 && !strcmp(last_name, "client"));
    AUTH_DESTROY(cl->cl_auth);

    cl = clntraw_create(TESTPROG, 2);
    CHECK(clnt_call(cl, 1, xdr_pair, &p, xdr_int, &result, tv) == RPC_PROGVERSMISMATCH);
    cl = clntraw_create(TESTPROG + 1, 1);
    CHECK(clnt_call(cl, 1, xdr_pair, &p, xdr_int, &result, tv) == RPC_PROGUNAVAIL);

    svc_unregister(TESTPROG, 3);
    cl = clntraw_create(TESTPROG, 3);
    CHECK(clnt_call(cl, 1, xdr_pair, &p, xdr_int, &result, tv) == RPC_PROGVERSMISMATCH);
    CLNT_GETERR(cl, &err);
    CHECK(!clnt_control(cl, CLGET_TIMEOUT, &tv));
    CLNT_DESTROY(cl);
}

/* Check the error messages. */
static void
check_messages_text(void)
{
    CHECK(!strcmp(clnt_sperrno(RPC_TIMEDOUT), "RPC: Timed out"));
    CHECK(!strcmp(clnt_sperrno(RPC_PROGNOTREGISTERED), "RPC: Program not registered"));
    rpc_createerr.cf_stat = RPC_PMAPFAILURE;
    rpc_createerr.cf_error.re_status = RPC_TIMEDOUT;
    CHECK(!strcmp(clnt_spcreateerror("x"), "x: RPC: Port mapper failure - RPC: Timed out"));
    rpc_createerr.cf_stat = RPC_UNKNOWNHOST;
    CHECK(!strcmp(clnt_spcreateerror("y"), "y: RPC: Unknown host"));
    CHECK(clnt_create("no-such-host.invalid", TESTPROG, 1, "udp") == NULL &&
          rpc_createerr.cf_stat == RPC_UNKNOWNHOST);
    CHECK(authnone_create()->ah_cred.oa_flavor == AUTH_NONE);
}

static char xbuf[4096];

/* Encode in with proc, decode the data into out with proc, and return
 * the size of the encoded data, or -1. */
static int
roundtrip(xdrproc_t proc, void *in, void *out)
{
    XDR xdrs;
    int n;
    xdrmem_create(&xdrs, xbuf, sizeof xbuf, XDR_ENCODE);
    if (!(*proc)(&xdrs, in))
        return -1;
    n = (int)XDR_GETPOS(&xdrs);
    xdrmem_create(&xdrs, xbuf, (u_int)n, XDR_DECODE);
    if (!(*proc)(&xdrs, out))
        return -1;
    return XDR_GETPOS(&xdrs) == (u_int)n ? n : -1;
}

static int ypall_count, ypall_last;

/* Count the entries of yp_all. Stop at the key "stop". */
static int
ypall_entry(int status, char *key, int keylen, char *val, int vallen, char *data)
{
    (void)val;
    (void)vallen;
    (void)data;
    ypall_last = status;
    if (status != 1)
        return 1;
    ypall_count++;
    return keylen == 4 && !memcmp(key, "stop", 4);
}

/* Check the XDR functions of the RPC services and of YP. */
static void
check_services(void)
{
    XDR xdrs;

    /* Mount protocol. */
    {
        struct fhstatus in, out;
        struct mountlist m2 = {"hostb", "/b", NULL}, m1 = {"hosta", "/a", &m2};
        struct mountlist *ml = &m1, *got = NULL;
        struct groups g = {"staff", NULL};
        struct exports e = {0, "/export", &g, NULL, 0, 0}, *ep = &e, *eg = NULL;
        memset(&in, 0, sizeof in);
        memset(&out, 0, sizeof out);
        memset(in.fhs_fh.fh_data, 0x5a, sizeof in.fhs_fh.fh_data);
        CHECK(roundtrip((xdrproc_t)xdr_fhstatus, &in, &out) == 4 + NFS_FHSIZE);
        CHECK(out.fhs_fh.fh_data[31] == 0x5a);
        in.fhs_status = 13;
        CHECK(roundtrip((xdrproc_t)xdr_fhstatus, &in, &out) == 4 && out.fhs_status == 13);
        CHECK(roundtrip((xdrproc_t)xdr_mountlist, &ml, &got) == 2 * (4 + 12 + 8) + 4);
        CHECK(got && !strcmp(got->ml_name, "hosta") && got->ml_nxt &&
              !strcmp(got->ml_nxt->ml_path, "/b") && !got->ml_nxt->ml_nxt);
        xdr_free((xdrproc_t)xdr_mountlist, &got);
        CHECK(got == NULL);
        CHECK(roundtrip((xdrproc_t)xdr_exports, &ep, &eg) > 0);
        CHECK(eg && !strcmp(eg->ex_name, "/export") && eg->ex_groups &&
              !strcmp(eg->ex_groups->g_name, "staff") && !eg->ex_next);
        xdr_free((xdrproc_t)xdr_exports, &eg);
    }

    /* Boot parameters, quota, statistics. */
    {
        bp_whoami_res in, out;
        struct getquota_rslt qi, qo;
        struct statstime si, so;
        memset(&in, 0, sizeof in);
        memset(&out, 0, sizeof out);
        in.client_name = "cube";
        in.domain_name = "lab";
        in.router_address.address_type = IP_ADDR_TYPE;
        in.router_address.bp_address.ip_addr.impno = 7;
        CHECK(roundtrip((xdrproc_t)xdr_bp_whoami_res, &in, &out) == 8 + 8 + 4 + 16);
        CHECK(!strcmp(out.client_name, "cube") && out.router_address.bp_address.ip_addr.impno == 7);
        xdr_free((xdrproc_t)xdr_bp_whoami_res, &out);
        memset(&qi, 0, sizeof qi);
        memset(&qo, 0, sizeof qo);
        qi.gqr_status = Q_OK;
        qi.gqr_rquota.rq_bsize = 1024;
        qi.gqr_rquota.rq_ftimeleft = 99;
        CHECK(roundtrip((xdrproc_t)xdr_getquota_rslt, &qi, &qo) == 4 + 40);
        CHECK(qo.gqr_rquota.rq_bsize == 1024 && qo.gqr_rquota.rq_ftimeleft == 99);
        memset(&si, 0, sizeof si);
        memset(&so, 0, sizeof so);
        si.cp_time[3] = 33;
        si.avenrun[2] = 256;
        si.curtime.tv_usec = 5;
        CHECK(roundtrip((xdrproc_t)xdr_statstime, &si, &so) == 4 * (4 + 4 + 5 + 5 + 1 + 3 + 4));
        CHECK(so.cp_time[3] == 33 && so.avenrun[2] == 256 && so.curtime.tv_usec == 5);
    }

    /* Users, remote execution, status monitor. */
    {
        struct utmpidle u, *up = &u;
        struct utmpidlearr ai = {&up, 1}, ao = {NULL, 0};
        char *cmd[] = {"ls", "-l", NULL}, *env[] = {NULL};
        struct rex_start ri, ro;
        mon mi, mo;
        memset(&u, 0, sizeof u);
        memcpy(u.ui_utmp.ut_name, "root", 4);
        u.ui_idle = 60;
        CHECK(roundtrip((xdrproc_t)xdr_utmpidlearr, &ai, &ao) > 0);
        CHECK(ao.uia_cnt == 1 && !memcmp(ao.uia_arr[0]->ui_utmp.ut_name, "root", 4) &&
              ao.uia_arr[0]->ui_idle == 60);
        xdr_free((xdrproc_t)xdr_utmpidlearr, &ao);
        memset(&ri, 0, sizeof ri);
        memset(&ro, 0, sizeof ro);
        ri.rst_cmd = cmd;
        ri.rst_env = env;
        ri.rst_host = "h";
        ri.rst_fsname = "/";
        ri.rst_dirwithin = "tmp";
        ri.rst_port2 = 513;
        CHECK(roundtrip((xdrproc_t)xdr_rex_start, &ri, &ro) > 0);
        CHECK(ro.rst_cmd && !strcmp(ro.rst_cmd[1], "-l") && ro.rst_cmd[2] == NULL && ro.rst_env &&
              ro.rst_env[0] == NULL && ro.rst_port2 == 513);
        xdr_free((xdrproc_t)xdr_rex_start, &ro);
        memset(&mi, 0, sizeof mi);
        memset(&mo, 0, sizeof mo);
        mi.mon_id.mon_name = "peer";
        mi.mon_id.my_id.my_name = "me";
        mi.mon_id.my_id.my_proc = 4;
        mi.priv[15] = 9;
        CHECK(roundtrip((xdrproc_t)xdr_mon, &mi, &mo) == 8 + 8 + 12 + 16);
        CHECK(mo.mon_id.my_id.my_proc == 4 && mo.priv[15] == 9);
        xdr_free((xdrproc_t)xdr_mon, &mo);
    }

    /* Lock manager and key server. */
    {
        nlm_lockargs li, lo;
        cryptkeyres ki, ko;
        memset(&li, 0, sizeof li);
        memset(&lo, 0, sizeof lo);
        li.cookie.n_len = 3;
        li.cookie.n_bytes = "abc";
        li.alock.caller_name = "c";
        li.alock.l_len = 512;
        li.state = 2;
        CHECK(roundtrip((xdrproc_t)xdr_nlm_lockargs, &li, &lo) == 8 + 4 + 4 + 28 + 4 + 4);
        CHECK(lo.cookie.n_len == 3 && lo.alock.l_len == 512 && lo.state == 2);
        xdr_free((xdrproc_t)xdr_nlm_lockargs, &lo);
        memset(&ki, 0, sizeof ki);
        memset(&ko, 0, sizeof ko);
        ki.status = KEY_SUCCESS;
        ki.cryptkeyres_u.deskey.c[7] = 0x42;
        CHECK(roundtrip((xdrproc_t)xdr_cryptkeyres, &ki, &ko) == 12 &&
              ko.cryptkeyres_u.deskey.c[7] == 0x42);
        ki.status = KEY_NOSECRET;
        CHECK(roundtrip((xdrproc_t)xdr_cryptkeyres, &ki, &ko) == 4);
    }

    /* YP. */
    {
        static const unsigned char kv_wire[] = {0, 0, 0, 1, 0, 0, 0,   1,   'v', 0,
                                                0, 0, 0, 0, 0, 2, 'k', 'k', 0,   0};
        struct ypresp_key_val in, out;
        struct ypbind_resp bi, bo;
        struct ypmaplist l2 = {"hosts.byname", NULL}, l1 = {"passwd.byname", &l2};
        struct ypresp_maplist mi = {YP_TRUE, &l1}, mo = {0, NULL};
        struct ypall_callback cb = {ypall_entry, NULL};
        char *dom = NULL;
        u_long one = 1;
        bool_t more = TRUE, no = FALSE;
        int err;
        memset(&in, 0, sizeof in);
        memset(&out, 0, sizeof out);
        in.status = YP_TRUE;
        in.keydat.dptr = "kk";
        in.keydat.dsize = 2;
        in.valdat.dptr = "v";
        in.valdat.dsize = 1;
        CHECK(roundtrip((xdrproc_t)xdr_ypresp_key_val, &in, &out) == 20);
        CHECK(!memcmp(xbuf, kv_wire, sizeof kv_wire));
        CHECK(out.keydat.dsize == 2 && !memcmp(out.keydat.dptr, "kk", 2));
        xdr_free((xdrproc_t)xdr_ypresp_key_val, &out);
        memset(&bi, 0, sizeof bi);
        memset(&bo, 0, sizeof bo);
        bi.ypbind_status = YPBIND_SUCC_VAL;
        bi.ypbind_respbody.ypbind_bindinfo.ypbind_binding_addr.s_addr = htonl(0x0a000001);
        bi.ypbind_respbody.ypbind_bindinfo.ypbind_binding_port = htons(700);
        CHECK(roundtrip((xdrproc_t)xdr_ypbind_resp, &bi, &bo) == 4 + 4 + 4);
        CHECK(ntohs(bo.ypbind_respbody.ypbind_bindinfo.ypbind_binding_port) == 700 &&
              (unsigned char)xbuf[4] == 10);
        CHECK(roundtrip((xdrproc_t)xdr_ypresp_maplist, &mi, &mo) > 0);
        CHECK(mo.list && !strcmp(mo.list->ypml_name, "passwd.byname") && mo.list->ypml_next &&
              !strcmp(mo.list->ypml_next->ypml_name, "hosts.byname"));
        xdr_free((xdrproc_t)xdr_ypresp_maplist, &mo);

        /* The stream of YPPROC_ALL: two entries, then the end. */
        xdrmem_create(&xdrs, xbuf, sizeof xbuf, XDR_ENCODE);
        in.keydat.dptr = "aaaa";
        in.keydat.dsize = 4;
        CHECK(xdr_bool(&xdrs, &more) && xdr_ypresp_key_val(&xdrs, &in));
        in.keydat.dptr = "bbbb";
        CHECK(xdr_bool(&xdrs, &more) && xdr_ypresp_key_val(&xdrs, &in));
        CHECK(xdr_bool(&xdrs, &no));
        xdrmem_create(&xdrs, xbuf, sizeof xbuf, XDR_DECODE);
        CHECK(xdr_ypall(&xdrs, &cb) && ypall_count == 2 && ypall_last == 1);
        (void)one;

        CHECK(ypprot_err(YP_NOKEY) == YPERR_KEY && ypprot_err(YP_TRUE) == 0);
        CHECK(!strcmp(yperr_string(YPERR_NOMORE), "no more records in map database"));
        err = yp_get_default_domain(&dom);
        CHECK(err == 0 ? dom != NULL : err == YPERR_NODOM);
        CHECK(yp_match("dom", "", "k", 1, &dom, &err) == YPERR_BADARGS);
    }
}

/* Run the checks and print the summary. Return the number of failures. */
int
main(void)
{
    check_messages();
    check_pmap();
    check_raw();
    check_messages_text();
    check_services();
    printf("rpctest: %d checks, %d failures\n", checks, failures);
    return failures;
}
