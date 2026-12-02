/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Byte order and internet address functions.
 */
#include <arpa/inet.h>
#include <ctype.h>
#include <stdio.h>

#undef htonl
#undef htons
#undef ntohl
#undef ntohs

/* Change a 32-bit value from host to network byte order. */
uint32_t
htonl(uint32_t x)
{
#ifdef __BIG_ENDIAN__
    return x;
#else
    return __builtin_bswap32(x);
#endif
}

/* Change a 16-bit value from host to network byte order. */
uint16_t
htons(uint16_t x)
{
#ifdef __BIG_ENDIAN__
    return x;
#else
    return __builtin_bswap16(x);
#endif
}

/* Change a 32-bit value from network to host byte order. */
uint32_t
ntohl(uint32_t x)
{
    return htonl(x);
}

/* Change a 16-bit value from network to host byte order. */
uint16_t
ntohs(uint16_t x)
{
    return htons(x);
}

/* Parse a number in the "a.b.c.d" notation: each part is decimal, octal
 * (leading 0) or hexadecimal (leading 0x). Put the parts in v and return
 * their number, or 0 on a syntax error. */
static int
parse_parts(const char *cp, uint32_t v[4])
{
    int n = 0;
    for (;;) {
        uint32_t val = 0;
        int base = 10, digits = 0;
        if (*cp == '0') {
            base = 8;
            cp++;
            digits = 1;
            if (*cp == 'x' || *cp == 'X') {
                base = 16;
                cp++;
                digits = 0;
            }
        }
        for (;; cp++) {
            int c = (unsigned char)*cp, d;
            if (isdigit(c) && (base != 8 || c < '8'))
                d = c - '0';
            else if (base == 16 && isxdigit(c))
                d = (tolower(c) - 'a') + 10;
            else
                break;
            val = val * base + d;
            digits++;
        }
        if (!digits || n == 4)
            return 0;
        v[n++] = val;
        if (*cp == '.') {
            cp++;
            continue;
        }
        if (*cp && !isspace((unsigned char)*cp))
            return 0;
        return n;
    }
}

/* Change the "a.b.c.d" notation to an internet address in network byte
 * order. Put it in *addr and return 1, or return 0 on an error. */
int
inet_aton(const char *cp, struct in_addr *addr)
{
    uint32_t v[4], a;
    switch (parse_parts(cp, v)) {
    case 1:
        a = v[0];
        break;
    case 2:
        if (v[0] > 0xff || v[1] > 0xffffff)
            return 0;
        a = v[0] << 24 | v[1];
        break;
    case 3:
        if (v[0] > 0xff || v[1] > 0xff || v[2] > 0xffff)
            return 0;
        a = v[0] << 24 | v[1] << 16 | v[2];
        break;
    case 4:
        if (v[0] > 0xff || v[1] > 0xff || v[2] > 0xff || v[3] > 0xff)
            return 0;
        a = v[0] << 24 | v[1] << 16 | v[2] << 8 | v[3];
        break;
    default:
        return 0;
    }
    if (addr)
        addr->s_addr = htonl(a);
    return 1;
}

/* Change the "a.b.c.d" notation to an internet address in network byte
 * order. Return INADDR_NONE on an error. */
in_addr_t
inet_addr(const char *cp)
{
    struct in_addr a;
    return inet_aton(cp, &a) ? a.s_addr : INADDR_NONE;
}

/* Change the "a.b.c" notation of a network number to a value in host
 * byte order. Return INADDR_NONE on an error. */
in_addr_t
inet_network(const char *cp)
{
    uint32_t v[4], a = 0;
    int n = parse_parts(cp, v);
    if (!n)
        return INADDR_NONE;
    for (int i = 0; i < n; i++) {
        if (v[i] > 0xff)
            return INADDR_NONE;
        a = a << 8 | v[i];
    }
    return a;
}

/* Return the "a.b.c.d" notation of an internet address. The result is in
 * a static buffer. */
char *
inet_ntoa(struct in_addr in)
{
    static char buf[16];
    uint32_t a = ntohl(in.s_addr);
    snprintf(buf, sizeof buf, "%u.%u.%u.%u", (unsigned)(a >> 24), (unsigned)(a >> 16) & 0xff,
             (unsigned)(a >> 8) & 0xff, (unsigned)a & 0xff);
    return buf;
}

/* Make an internet address from a network number and a local address on
 * that network (both in host byte order). */
struct in_addr
inet_makeaddr(in_addr_t net, in_addr_t host)
{
    struct in_addr a;
    uint32_t v;
    if (net < 128)
        v = net << IN_CLASSA_NSHIFT | (host & IN_CLASSA_HOST);
    else if (net < 65536)
        v = net << IN_CLASSB_NSHIFT | (host & IN_CLASSB_HOST);
    else if (net < 16777216)
        v = net << IN_CLASSC_NSHIFT | (host & IN_CLASSC_HOST);
    else
        v = net | host;
    a.s_addr = htonl(v);
    return a;
}

/* Return the local (host) part of an internet address, in host byte
 * order. */
in_addr_t
inet_lnaof(struct in_addr in)
{
    uint32_t a = ntohl(in.s_addr);
    if (IN_CLASSA(a))
        return a & IN_CLASSA_HOST;
    if (IN_CLASSB(a))
        return a & IN_CLASSB_HOST;
    return a & IN_CLASSC_HOST;
}

/* Return the network part of an internet address, in host byte order. */
in_addr_t
inet_netof(struct in_addr in)
{
    uint32_t a = ntohl(in.s_addr);
    if (IN_CLASSA(a))
        return (a & IN_CLASSA_NET) >> IN_CLASSA_NSHIFT;
    if (IN_CLASSB(a))
        return (a & IN_CLASSB_NET) >> IN_CLASSB_NSHIFT;
    return (a & IN_CLASSC_NET) >> IN_CLASSC_NSHIFT;
}
