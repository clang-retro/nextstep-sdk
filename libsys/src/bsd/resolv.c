/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The domain name system resolver of 4.3BSD: res_init, res_mkquery,
 * res_send, res_query, res_search, dn_comp, dn_expand, dn_skipname and
 * the print functions p_cdname, p_rr, p_type and p_class.
 *
 * The message format is the format of RFC 1035. res_send sends the
 * query over UDP to each name server in turn, and uses TCP if the
 * answer is truncated or if RES_USEVC is set.
 */
#include <arpa/inet.h>
#include <arpa/nameser.h>
#include <ctype.h>
#include <errno.h>
#include <netdb.h>
#include <netinet/in.h>
#include <resolv.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

struct state _res = {
    RES_TIMEOUT,
    4,
    RES_DEFAULT,
    1,
};

/* Read a 16-bit value in network byte order. */
unsigned short
_getshort(const unsigned char *cp)
{
    return (unsigned short)(cp[0] << 8 | cp[1]);
}

/* Read a 32-bit value in network byte order. */
unsigned long
_getlong(const unsigned char *cp)
{
    return (unsigned long)cp[0] << 24 | (unsigned long)cp[1] << 16 | (unsigned long)cp[2] << 8 |
           cp[3];
}

/* Write a 16-bit value in network byte order. */
void
putshort(unsigned short s, unsigned char *cp)
{
    cp[0] = (unsigned char)(s >> 8);
    cp[1] = (unsigned char)s;
}

/* Write a 32-bit value in network byte order. */
void
putlong(unsigned long l, unsigned char *cp)
{
    cp[0] = (unsigned char)(l >> 24);
    cp[1] = (unsigned char)(l >> 16);
    cp[2] = (unsigned char)(l >> 8);
    cp[3] = (unsigned char)l;
}

/* Copy the first word of line (after the keyword of length n) into
 * buf. Return buf, or null if there is no word. */
static char *
conf_word(char *line, size_t n, char *buf, size_t size)
{
    char *p = line + n;
    size_t len = 0;
    while (*p == ' ' || *p == '\t')
        p++;
    while (p[len] && !isspace((unsigned char)p[len]))
        len++;
    if (len == 0)
        return NULL;
    if (len >= size)
        len = size - 1;
    memcpy(buf, p, len);
    buf[len] = '\0';
    return buf;
}

/* Make the search list from the default domain: the domain, then each
 * parent domain that has at least LOCALDOMAINPARTS parts. */
static void
make_search_list(void)
{
    char *cp = _res.defdname;
    int n = 0;
    _res.dnsrch[n++] = cp;
    while (n < MAXDFLSRCH) {
        int dots = 0;
        char *p;
        cp = strchr(cp, '.');
        if (!cp)
            break;
        cp++;
        for (p = cp; *p; p++)
            if (*p == '.')
                dots++;
        if (dots < LOCALDOMAINPARTS - 1)
            break;
        _res.dnsrch[n++] = cp;
    }
    _res.dnsrch[n] = NULL;
}

/* Read /etc/resolv.conf and the LOCALDOMAIN environment variable, and
 * set up _res. Use the local host as the name server if the file gives
 * none. Return 0. */
int
res_init(void)
{
    char line[BUFSIZ], word[MAXDNAME];
    FILE *fp;
    char *cp;
    int ns = 0;

    _res.nsaddr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    _res.nsaddr.sin_family = AF_INET;
    _res.nsaddr.sin_port = htons(NAMESERVER_PORT);
    _res.nscount = 1;
    _res.defdname[0] = '\0';

    fp = fopen(_PATH_RESCONF, "r");
    if (fp) {
        while (fgets(line, sizeof line, fp)) {
            if (!strncmp(line, "domain", 6) && conf_word(line, 6, word, sizeof word)) {
                strcpy(_res.defdname, word);
            } else if (!strncmp(line, "nameserver", 10) && ns < MAXNS &&
                       conf_word(line, 10, word, sizeof word)) {
                struct in_addr a;
                if (inet_aton(word, &a)) {
                    _res.nsaddr_list[ns].sin_family = AF_INET;
                    _res.nsaddr_list[ns].sin_port = htons(NAMESERVER_PORT);
                    _res.nsaddr_list[ns].sin_addr = a;
                    ns++;
                }
            }
        }
        fclose(fp);
        if (ns > 0)
            _res.nscount = ns;
    }
    if (_res.defdname[0] == '\0' && gethostname(line, sizeof line) == 0 &&
        (cp = strchr(line, '.')) != NULL)
        strncpy(_res.defdname, cp + 1, sizeof _res.defdname - 1);
    cp = getenv("LOCALDOMAIN");
    if (cp) {
        strncpy(_res.defdname, cp, sizeof _res.defdname - 1);
        _res.defdname[sizeof _res.defdname - 1] = '\0';
    }
    make_search_list();
    _res.options |= RES_INIT;
    return 0;
}

/* Find the label that starts at the name *cp in the pointer list
 * dnptrs (null at the end). Return its offset from the start of the
 * message, or -1. */
static int
dn_find(const unsigned char *exp, const unsigned char *msg, unsigned char **dnptrs,
        unsigned char **lastdnptr)
{
    unsigned char **cpp;
    for (cpp = dnptrs; cpp < lastdnptr && *cpp; cpp++) {
        const unsigned char *sp = *cpp;
        const unsigned char *dn = exp;
        int n;
        for (;;) {
            n = *sp++;
            if (n == 0) {
                if (*dn == '\0')
                    return (int)(*cpp - msg);
                break;
            }
            if ((n & INDIR_MASK) == INDIR_MASK) {
                sp = msg + (((n & 0x3f) << 8) | *sp);
                continue;
            }
            while (n-- > 0) {
                int c = *dn++;
                if (c == '\\')
                    c = *dn++;
                if (tolower(c) != tolower(*sp++))
                    goto next;
            }
            if (*dn == '.')
                dn++;
            else if (*dn != '\0')
                goto next;
        }
    next:;
    }
    return -1;
}

/* Compress the domain name exp_dn into comp_dn (length bytes). dnptrs
 * is a list of pointers to names that are in the message: dnptrs[0]
 * is the start of the message, and the list has a null at the end.
 * lastdnptr is the end of the array. If dnptrs is null, do not
 * compress. Add the new names to the list. Return the size of the
 * compressed name, or -1. */
int
dn_comp(const char *exp_dn, char *comp_dn, int length, char **dnptrs, char **lastdnptr)
{
    unsigned char *cp = (unsigned char *)comp_dn;
    unsigned char *eob = cp + length;
    unsigned char **cpp = NULL, **lpp = NULL;
    unsigned char *msg = NULL;
    const unsigned char *dn = (const unsigned char *)exp_dn;

    if (dnptrs) {
        msg = (unsigned char *)*dnptrs++;
        if (msg) {
            for (cpp = (unsigned char **)dnptrs; *cpp; cpp++)
                ;
            lpp = cpp;
        }
    }
    while (*dn) {
        unsigned char *sp;
        int n = 0;
        if (msg) {
            int l = dn_find(dn, msg, (unsigned char **)dnptrs, (unsigned char **)lastdnptr);
            if (l >= 0) {
                if (cp + 1 >= eob)
                    return -1;
                *cp++ = (unsigned char)((l >> 8) | INDIR_MASK);
                *cp++ = (unsigned char)l;
                return (int)(cp - (unsigned char *)comp_dn);
            }
            /* Record this name for later names to use. */
            if (lpp < (unsigned char **)lastdnptr - 1) {
                *lpp++ = cp;
                *lpp = NULL;
            }
        }
        sp = cp++;
        while (*dn && *dn != '.') {
            int c = *dn++;
            if (c == '\\' && *dn)
                c = *dn++;
            if (cp >= eob)
                return -1;
            *cp++ = (unsigned char)c;
            n++;
        }
        if (n == 0 || n > MAXLABEL)
            return -1;
        *sp = (unsigned char)n;
        if (*dn == '.')
            dn++;
    }
    if (cp >= eob)
        return -1;
    *cp++ = 0;
    return (int)(cp - (unsigned char *)comp_dn);
}

/* Expand the compressed name at comp_dn in the message msg (which ends
 * at eomorig) into exp_dn (length bytes). Return the size of the
 * compressed name, or -1. */
int
dn_expand(const unsigned char *msg, const unsigned char *eomorig, const unsigned char *comp_dn,
          unsigned char *exp_dn, int length)
{
    const unsigned char *cp = comp_dn;
    unsigned char *dn = exp_dn;
    unsigned char *eom = exp_dn + length;
    int len = -1, checked = 0, n;

    while ((n = *cp++) != 0) {
        switch (n & INDIR_MASK) {
        case 0:
            if (dn != exp_dn) {
                if (dn >= eom)
                    return -1;
                *dn++ = '.';
            }
            if (dn + n >= eom || cp + n > eomorig)
                return -1;
            checked += n + 1;
            while (n-- > 0) {
                int c = *cp++;
                if (c == '.' || c == '\\') {
                    if (dn + n + 2 >= eom)
                        return -1;
                    *dn++ = '\\';
                }
                *dn++ = (unsigned char)c;
            }
            break;
        case INDIR_MASK:
            if (cp >= eomorig)
                return -1;
            if (len < 0)
                len = (int)(cp - comp_dn) + 1;
            cp = msg + (((n & 0x3f) << 8) | *cp);
            if (cp < msg || cp >= eomorig)
                return -1;
            /* A loop of pointers is an error. */
            checked += 2;
            if (checked >= eomorig - msg)
                return -1;
            break;
        default:
            return -1;
        }
        if (cp >= eomorig)
            return -1;
    }
    *dn = '\0';
    if (len < 0)
        len = (int)(cp - comp_dn);
    return len;
}

/* Return the size of the compressed name at comp_dn, or -1 if it
 * goes past eom. */
int
dn_skipname(const unsigned char *comp_dn, const unsigned char *eom)
{
    const unsigned char *cp = comp_dn;
    int n;
    while (cp < eom && (n = *cp++) != 0) {
        switch (n & INDIR_MASK) {
        case 0:
            cp += n;
            continue;
        case INDIR_MASK:
            cp++;
            break;
        default:
            return -1;
        }
        break;
    }
    if (cp > eom)
        return -1;
    return (int)(cp - comp_dn);
}

/* Make a query message in buf (buflen bytes). op is the operation,
 * dname the name, cls and type the class and type of the question.
 * For IQUERY, data is the answer (datalen bytes). Return the size of
 * the message, or -1. */
int
res_mkquery(int op, const char *dname, int cls, int type, const char *data, int datalen,
            struct rrec *newrr, char *buf, int buflen)
{
    HEADER *hp = (HEADER *)buf;
    unsigned char *cp, *eom = (unsigned char *)buf + buflen;
    char *dnptrs[10], **lastdnptr = dnptrs + 10;
    int n;

    (void)newrr;
    if (!(_res.options & RES_INIT) && res_init() == -1)
        return -1;
    if (!buf || buflen < (int)sizeof(HEADER))
        return -1;
    memset(buf, 0, sizeof(HEADER));
    hp->id = htons(++_res.id);
    hp->opcode = op;
    hp->pr = (_res.options & RES_PRIMARY) != 0;
    hp->rd = (_res.options & RES_RECURSE) != 0;
    hp->rcode = NOERROR;
    cp = (unsigned char *)buf + sizeof(HEADER);
    dnptrs[0] = buf;
    dnptrs[1] = NULL;

    switch (op) {
    case QUERY:
        if (eom - cp < QFIXEDSZ)
            return -1;
        n = dn_comp(dname, (char *)cp, (int)(eom - cp - QFIXEDSZ), dnptrs, lastdnptr);
        if (n < 0)
            return -1;
        cp += n;
        PUTSHORT(type, cp);
        PUTSHORT(cls, cp);
        hp->qdcount = htons(1);
        break;
    case IQUERY:
        /* One answer with an empty name, the type, class and data. */
        if (eom - cp < 1 + RRFIXEDSZ + datalen)
            return -1;
        *cp++ = '\0';
        PUTSHORT(type, cp);
        PUTSHORT(cls, cp);
        PUTLONG(0UL, cp);
        PUTSHORT(datalen, cp);
        if (datalen > 0) {
            memcpy(cp, data, (size_t)datalen);
            cp += datalen;
        }
        hp->ancount = htons(1);
        break;
    default:
        return -1;
    }
    return (int)(cp - (unsigned char *)buf);
}

/* Wait until s can be read, for at most secs seconds. Return 1 if it
 * can be read, 0 at timeout, -1 on error. */
static int
wait_read(int s, int secs)
{
    fd_set fds;
    struct timeval tv;
    FD_ZERO(&fds);
    FD_SET(s, &fds);
    tv.tv_sec = secs;
    tv.tv_usec = 0;
    return select(s + 1, &fds, NULL, NULL, &tv);
}

/* Read exactly n bytes from the stream socket s. Return 0, or -1. */
static int
read_full(int s, char *buf, int n)
{
    while (n > 0) {
        int r = (int)read(s, buf, (size_t)n);
        if (r <= 0)
            return -1;
        buf += r;
        n -= r;
    }
    return 0;
}

/* Send the query over TCP to the server ns. Return the size of the
 * answer, or -1. */
static int
send_vc(const struct sockaddr_in *ns, const char *msg, int msglen, char *answer, int anslen)
{
    unsigned char lenbuf[2];
    int s, len;
    s = socket(AF_INET, SOCK_STREAM, 0);
    if (s < 0)
        return -1;
    if (connect(s, (const struct sockaddr *)ns, sizeof *ns) < 0)
        goto fail;
    putshort((unsigned short)msglen, lenbuf);
    if (write(s, lenbuf, 2) != 2 || write(s, msg, (size_t)msglen) != msglen)
        goto fail;
    if (read_full(s, (char *)lenbuf, 2) < 0)
        goto fail;
    len = _getshort(lenbuf);
    if (len > anslen) {
        /* Keep the start of the answer, and discard the remainder. */
        char junk[512];
        int rest = len - anslen;
        if (read_full(s, answer, anslen) < 0)
            goto fail;
        while (rest > 0) {
            int n = rest > (int)sizeof junk ? (int)sizeof junk : rest;
            if (read_full(s, junk, n) < 0)
                goto fail;
            rest -= n;
        }
        ((HEADER *)answer)->tc = 1;
        len = anslen;
    } else if (read_full(s, answer, len) < 0) {
        goto fail;
    }
    close(s);
    return len;
fail:
    close(s);
    return -1;
}

/* Send the query over UDP to the server ns and wait secs seconds for
 * an answer with the same identifier. Return the size of the answer, 0
 * at timeout, or -1. */
static int
send_dg(const struct sockaddr_in *ns, const char *msg, int msglen, char *answer, int anslen,
        int secs)
{
    const HEADER *qp = (const HEADER *)msg;
    int s, n;
    s = socket(AF_INET, SOCK_DGRAM, 0);
    if (s < 0)
        return -1;
    if (sendto(s, msg, (size_t)msglen, 0, (const struct sockaddr *)ns, sizeof *ns) != msglen) {
        close(s);
        return -1;
    }
    for (;;) {
        n = wait_read(s, secs);
        if (n <= 0)
            break;
        n = (int)recvfrom(s, answer, (size_t)anslen, 0, NULL, NULL);
        if (n < 0)
            break;
        if (n >= (int)sizeof(HEADER) && ((HEADER *)answer)->id == qp->id)
            break;
    }
    close(s);
    return n;
}

/* Send the query msg (msglen bytes) to the name servers and put the
 * answer in answer (anslen bytes). Return the size of the answer, or
 * -1 and set errno. */
int
res_send(const char *msg, int msglen, char *answer, int anslen)
{
    int try, ns, n, gotsome = 0, v_circuit;
    if (!(_res.options & RES_INIT) && res_init() == -1)
        return -1;
    v_circuit = (_res.options & RES_USEVC) || msglen > PACKETSZ;
    for (try = 0; try < _res.retry; try++) {
        for (ns = 0; ns < _res.nscount; ns++) {
            const struct sockaddr_in *sa = &_res.nsaddr_list[ns];
            if (v_circuit) {
                n = send_vc(sa, msg, msglen, answer, anslen);
            } else {
                int secs = _res.retrans << try;
                if (try > 0)
                    secs /= _res.nscount;
                if (secs <= 0)
                    secs = 1;
                n = send_dg(sa, msg, msglen, answer, anslen, secs);
                if (n == 0) {
                    gotsome = 1;
                    continue;
                }
                if (n > 0 && ((HEADER *)answer)->tc && !(_res.options & RES_IGNTC)) {
                    /* The answer was truncated: try again over TCP. */
                    v_circuit = 1;
                    n = send_vc(sa, msg, msglen, answer, anslen);
                }
            }
            if (n > 0)
                return n;
        }
        if (_res.options & RES_PRIMARY)
            break;
    }
    errno = gotsome ? ETIMEDOUT : ECONNREFUSED;
    return -1;
}

/* Query the name dname for the class cls and type type. Put the answer
 * in answer. Return the size of the answer, or -1 and set h_errno. */
int
res_query(const char *dname, int cls, int type, unsigned char *answer, int anslen)
{
    char buf[MAXDNAME + PACKETSZ];
    HEADER *hp = (HEADER *)answer;
    int n;
    if (!(_res.options & RES_INIT) && res_init() == -1)
        return -1;
    n = res_mkquery(QUERY, dname, cls, type, NULL, 0, NULL, buf, sizeof buf);
    if (n <= 0) {
        h_errno = NO_RECOVERY;
        return -1;
    }
    n = res_send(buf, n, (char *)answer, anslen);
    if (n < 0) {
        h_errno = TRY_AGAIN;
        return -1;
    }
    if (hp->rcode != NOERROR || ntohs(hp->ancount) == 0) {
        switch (hp->rcode) {
        case NXDOMAIN:
            h_errno = HOST_NOT_FOUND;
            break;
        case SERVFAIL:
            h_errno = TRY_AGAIN;
            break;
        case NOERROR:
            h_errno = NO_DATA;
            break;
        default:
            h_errno = NO_RECOVERY;
            break;
        }
        return -1;
    }
    return n;
}

/* Query the name dname. If it has no dot at the end, try it with each
 * domain of the search list first. Return as res_query. */
int
res_search(const char *dname, int cls, int type, unsigned char *answer, int anslen)
{
    char full[MAXDNAME];
    size_t len = strlen(dname);
    char **dom;
    int n;
    if (!(_res.options & RES_INIT) && res_init() == -1)
        return -1;
    if (len > 0 && dname[len - 1] == '.') {
        if (len >= sizeof full)
            return -1;
        memcpy(full, dname, len - 1);
        full[len - 1] = '\0';
        return res_query(full, cls, type, answer, anslen);
    }
    if (strchr(dname, '.')) {
        n = res_query(dname, cls, type, answer, anslen);
        if (n > 0)
            return n;
    }
    if (_res.options & RES_DNSRCH) {
        for (dom = _res.dnsrch; *dom; dom++) {
            if (len + strlen(*dom) + 2 > sizeof full)
                continue;
            sprintf(full, "%s.%s", dname, *dom);
            n = res_query(full, cls, type, answer, anslen);
            if (n > 0 || h_errno != HOST_NOT_FOUND)
                return n;
        }
    } else if ((_res.options & RES_DEFNAMES) && _res.defdname[0]) {
        if (len + strlen(_res.defdname) + 2 <= sizeof full) {
            sprintf(full, "%s.%s", dname, _res.defdname);
            return res_query(full, cls, type, answer, anslen);
        }
    }
    if (!strchr(dname, '.'))
        return res_query(dname, cls, type, answer, anslen);
    return -1;
}

/* Return the name of the record type type. */
char *
p_type(int type)
{
    static char buf[20];
    static const struct {
        int type;
        const char *name;
    } names[] = {
        {T_A, "A"},         {T_NS, "NS"},       {T_MD, "MD"},       {T_MF, "MF"},
        {T_CNAME, "CNAME"}, {T_SOA, "SOA"},     {T_MB, "MB"},       {T_MG, "MG"},
        {T_MR, "MR"},       {T_NULL, "NULL"},   {T_WKS, "WKS"},     {T_PTR, "PTR"},
        {T_HINFO, "HINFO"}, {T_MINFO, "MINFO"}, {T_MX, "MX"},       {T_TXT, "TXT"},
        {T_UINFO, "UINFO"}, {T_UID, "UID"},     {T_GID, "GID"},     {T_UNSPEC, "UNSPEC"},
        {T_AXFR, "AXFR"},   {T_MAILB, "MAILB"}, {T_MAILA, "MAILA"}, {T_ANY, "ANY"},
    };
    size_t i;
    for (i = 0; i < sizeof names / sizeof names[0]; i++)
        if (names[i].type == type)
            return (char *)names[i].name;
    sprintf(buf, "%d", type);
    return buf;
}

/* Return the name of the record class cls. */
char *
p_class(int cls)
{
    static char buf[20];
    switch (cls) {
    case C_IN:
        return "IN";
    case C_CHAOS:
        return "CHAOS";
    case C_HS:
        return "HS";
    case C_ANY:
        return "ANY";
    }
    sprintf(buf, "%d", cls);
    return buf;
}

/* Print the compressed name at cp in the message msg to fp. Return a
 * pointer after the name, or null. */
char *
p_cdname(char *cp, char *msg, FILE *fp)
{
    unsigned char name[MAXDNAME];
    int n = dn_expand((unsigned char *)msg, (unsigned char *)cp + MAXCDNAME, (unsigned char *)cp,
                      name, sizeof name);
    if (n < 0)
        return NULL;
    fputs(name[0] ? (char *)name : ".", fp);
    return cp + n;
}

/* Print the resource record at cp in the message msg to fp. Return a
 * pointer after the record, or null. */
char *
p_rr(char *cp, char *msg, FILE *fp)
{
    unsigned char *p;
    unsigned char *end;
    int type, cls, dlen, n;
    unsigned long ttl;

    if ((cp = p_cdname(cp, msg, fp)) == NULL)
        return NULL;
    p = (unsigned char *)cp;
    GETSHORT(type, p);
    GETSHORT(cls, p);
    GETLONG(ttl, p);
    GETSHORT(dlen, p);
    end = p + dlen;
    fprintf(fp, "\t%lu\t%s\t%s\t", ttl, p_class(cls), p_type(type));
    switch (type) {
    case T_A:
        if (dlen == 4)
            fprintf(fp, "%u.%u.%u.%u", p[0], p[1], p[2], p[3]);
        break;
    case T_CNAME:
    case T_MB:
    case T_MG:
    case T_MR:
    case T_NS:
    case T_PTR:
        p_cdname((char *)p, msg, fp);
        break;
    case T_MX:
        GETSHORT(n, p);
        fprintf(fp, "%d ", n);
        p_cdname((char *)p, msg, fp);
        break;
    case T_HINFO:
    case T_TXT:
        while (p < end) {
            n = *p++;
            fprintf(fp, "\"%.*s\" ", n, (char *)p);
            p += n;
        }
        break;
    case T_SOA:
        p = (unsigned char *)p_cdname((char *)p, msg, fp);
        if (!p)
            break;
        fputc(' ', fp);
        p = (unsigned char *)p_cdname((char *)p, msg, fp);
        if (!p)
            break;
        for (n = 0; n < 5 && p + 4 <= end; n++) {
            unsigned long v;
            GETLONG(v, p);
            fprintf(fp, " %lu", v);
        }
        break;
    default:
        fprintf(fp, "(%d bytes)", dlen);
        break;
    }
    fputc('\n', fp);
    return (char *)end;
}
