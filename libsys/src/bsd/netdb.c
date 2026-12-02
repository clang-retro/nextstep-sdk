/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Network data base functions. They read the 4.3BSD text files in /etc.
 * (NeXTSTEP can also keep this data in NetInfo; these functions do not
 * read NetInfo.)
 */
#include <arpa/inet.h>
#include <ctype.h>
#include <netdb.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

int h_errno;

#define MAXALIASES 35
#define LINELEN    1024

/* An open data base file and the storage for its last entry. */
struct dbfile {
    const char *path;
    FILE *fp;
    int stay;
    char line[LINELEN];
    char *fields[MAXALIASES + 2];
};

/* Open (or rewind) the data base file. If stay is not zero, the file
 * stays open after each look-up. */
static void
db_set(struct dbfile *db, int stay)
{
    if (db->fp)
        rewind(db->fp);
    else
        db->fp = fopen(db->path, "r");
    db->stay |= stay;
}

/* Close the data base file. */
static void
db_end(struct dbfile *db)
{
    if (db->fp) {
        fclose(db->fp);
        db->fp = NULL;
    }
    db->stay = 0;
}

/* Read the next entry of the data base file. Split it into words at
 * spaces and tabs; a '#' starts a comment. Put the words in db->fields,
 * with a null pointer after the last. Return the number of words, or 0
 * at the end of the file. */
static int
db_next(struct dbfile *db)
{
    if (!db->fp && !(db->fp = fopen(db->path, "r")))
        return 0;
    while (fgets(db->line, sizeof db->line, db->fp)) {
        char *p = strchr(db->line, '#');
        if (p)
            *p = '\0';
        int n = 0;
        p = db->line;
        for (;;) {
            while (*p && isspace((unsigned char)*p))
                p++;
            if (!*p || n == MAXALIASES + 1)
                break;
            db->fields[n++] = p;
            while (*p && !isspace((unsigned char)*p))
                p++;
            if (*p)
                *p++ = '\0';
        }
        db->fields[n] = NULL;
        if (n)
            return n;
    }
    return 0;
}

/* Hosts: /etc/hosts. */

static struct dbfile hosts = { "/etc/hosts" };
static struct hostent host;
static struct in_addr host_addr;
static char *host_addrs[2];

/* Make the host entry from the current line of /etc/hosts. */
static struct hostent *
host_entry(void)
{
    if (!inet_aton(hosts.fields[0], &host_addr) || !hosts.fields[1])
        return NULL;
    host.h_name = hosts.fields[1];
    host.h_aliases = &hosts.fields[2];
    host.h_addrtype = AF_INET;
    host.h_length = sizeof host_addr;
    host_addrs[0] = (char *)&host_addr;
    host_addrs[1] = NULL;
    host.h_addr_list = host_addrs;
    return &host;
}

/* Open /etc/hosts. If stay is not zero, it stays open. */
void
sethostent(int stay)
{
    db_set(&hosts, stay);
}

/* Close /etc/hosts. */
void
endhostent(void)
{
    db_end(&hosts);
}

/* Return the next host of /etc/hosts. */
struct hostent *
gethostent(void)
{
    while (db_next(&hosts)) {
        struct hostent *h = host_entry();
        if (h)
            return h;
    }
    return NULL;
}

/* Find a host by its name or an alias. A name in the "a.b.c.d" notation
 * gives that address. */
struct hostent *
gethostbyname(const char *name)
{
    struct hostent *h;
    struct in_addr a;
    if (inet_aton(name, &a)) {
        static char namebuf[LINELEN];
        static char *noaliases[1];
        strncpy(namebuf, name, sizeof namebuf - 1);
        host_addr = a;
        host.h_name = namebuf;
        host.h_aliases = noaliases;
        host.h_addrtype = AF_INET;
        host.h_length = sizeof a;
        host_addrs[0] = (char *)&host_addr;
        host_addrs[1] = NULL;
        host.h_addr_list = host_addrs;
        return &host;
    }
    sethostent(0);
    while ((h = gethostent())) {
        if (!strcasecmp(h->h_name, name))
            break;
        char **al;
        for (al = h->h_aliases; *al; al++)
            if (!strcasecmp(*al, name))
                break;
        if (*al)
            break;
    }
    if (!hosts.stay)
        endhostent();
    h_errno = h ? 0 : HOST_NOT_FOUND;
    return h;
}

/* Find a host by its address. */
struct hostent *
gethostbyaddr(const void *addr, int len, int type)
{
    struct hostent *h;
    if (type != AF_INET || len != sizeof(struct in_addr)) {
        h_errno = HOST_NOT_FOUND;
        return NULL;
    }
    sethostent(0);
    while ((h = gethostent()))
        if (!memcmp(h->h_addr, addr, len))
            break;
    if (!hosts.stay)
        endhostent();
    h_errno = h ? 0 : HOST_NOT_FOUND;
    return h;
}

/* Networks: /etc/networks. */

static struct dbfile nets = { "/etc/networks" };
static struct netent net;

/* Open /etc/networks. */
void
setnetent(int stay)
{
    db_set(&nets, stay);
}

/* Close /etc/networks. */
void
endnetent(void)
{
    db_end(&nets);
}

/* Return the next network of /etc/networks. */
struct netent *
getnetent(void)
{
    while (db_next(&nets)) {
        if (!nets.fields[1])
            continue;
        net.n_name = nets.fields[0];
        net.n_net = inet_network(nets.fields[1]);
        net.n_addrtype = AF_INET;
        net.n_aliases = &nets.fields[2];
        return &net;
    }
    return NULL;
}

/* Find a network by its name or an alias. */
struct netent *
getnetbyname(const char *name)
{
    struct netent *n;
    setnetent(0);
    while ((n = getnetent())) {
        if (!strcmp(n->n_name, name))
            break;
        char **al;
        for (al = n->n_aliases; *al; al++)
            if (!strcmp(*al, name))
                break;
        if (*al)
            break;
    }
    if (!nets.stay)
        endnetent();
    return n;
}

/* Find a network by its number. */
struct netent *
getnetbyaddr(unsigned long num, int type)
{
    struct netent *n;
    setnetent(0);
    while ((n = getnetent()))
        if (n->n_addrtype == type && n->n_net == num)
            break;
    if (!nets.stay)
        endnetent();
    return n;
}

/* Services: /etc/services. */

static struct dbfile servs = { "/etc/services" };
static struct servent serv;

/* Open /etc/services. */
void
setservent(int stay)
{
    db_set(&servs, stay);
}

/* Close /etc/services. */
void
endservent(void)
{
    db_end(&servs);
}

/* Return the next service of /etc/services. */
struct servent *
getservent(void)
{
    while (db_next(&servs)) {
        char *slash;
        if (!servs.fields[1] || !(slash = strchr(servs.fields[1], '/')))
            continue;
        *slash = '\0';
        serv.s_name = servs.fields[0];
        serv.s_port = htons((uint16_t)atoi(servs.fields[1]));
        serv.s_proto = slash + 1;
        serv.s_aliases = &servs.fields[2];
        return &serv;
    }
    return NULL;
}

/* Find a service by its name or an alias, and the protocol (any protocol
 * if proto is null). */
struct servent *
getservbyname(const char *name, const char *proto)
{
    struct servent *s;
    setservent(0);
    while ((s = getservent())) {
        if (proto && strcmp(s->s_proto, proto))
            continue;
        if (!strcmp(s->s_name, name))
            break;
        char **al;
        for (al = s->s_aliases; *al; al++)
            if (!strcmp(*al, name))
                break;
        if (*al)
            break;
    }
    if (!servs.stay)
        endservent();
    return s;
}

/* Find a service by its port (in network byte order) and the protocol
 * (any protocol if proto is null). */
struct servent *
getservbyport(int port, const char *proto)
{
    struct servent *s;
    setservent(0);
    while ((s = getservent()))
        if (s->s_port == port && (!proto || !strcmp(s->s_proto, proto)))
            break;
    if (!servs.stay)
        endservent();
    return s;
}

/* Protocols: /etc/protocols. */

static struct dbfile protos = { "/etc/protocols" };
static struct protoent proto;

/* Open /etc/protocols. */
void
setprotoent(int stay)
{
    db_set(&protos, stay);
}

/* Close /etc/protocols. */
void
endprotoent(void)
{
    db_end(&protos);
}

/* Return the next protocol of /etc/protocols. */
struct protoent *
getprotoent(void)
{
    while (db_next(&protos)) {
        if (!protos.fields[1])
            continue;
        proto.p_name = protos.fields[0];
        proto.p_proto = atoi(protos.fields[1]);
        proto.p_aliases = &protos.fields[2];
        return &proto;
    }
    return NULL;
}

/* Find a protocol by its name or an alias. */
struct protoent *
getprotobyname(const char *name)
{
    struct protoent *p;
    setprotoent(0);
    while ((p = getprotoent())) {
        if (!strcmp(p->p_name, name))
            break;
        char **al;
        for (al = p->p_aliases; *al; al++)
            if (!strcmp(*al, name))
                break;
        if (*al)
            break;
    }
    if (!protos.stay)
        endprotoent();
    return p;
}

/* Find a protocol by its number. */
struct protoent *
getprotobynumber(int num)
{
    struct protoent *p;
    setprotoent(0);
    while ((p = getprotoent()))
        if (p->p_proto == num)
            break;
    if (!protos.stay)
        endprotoent();
    return p;
}

/* RPC programs: /etc/rpc. */

static struct dbfile rpcs = { "/etc/rpc" };
static struct rpcent rpc;

/* Open /etc/rpc. */
void
setrpcent(int stay)
{
    db_set(&rpcs, stay);
}

/* Close /etc/rpc. */
void
endrpcent(void)
{
    db_end(&rpcs);
}

/* Return the next RPC program of /etc/rpc. */
struct rpcent *
getrpcent(void)
{
    while (db_next(&rpcs)) {
        if (!rpcs.fields[1])
            continue;
        rpc.r_name = rpcs.fields[0];
        rpc.r_number = atoi(rpcs.fields[1]);
        rpc.r_aliases = &rpcs.fields[2];
        return &rpc;
    }
    return NULL;
}

/* Find an RPC program by its name or an alias. */
struct rpcent *
getrpcbyname(const char *name)
{
    struct rpcent *r;
    setrpcent(0);
    while ((r = getrpcent())) {
        if (!strcmp(r->r_name, name))
            break;
        char **al;
        for (al = r->r_aliases; *al; al++)
            if (!strcmp(*al, name))
                break;
        if (*al)
            break;
    }
    if (!rpcs.stay)
        endrpcent();
    return r;
}

/* Find an RPC program by its number. */
struct rpcent *
getrpcbynumber(int num)
{
    struct rpcent *r;
    setrpcent(0);
    while ((r = getrpcent()))
        if (r->r_number == num)
            break;
    if (!rpcs.stay)
        endrpcent();
    return r;
}
