/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The XDR functions of the Sun RPC services: mount, boot parameters,
 * Ethernet statistics, remote quota, remote statistics, remote users,
 * spray, remote execution, status monitor, YP password, key server and
 * the kernel and network lock managers.
 */
#include <rpc/key_prot.h>
#include <rpc/rpc.h>
#include <rpcsvc/bootparam.h>
#include <rpcsvc/ether.h>
#include <rpcsvc/klm_prot.h>
#include <rpcsvc/mount.h>
#include <rpcsvc/nlm_prot.h>
#include <rpcsvc/rex.h>
#include <rpcsvc/rquota.h>
#include <rpcsvc/rstat.h>
#include <rpcsvc/rusers.h>
#include <rpcsvc/sm_inter.h>
#include <rpcsvc/spray.h>
#include <rpcsvc/yppasswd.h>
#include <stdlib.h>
#include <string.h>

/* Encode or decode a vector of n integers. */
static bool_t
xdr_ints(XDR *xdrs, int *v, u_int n)
{
    return xdr_vector(xdrs, (char *)v, n, sizeof(int), (xdrproc_t)xdr_int);
}

/* Encode or decode a vector of n unsigned long values. */
static bool_t
xdr_u_longs(XDR *xdrs, u_long *v, u_int n)
{
    return xdr_vector(xdrs, (char *)v, n, sizeof(u_long), (xdrproc_t)xdr_u_long);
}

/* Encode or decode a time as seconds and microseconds. */
bool_t
xdr_timeval(XDR *xdrs, struct timeval *tv)
{
    long sec = (long)tv->tv_sec, usec = (long)tv->tv_usec;
    if (!xdr_long(xdrs, &sec) || !xdr_long(xdrs, &usec))
        return FALSE;
    tv->tv_sec = sec;
    tv->tv_usec = usec;
    return TRUE;
}

/* Mount protocol. */

/* Encode or decode a path of MNTPATHLEN characters or less. */
bool_t
xdr_path(XDR *xdrs, char **pathp)
{
    return xdr_string(xdrs, pathp, MNTPATHLEN);
}

/* Encode or decode a file handle of NFS_FHSIZE bytes. */
bool_t
xdr_fhandle(XDR *xdrs, fhandle_t *fhp)
{
    return xdr_opaque(xdrs, (char *)fhp, NFS_FHSIZE);
}

/* Encode or decode the result of MOUNTPROC_MNT. The file handle is
 * there only if the status is 0. */
bool_t
xdr_fhstatus(XDR *xdrs, struct fhstatus *fhsp)
{
    if (!xdr_int(xdrs, &fhsp->fhs_status))
        return FALSE;
    if (fhsp->fhs_status == 0)
        return xdr_fhandle(xdrs, &fhsp->fhs_fh);
    return TRUE;
}

/* Encode or decode one entry of the list of mounts. */
static bool_t
xdr_mountbody(XDR *xdrs, struct mountlist *ml)
{
    return xdr_string(xdrs, &ml->ml_name, MNTNAMLEN) && xdr_path(xdrs, &ml->ml_path);
}

/* Encode, decode or release a list of mounts. Each entry has a boolean
 * "more" before it. */
bool_t
xdr_mountlist(XDR *xdrs, struct mountlist **mlp)
{
    bool_t more;
    if (xdrs->x_op == XDR_FREE) {
        struct mountlist *ml = *mlp;
        while (ml) {
            struct mountlist *next = ml->ml_nxt;
            xdr_mountbody(xdrs, ml);
            free(ml);
            ml = next;
        }
        *mlp = NULL;
        return TRUE;
    }
    for (;;) {
        more = *mlp != NULL;
        if (!xdr_bool(xdrs, &more))
            return FALSE;
        if (!more)
            return TRUE;
        if (xdrs->x_op == XDR_DECODE) {
            *mlp = calloc(1, sizeof(struct mountlist));
            if (!*mlp)
                return FALSE;
        }
        if (!xdr_mountbody(xdrs, *mlp))
            return FALSE;
        mlp = &(*mlp)->ml_nxt;
    }
}

/* Encode, decode or release a list of groups. */
static bool_t
xdr_groups(XDR *xdrs, struct groups **gp)
{
    bool_t more;
    if (xdrs->x_op == XDR_FREE) {
        struct groups *g = *gp;
        while (g) {
            struct groups *next = g->g_next;
            xdr_string(xdrs, &g->g_name, MNTNAMLEN);
            free(g);
            g = next;
        }
        *gp = NULL;
        return TRUE;
    }
    for (;;) {
        more = *gp != NULL;
        if (!xdr_bool(xdrs, &more))
            return FALSE;
        if (!more)
            return TRUE;
        if (xdrs->x_op == XDR_DECODE) {
            *gp = calloc(1, sizeof(struct groups));
            if (!*gp)
                return FALSE;
        }
        if (!xdr_string(xdrs, &(*gp)->g_name, MNTNAMLEN))
            return FALSE;
        gp = &(*gp)->g_next;
    }
}

/* Encode, decode or release a list of exported directories. */
bool_t
xdr_exports(XDR *xdrs, struct exports **exp)
{
    bool_t more;
    if (xdrs->x_op == XDR_FREE) {
        struct exports *e = *exp;
        while (e) {
            struct exports *next = e->ex_next;
            xdr_path(xdrs, &e->ex_name);
            xdr_groups(xdrs, &e->ex_groups);
            free(e);
            e = next;
        }
        *exp = NULL;
        return TRUE;
    }
    for (;;) {
        more = *exp != NULL;
        if (!xdr_bool(xdrs, &more))
            return FALSE;
        if (!more)
            return TRUE;
        if (xdrs->x_op == XDR_DECODE) {
            *exp = calloc(1, sizeof(struct exports));
            if (!*exp)
                return FALSE;
        }
        if (!xdr_path(xdrs, &(*exp)->ex_name) || !xdr_groups(xdrs, &(*exp)->ex_groups))
            return FALSE;
        exp = &(*exp)->ex_next;
    }
}

/* Boot parameter protocol. */

/* Encode or decode a host name. */
bool_t
xdr_bp_machine_name_t(XDR *xdrs, bp_machine_name_t *objp)
{
    return xdr_string(xdrs, objp, MAX_MACHINE_NAME);
}

/* Encode or decode a path. */
bool_t
xdr_bp_path_t(XDR *xdrs, bp_path_t *objp)
{
    return xdr_string(xdrs, objp, MAX_PATH_LEN);
}

/* Encode or decode the name of a boot file. */
bool_t
xdr_bp_fileid_t(XDR *xdrs, bp_fileid_t *objp)
{
    return xdr_string(xdrs, objp, MAX_FILEID);
}

/* Encode or decode the four bytes of an internet address. */
bool_t
xdr_ip_addr_t(XDR *xdrs, ip_addr_t *objp)
{
    return xdr_char(xdrs, &objp->net) && xdr_char(xdrs, &objp->host) && xdr_char(xdrs, &objp->lh) &&
           xdr_char(xdrs, &objp->impno);
}

/* Encode or decode an address. Only IP_ADDR_TYPE has data. */
bool_t
xdr_bp_address(XDR *xdrs, bp_address *objp)
{
    if (!xdr_int(xdrs, &objp->address_type))
        return FALSE;
    if (objp->address_type == IP_ADDR_TYPE)
        return xdr_ip_addr_t(xdrs, &objp->bp_address.ip_addr);
    return FALSE;
}

/* Encode or decode the arguments of BOOTPARAMPROC_WHOAMI. */
bool_t
xdr_bp_whoami_arg(XDR *xdrs, bp_whoami_arg *objp)
{
    return xdr_bp_address(xdrs, &objp->client_address);
}

/* Encode or decode the result of BOOTPARAMPROC_WHOAMI. */
bool_t
xdr_bp_whoami_res(XDR *xdrs, bp_whoami_res *objp)
{
    return xdr_bp_machine_name_t(xdrs, &objp->client_name) &&
           xdr_bp_machine_name_t(xdrs, &objp->domain_name) &&
           xdr_bp_address(xdrs, &objp->router_address);
}

/* Encode or decode the arguments of BOOTPARAMPROC_GETFILE. */
bool_t
xdr_bp_getfile_arg(XDR *xdrs, bp_getfile_arg *objp)
{
    return xdr_bp_machine_name_t(xdrs, &objp->client_name) && xdr_bp_fileid_t(xdrs, &objp->file_id);
}

/* Encode or decode the result of BOOTPARAMPROC_GETFILE. */
bool_t
xdr_bp_getfile_res(XDR *xdrs, bp_getfile_res *objp)
{
    return xdr_bp_machine_name_t(xdrs, &objp->server_name) &&
           xdr_bp_address(xdrs, &objp->server_address) && xdr_bp_path_t(xdrs, &objp->server_path);
}

/* Ethernet statistics protocol. */

/* Encode or decode the totals of the network. */
bool_t
xdr_etherstat(XDR *xdrs, struct etherstat *es)
{
    return xdr_timeval(xdrs, &es->e_time) && xdr_u_long(xdrs, &es->e_bytes) &&
           xdr_u_long(xdrs, &es->e_packets) && xdr_u_long(xdrs, &es->e_bcast) &&
           xdr_u_longs(xdrs, es->e_size, NBUCKETS) && xdr_u_longs(xdrs, es->e_proto, NPROTOS);
}

/* Encode or decode the address and the count of one hash entry. */
bool_t
xdr_etherhbody(XDR *xdrs, struct etherhmem *hm)
{
    return xdr_int(xdrs, &hm->ht_addr) && xdr_u_int(xdrs, &hm->ht_cnt);
}

/* Encode, decode or release one list of hash entries. */
bool_t
xdr_etherhmem(XDR *xdrs, struct etherhmem **hp)
{
    bool_t more;
    if (xdrs->x_op == XDR_FREE) {
        struct etherhmem *h = *hp;
        while (h) {
            struct etherhmem *next = h->ht_nxt;
            free(h);
            h = next;
        }
        *hp = NULL;
        return TRUE;
    }
    for (;;) {
        more = *hp != NULL;
        if (!xdr_bool(xdrs, &more))
            return FALSE;
        if (!more)
            return TRUE;
        if (xdrs->x_op == XDR_DECODE) {
            *hp = calloc(1, sizeof(struct etherhmem));
            if (!*hp)
                return FALSE;
        }
        if (!xdr_etherhbody(xdrs, *hp))
            return FALSE;
        hp = &(*hp)->ht_nxt;
    }
}

/* Encode, decode or release a hash table of HASHSIZE lists. */
bool_t
xdr_etherhtable(XDR *xdrs, struct etherhmem **table)
{
    int i;
    for (i = 0; i < HASHSIZE; i++)
        if (!xdr_etherhmem(xdrs, &table[i]))
            return FALSE;
    return TRUE;
}

/* Encode or decode the packet counts for each address. On decode,
 * e_addrs must point to HASHSIZE pointers. */
bool_t
xdr_etheraddrs(XDR *xdrs, struct etheraddrs *ea)
{
    return xdr_timeval(xdrs, &ea->e_time) && xdr_u_long(xdrs, &ea->e_bytes) &&
           xdr_u_long(xdrs, &ea->e_packets) && xdr_u_long(xdrs, &ea->e_bcast) &&
           xdr_etherhtable(xdrs, ea->e_addrs);
}

/* Encode or decode an address and a mask. */
bool_t
xdr_addrmask(XDR *xdrs, struct addrmask *am)
{
    return xdr_int(xdrs, &am->a_addr) && xdr_int(xdrs, &am->a_mask);
}

/* Remote quota protocol. */

/* Encode or decode the arguments of the quota procedures. */
bool_t
xdr_getquota_args(XDR *xdrs, struct getquota_args *gq)
{
    return xdr_path(xdrs, &gq->gqa_pathp) && xdr_int(xdrs, &gq->gqa_uid);
}

/* Encode or decode the quota of a user. */
bool_t
xdr_rquota(XDR *xdrs, struct rquota *rq)
{
    return xdr_int(xdrs, &rq->rq_bsize) && xdr_bool(xdrs, &rq->rq_active) &&
           xdr_u_long(xdrs, &rq->rq_bhardlimit) && xdr_u_long(xdrs, &rq->rq_bsoftlimit) &&
           xdr_u_long(xdrs, &rq->rq_curblocks) && xdr_u_long(xdrs, &rq->rq_fhardlimit) &&
           xdr_u_long(xdrs, &rq->rq_fsoftlimit) && xdr_u_long(xdrs, &rq->rq_curfiles) &&
           xdr_u_long(xdrs, &rq->rq_btimeleft) && xdr_u_long(xdrs, &rq->rq_ftimeleft);
}

/* Encode or decode the result of the quota procedures. */
bool_t
xdr_getquota_rslt(XDR *xdrs, struct getquota_rslt *gr)
{
    if (!xdr_enum(xdrs, (enum_t *)&gr->gqr_status))
        return FALSE;
    if (gr->gqr_status == Q_OK)
        return xdr_rquota(xdrs, &gr->gqr_rquota);
    return TRUE;
}

/* Remote statistics protocol. */

/* Encode or decode the fields that all the versions of the statistics
 * have. The three structures start with the same fields. */
static bool_t
xdr_stats_common(XDR *xdrs, struct stats *s)
{
    return xdr_ints(xdrs, s->cp_time, CPUSTATES) && xdr_ints(xdrs, s->dk_xfer, DK_NDRIVE) &&
           xdr_u_int(xdrs, &s->v_pgpgin) && xdr_u_int(xdrs, &s->v_pgpgout) &&
           xdr_u_int(xdrs, &s->v_pswpin) && xdr_u_int(xdrs, &s->v_pswpout) &&
           xdr_u_int(xdrs, &s->v_intr) && xdr_int(xdrs, &s->if_ipackets) &&
           xdr_int(xdrs, &s->if_ierrors) && xdr_int(xdrs, &s->if_opackets) &&
           xdr_int(xdrs, &s->if_oerrors) && xdr_int(xdrs, &s->if_collisions);
}

/* Encode or decode the statistics of version 1. */
bool_t
xdr_stats(XDR *xdrs, struct stats *s)
{
    return xdr_stats_common(xdrs, s);
}

/* Encode or decode the statistics of version 2. */
bool_t
xdr_statsswtch(XDR *xdrs, struct statsswtch *s)
{
    return xdr_stats_common(xdrs, (struct stats *)s) && xdr_u_int(xdrs, &s->v_swtch) &&
           xdr_vector(xdrs, (char *)s->avenrun, 3, sizeof(long), (xdrproc_t)xdr_long) &&
           xdr_timeval(xdrs, &s->boottime);
}

/* Encode or decode the statistics of version 3. */
bool_t
xdr_statstime(XDR *xdrs, struct statstime *s)
{
    return xdr_statsswtch(xdrs, (struct statsswtch *)s) && xdr_timeval(xdrs, &s->curtime);
}

/* Remote users protocol. */

/* Encode or decode a login record. The strings are counted bytes. */
static bool_t
xdr_utmp(XDR *xdrs, struct utmp *up)
{
    char *p;
    u_int n;
    /* The strings are in the record. There is nothing to release. */
    if (xdrs->x_op == XDR_FREE)
        return TRUE;
    p = up->ut_line;
    n = sizeof up->ut_line;
    if (!xdr_bytes(xdrs, &p, &n, sizeof up->ut_line))
        return FALSE;
    p = up->ut_name;
    n = sizeof up->ut_name;
    if (!xdr_bytes(xdrs, &p, &n, sizeof up->ut_name))
        return FALSE;
    p = up->ut_host;
    n = sizeof up->ut_host;
    if (!xdr_bytes(xdrs, &p, &n, sizeof up->ut_host))
        return FALSE;
    return xdr_long(xdrs, &up->ut_time);
}

/* Encode or decode a pointer to a login record. */
static bool_t
xdr_utmpptr(XDR *xdrs, struct utmp **upp)
{
    return xdr_reference(xdrs, (char **)upp, sizeof(struct utmp), (xdrproc_t)xdr_utmp);
}

/* Encode or decode the users of version 1. */
bool_t
xdr_utmparr(XDR *xdrs, struct utmparr *ua)
{
    u_int n = (u_int)ua->uta_cnt;
    bool_t ok = xdr_array(xdrs, (char **)&ua->uta_arr, &n, MAXUSERS, sizeof(struct utmp *),
                          (xdrproc_t)xdr_utmpptr);
    ua->uta_cnt = (int)n;
    return ok;
}

/* Encode or decode a login record and its idle time. */
static bool_t
xdr_utmpidle(XDR *xdrs, struct utmpidle *ui)
{
    return xdr_utmp(xdrs, &ui->ui_utmp) && xdr_u_int(xdrs, &ui->ui_idle);
}

/* Encode or decode a pointer to a login record and its idle time. */
static bool_t
xdr_utmpidleptr(XDR *xdrs, struct utmpidle **uip)
{
    return xdr_reference(xdrs, (char **)uip, sizeof(struct utmpidle), (xdrproc_t)xdr_utmpidle);
}

/* Encode or decode the users of version 2. */
bool_t
xdr_utmpidlearr(XDR *xdrs, struct utmpidlearr *ua)
{
    u_int n = (u_int)ua->uia_cnt;
    bool_t ok = xdr_array(xdrs, (char **)&ua->uia_arr, &n, MAXUSERS, sizeof(struct utmpidle *),
                          (xdrproc_t)xdr_utmpidleptr);
    ua->uia_cnt = (int)n;
    return ok;
}

/* Spray protocol. */

/* Encode or decode the data of a spray packet. */
bool_t
xdr_sprayarr(XDR *xdrs, struct sprayarr *arr)
{
    u_int n = (u_int)arr->lnth;
    bool_t ok = xdr_bytes(xdrs, (char **)&arr->data, &n, SPRAYMAX);
    arr->lnth = (int)n;
    return ok;
}

/* Encode or decode the count of packets and the time. */
bool_t
xdr_spraycumul(XDR *xdrs, struct spraycumul *c)
{
    return xdr_u_int(xdrs, &c->counter) && xdr_timeval(xdrs, &c->clock);
}

/* Remote execution protocol. */

/* Encode, decode or release a NULL-terminated vector of strings. The
 * encoded form is the count and the strings. */
static bool_t
xdr_argv(XDR *xdrs, char ***argvp)
{
    char **argv = *argvp;
    u_int n = 0, i;
    if (xdrs->x_op != XDR_DECODE && argv)
        while (argv[n])
            n++;
    if (!xdr_u_int(xdrs, &n))
        return FALSE;
    if (xdrs->x_op == XDR_DECODE) {
        if (n > 1024)
            return FALSE;
        argv = calloc(n + 1, sizeof(char *));
        if (!argv)
            return FALSE;
        *argvp = argv;
    }
    for (i = 0; i < n; i++)
        if (!xdr_string(xdrs, &argv[i], 1024))
            return FALSE;
    if (xdrs->x_op == XDR_FREE && argv) {
        free(argv);
        *argvp = NULL;
    }
    return TRUE;
}

/* Encode or decode the arguments of REXPROC_START. */
bool_t
xdr_rex_start(XDR *xdrs, struct rex_start *rst)
{
    return xdr_argv(xdrs, &rst->rst_cmd) && xdr_string(xdrs, &rst->rst_host, 1024) &&
           xdr_string(xdrs, &rst->rst_fsname, 1024) &&
           xdr_string(xdrs, &rst->rst_dirwithin, 1024) && xdr_argv(xdrs, &rst->rst_env) &&
           xdr_u_short(xdrs, &rst->rst_port0) && xdr_u_short(xdrs, &rst->rst_port1) &&
           xdr_u_short(xdrs, &rst->rst_port2) && xdr_u_long(xdrs, &rst->rst_flags);
}

/* Encode or decode the result of REXPROC_START and REXPROC_WAIT. */
bool_t
xdr_rex_result(XDR *xdrs, struct rex_result *result)
{
    return xdr_int(xdrs, &result->rlt_stat) && xdr_string(xdrs, &result->rlt_message, 1024);
}

/* Encode or decode the terminal modes. */
bool_t
xdr_rex_ttymode(XDR *xdrs, struct rex_ttymode *mode)
{
    return xdr_char(xdrs, &mode->basic.sg_ispeed) && xdr_char(xdrs, &mode->basic.sg_ospeed) &&
           xdr_char(xdrs, &mode->basic.sg_erase) && xdr_char(xdrs, &mode->basic.sg_kill) &&
           xdr_short(xdrs, &mode->basic.sg_flags) && xdr_char(xdrs, &mode->more.t_intrc) &&
           xdr_char(xdrs, &mode->more.t_quitc) && xdr_char(xdrs, &mode->more.t_startc) &&
           xdr_char(xdrs, &mode->more.t_stopc) && xdr_char(xdrs, &mode->more.t_eofc) &&
           xdr_char(xdrs, &mode->more.t_brkc) && xdr_char(xdrs, &mode->yetmore.t_suspc) &&
           xdr_char(xdrs, &mode->yetmore.t_dsuspc) && xdr_char(xdrs, &mode->yetmore.t_rprntc) &&
           xdr_char(xdrs, &mode->yetmore.t_flushc) && xdr_char(xdrs, &mode->yetmore.t_werasc) &&
           xdr_char(xdrs, &mode->yetmore.t_lnextc) && xdr_u_long(xdrs, &mode->andmore);
}

/* Encode or decode the size of a terminal. */
bool_t
xdr_rex_ttysize(XDR *xdrs, struct rex_ttysize *size)
{
    return xdr_int(xdrs, &size->ts_lines) && xdr_int(xdrs, &size->ts_cols);
}

/* Status monitor protocol. */

/* Encode or decode the name of a host. */
bool_t
xdr_sm_name(XDR *xdrs, sm_name *objp)
{
    return xdr_string(xdrs, &objp->mon_name, SM_MAXSTRLEN);
}

/* Encode or decode the procedure to call on a change. */
bool_t
xdr_my_id(XDR *xdrs, my_id *objp)
{
    return xdr_string(xdrs, &objp->my_name, SM_MAXSTRLEN) && xdr_int(xdrs, &objp->my_prog) &&
           xdr_int(xdrs, &objp->my_vers) && xdr_int(xdrs, &objp->my_proc);
}

/* Encode or decode a host to monitor and the procedure to call. */
bool_t
xdr_mon_id(XDR *xdrs, mon_id *objp)
{
    return xdr_string(xdrs, &objp->mon_name, SM_MAXSTRLEN) && xdr_my_id(xdrs, &objp->my_id);
}

/* Encode or decode the arguments of SM_MON. */
bool_t
xdr_mon(XDR *xdrs, mon *objp)
{
    return xdr_mon_id(xdrs, &objp->mon_id) && xdr_opaque(xdrs, objp->priv, 16);
}

/* Encode or decode a state number. */
bool_t
xdr_sm_stat(XDR *xdrs, sm_stat *objp)
{
    return xdr_int(xdrs, &objp->state);
}

/* Encode or decode the result status. */
bool_t
xdr_res(XDR *xdrs, res *objp)
{
    return xdr_enum(xdrs, (enum_t *)objp);
}

/* Encode or decode the result of SM_STAT and SM_MON. */
bool_t
xdr_sm_stat_res(XDR *xdrs, sm_stat_res *objp)
{
    return xdr_res(xdrs, &objp->res_stat) && xdr_int(xdrs, &objp->state);
}

/* Encode or decode the message of a change of state. */
bool_t
xdr_status(XDR *xdrs, status *objp)
{
    return xdr_string(xdrs, &objp->mon_name, SM_MAXSTRLEN) && xdr_int(xdrs, &objp->state) &&
           xdr_opaque(xdrs, objp->priv, 16);
}

/* YP password protocol. */

/* Encode or decode a password entry. The struct passwd of picolibc has
 * no pw_passwd and no pw_gecos. Encode them as empty strings, and ignore
 * them on decode. Thus the server cannot get a new password from a
 * program that uses this SDK. */
static bool_t
xdr_passwd(XDR *xdrs, struct passwd *pw)
{
    char empty[1] = "";
    char *passwd = empty, *gecos = empty;
    int uid = (int)pw->pw_uid, gid = (int)pw->pw_gid;
    bool_t ok;
    if (xdrs->x_op == XDR_DECODE)
        passwd = gecos = NULL;
    ok = xdr_wrapstring(xdrs, &pw->pw_name) && xdr_wrapstring(xdrs, &passwd) &&
         xdr_int(xdrs, &uid) && xdr_int(xdrs, &gid) && xdr_wrapstring(xdrs, &gecos) &&
         xdr_wrapstring(xdrs, &pw->pw_dir) && xdr_wrapstring(xdrs, &pw->pw_shell);
    if (xdrs->x_op == XDR_DECODE) {
        free(passwd != empty ? passwd : NULL);
        free(gecos != empty ? gecos : NULL);
        pw->pw_uid = (uid_t)uid;
        pw->pw_gid = (gid_t)gid;
    }
    return ok;
}

/* Encode or decode the arguments of YPPASSWDPROC_UPDATE. */
bool_t
xdr_yppasswd(XDR *xdrs, struct yppasswd *yp)
{
    return xdr_wrapstring(xdrs, &yp->oldpass) && xdr_passwd(xdrs, &yp->newpw);
}

/* Key server protocol. */

/* Encode or decode the status of the key server. */
bool_t
xdr_keystatus(XDR *xdrs, keystatus *objp)
{
    return xdr_enum(xdrs, (enum_t *)objp);
}

/* Encode or decode a key of HEXKEYBYTES characters. */
bool_t
xdr_keybuf(XDR *xdrs, keybuf objp)
{
    return xdr_opaque(xdrs, objp, HEXKEYBYTES);
}

/* Encode or decode the network name of a user. */
bool_t
xdr_netnamestr(XDR *xdrs, netnamestr *objp)
{
    return xdr_string(xdrs, objp, MAXNETNAMELEN);
}

/* Encode or decode the arguments of KEY_ENCRYPT and KEY_DECRYPT. */
bool_t
xdr_cryptkeyarg(XDR *xdrs, cryptkeyarg *objp)
{
    return xdr_netnamestr(xdrs, &objp->remotename) && xdr_des_block(xdrs, &objp->deskey);
}

/* Encode or decode the result of KEY_ENCRYPT, KEY_DECRYPT and KEY_GEN. */
bool_t
xdr_cryptkeyres(XDR *xdrs, cryptkeyres *objp)
{
    if (!xdr_keystatus(xdrs, &objp->status))
        return FALSE;
    if (objp->status == KEY_SUCCESS)
        return xdr_des_block(xdrs, &objp->cryptkeyres_u.deskey);
    return TRUE;
}

/* Encode or decode UNIX credentials. */
bool_t
xdr_unixcred(XDR *xdrs, unixcred *objp)
{
    return xdr_int(xdrs, &objp->uid) && xdr_int(xdrs, &objp->gid) &&
           xdr_array(xdrs, (char **)&objp->gids.gids_val, &objp->gids.gids_len, MAXGIDS,
                     sizeof(int), (xdrproc_t)xdr_int);
}

/* Encode or decode the result of KEY_GETCRED. */
bool_t
xdr_getcredres(XDR *xdrs, getcredres *objp)
{
    if (!xdr_keystatus(xdrs, &objp->status))
        return FALSE;
    if (objp->status == KEY_SUCCESS)
        return xdr_unixcred(xdrs, &objp->getcredres_u.cred);
    return TRUE;
}

/* Kernel lock manager protocol. */

/* Encode or decode the status of the kernel lock manager. */
bool_t
xdr_klm_stats(XDR *xdrs, klm_stats *objp)
{
    return xdr_enum(xdrs, (enum_t *)objp);
}

/* Encode or decode a lock. */
bool_t
xdr_klm_lock(XDR *xdrs, klm_lock *objp)
{
    return xdr_string(xdrs, &objp->server_name, LM_MAXSTRLEN) && xdr_netobj(xdrs, &objp->fh) &&
           xdr_int(xdrs, &objp->pid) && xdr_u_int(xdrs, &objp->l_offset) &&
           xdr_u_int(xdrs, &objp->l_len);
}

/* Encode or decode the holder of a lock. */
bool_t
xdr_klm_holder(XDR *xdrs, klm_holder *objp)
{
    return xdr_bool(xdrs, &objp->exclusive) && xdr_int(xdrs, &objp->svid) &&
           xdr_u_int(xdrs, &objp->l_offset) && xdr_u_int(xdrs, &objp->l_len);
}

/* Encode or decode a status. */
bool_t
xdr_klm_stat(XDR *xdrs, klm_stat *objp)
{
    return xdr_klm_stats(xdrs, &objp->stat);
}

/* Encode or decode the result of KLM_TEST. */
bool_t
xdr_klm_testrply(XDR *xdrs, klm_testrply *objp)
{
    if (!xdr_klm_stats(xdrs, &objp->stat))
        return FALSE;
    if (objp->stat == klm_denied)
        return xdr_klm_holder(xdrs, &objp->klm_testrply_u.holder);
    return TRUE;
}

/* Encode or decode the arguments of KLM_LOCK and KLM_CANCEL. */
bool_t
xdr_klm_lockargs(XDR *xdrs, klm_lockargs *objp)
{
    return xdr_bool(xdrs, &objp->block) && xdr_bool(xdrs, &objp->exclusive) &&
           xdr_klm_lock(xdrs, &objp->alock);
}

/* Encode or decode the arguments of KLM_TEST. */
bool_t
xdr_klm_testargs(XDR *xdrs, klm_testargs *objp)
{
    return xdr_bool(xdrs, &objp->exclusive) && xdr_klm_lock(xdrs, &objp->alock);
}

/* Encode or decode the arguments of KLM_UNLOCK. */
bool_t
xdr_klm_unlockargs(XDR *xdrs, klm_unlockargs *objp)
{
    return xdr_klm_lock(xdrs, &objp->alock);
}

/* Network lock manager protocol. */

/* Encode or decode the status of the network lock manager. */
bool_t
xdr_nlm_stats(XDR *xdrs, nlm_stats *objp)
{
    return xdr_enum(xdrs, (enum_t *)objp);
}

/* Encode or decode the holder of a lock. */
bool_t
xdr_nlm_holder(XDR *xdrs, nlm_holder *objp)
{
    return xdr_bool(xdrs, &objp->exclusive) && xdr_int(xdrs, &objp->svid) &&
           xdr_netobj(xdrs, &objp->oh) && xdr_u_int(xdrs, &objp->l_offset) &&
           xdr_u_int(xdrs, &objp->l_len);
}

/* Encode or decode the result of NLM_TEST. */
bool_t
xdr_nlm_testrply(XDR *xdrs, nlm_testrply *objp)
{
    if (!xdr_nlm_stats(xdrs, &objp->stat))
        return FALSE;
    if (objp->stat == nlm_denied)
        return xdr_nlm_holder(xdrs, &objp->nlm_testrply_u.holder);
    return TRUE;
}

/* Encode or decode a status. */
bool_t
xdr_nlm_stat(XDR *xdrs, nlm_stat *objp)
{
    return xdr_nlm_stats(xdrs, &objp->stat);
}

/* Encode or decode a result with a cookie. */
bool_t
xdr_nlm_res(XDR *xdrs, nlm_res *objp)
{
    return xdr_netobj(xdrs, &objp->cookie) && xdr_nlm_stat(xdrs, &objp->stat);
}

/* Encode or decode the result of NLM_TEST with a cookie. */
bool_t
xdr_nlm_testres(XDR *xdrs, nlm_testres *objp)
{
    return xdr_netobj(xdrs, &objp->cookie) && xdr_nlm_testrply(xdrs, &objp->stat);
}

/* Encode or decode a lock. */
bool_t
xdr_nlm_lock(XDR *xdrs, nlm_lock *objp)
{
    return xdr_string(xdrs, &objp->caller_name, LM_MAXSTRLEN) && xdr_netobj(xdrs, &objp->fh) &&
           xdr_netobj(xdrs, &objp->oh) && xdr_int(xdrs, &objp->svid) &&
           xdr_u_int(xdrs, &objp->l_offset) && xdr_u_int(xdrs, &objp->l_len);
}

/* Encode or decode the arguments of NLM_LOCK. */
bool_t
xdr_nlm_lockargs(XDR *xdrs, nlm_lockargs *objp)
{
    return xdr_netobj(xdrs, &objp->cookie) && xdr_bool(xdrs, &objp->block) &&
           xdr_bool(xdrs, &objp->exclusive) && xdr_nlm_lock(xdrs, &objp->alock) &&
           xdr_bool(xdrs, &objp->reclaim) && xdr_int(xdrs, &objp->state);
}

/* Encode or decode the arguments of NLM_CANCEL. */
bool_t
xdr_nlm_cancargs(XDR *xdrs, nlm_cancargs *objp)
{
    return xdr_netobj(xdrs, &objp->cookie) && xdr_bool(xdrs, &objp->block) &&
           xdr_bool(xdrs, &objp->exclusive) && xdr_nlm_lock(xdrs, &objp->alock);
}

/* Encode or decode the arguments of NLM_TEST. */
bool_t
xdr_nlm_testargs(XDR *xdrs, nlm_testargs *objp)
{
    return xdr_netobj(xdrs, &objp->cookie) && xdr_bool(xdrs, &objp->exclusive) &&
           xdr_nlm_lock(xdrs, &objp->alock);
}

/* Encode or decode the arguments of NLM_UNLOCK. */
bool_t
xdr_nlm_unlockargs(XDR *xdrs, nlm_unlockargs *objp)
{
    return xdr_netobj(xdrs, &objp->cookie) && xdr_nlm_lock(xdrs, &objp->alock);
}

/* Encode or decode a share mode. */
bool_t
xdr_fsh_mode(XDR *xdrs, fsh_mode *objp)
{
    return xdr_enum(xdrs, (enum_t *)objp);
}

/* Encode or decode a share access. */
bool_t
xdr_fsh_access(XDR *xdrs, fsh_access *objp)
{
    return xdr_enum(xdrs, (enum_t *)objp);
}

/* Encode or decode a share reservation. */
bool_t
xdr_nlm_share(XDR *xdrs, nlm_share *objp)
{
    return xdr_string(xdrs, &objp->caller_name, LM_MAXSTRLEN) && xdr_netobj(xdrs, &objp->fh) &&
           xdr_netobj(xdrs, &objp->oh) && xdr_fsh_mode(xdrs, &objp->mode) &&
           xdr_fsh_access(xdrs, &objp->access);
}

/* Encode or decode the arguments of NLM_SHARE and NLM_UNSHARE. */
bool_t
xdr_nlm_shareargs(XDR *xdrs, nlm_shareargs *objp)
{
    return xdr_netobj(xdrs, &objp->cookie) && xdr_nlm_share(xdrs, &objp->share) &&
           xdr_bool(xdrs, &objp->reclaim);
}

/* Encode or decode the result of NLM_SHARE and NLM_UNSHARE. */
bool_t
xdr_nlm_shareres(XDR *xdrs, nlm_shareres *objp)
{
    return xdr_netobj(xdrs, &objp->cookie) && xdr_nlm_stats(xdrs, &objp->stat) &&
           xdr_int(xdrs, &objp->sequence);
}

/* Encode or decode the arguments of NLM_FREE_ALL. */
bool_t
xdr_nlm_notify(XDR *xdrs, nlm_notify *objp)
{
    return xdr_string(xdrs, &objp->name, MAXNAMELEN) && xdr_long(xdrs, &objp->state);
}
