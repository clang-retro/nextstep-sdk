/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Checks the remote procedure calls of libsys: the XDR functions of the
 * messages and the port mapper, AUTH_UNIX, the error messages, and calls
 * from the raw client to the raw server in the same process. Prints one
 * line per failure and a summary.
 */
#include <rpc/pmap_clnt.h>
#include <rpc/pmap_rmt.h>
#include <rpc/rpc.h>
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

/* Run the checks and print the summary. Return the number of failures. */
int
main(void)
{
    check_messages();
    check_pmap();
    check_raw();
    check_messages_text();
    printf("rpctest: %d checks, %d failures\n", checks, failures);
    return failures;
}
