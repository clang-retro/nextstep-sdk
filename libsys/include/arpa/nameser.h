/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Domain name system message format (RFC 1035) (NeXTSTEP SDK). */
#ifndef _ARPA_NAMESER_H_
#define _ARPA_NAMESER_H_

#define PACKETSZ 512  /* largest UDP message */
#define MAXDNAME 256  /* largest expanded name */
#define MAXCDNAME 255 /* largest compressed name */
#define MAXLABEL 63   /* largest label */
#define QFIXEDSZ 4    /* type and class of a question */
#define RRFIXEDSZ 10  /* type, class, ttl and length of a resource record */
#define NAMESERVER_PORT 53

/* Operation codes. */
#define QUERY 0x0
#define IQUERY 0x1
#define STATUS 0x2
#define CQUERYM 0x3
#define CQUERYU 0x4
#define UPDATEA 0x9
#define UPDATED 0xa
#define UPDATEDA 0xb
#define UPDATEM 0xc
#define UPDATEMA 0xd
#define ZONEINIT 0xe
#define ZONEREF 0xf

/* Response codes. */
#define NOERROR 0
#define FORMERR 1
#define SERVFAIL 2
#define NXDOMAIN 3
#define NOTIMP 4
#define REFUSED 5
#define NOCHANGE 0xf

/* Resource record types. */
#define T_A 1
#define T_NS 2
#define T_MD 3
#define T_MF 4
#define T_CNAME 5
#define T_SOA 6
#define T_MB 7
#define T_MG 8
#define T_MR 9
#define T_NULL 10
#define T_WKS 11
#define T_PTR 12
#define T_HINFO 13
#define T_MINFO 14
#define T_MX 15
#define T_TXT 16
#define T_UINFO 100
#define T_UID 101
#define T_GID 102
#define T_UNSPEC 103
#define T_AXFR 252
#define T_MAILB 253
#define T_MAILA 254
#define T_ANY 255

/* Resource record classes. */
#define C_IN 1
#define C_CHAOS 3
#define C_HS 4
#define C_ANY 255

/* The two high bits of a length byte mark a compression pointer. */
#define INDIR_MASK 0xc0

/* The fixed 12-byte header of a message. The bit fields follow the
 * byte order of the processor, so that the fields match the bytes on
 * the network. */
typedef struct {
    unsigned short id;
#if defined(__BIG_ENDIAN__) || defined(__m68k__) || defined(__mc68000__)
    unsigned int qr : 1;
    unsigned int opcode : 4;
    unsigned int aa : 1;
    unsigned int tc : 1;
    unsigned int rd : 1;
    unsigned int ra : 1;
    unsigned int pr : 1;
    unsigned int unused : 2;
    unsigned int rcode : 4;
#else
    unsigned int rd : 1;
    unsigned int tc : 1;
    unsigned int aa : 1;
    unsigned int opcode : 4;
    unsigned int qr : 1;
    unsigned int rcode : 4;
    unsigned int unused : 2;
    unsigned int pr : 1;
    unsigned int ra : 1;
#endif
    unsigned short qdcount;
    unsigned short ancount;
    unsigned short nscount;
    unsigned short arcount;
} HEADER;

/* A resource record that res_mkquery puts in an update message. */
struct rrec {
    short r_zone;
    short r_class;
    short r_type;
    unsigned long r_ttl;
    int r_size;
    char *r_data;
};

/* Read and write 16-bit and 32-bit values in network byte order, and
 * move the pointer cp after the value. */
#define GETSHORT(s, cp)                                                                            \
    do {                                                                                           \
        (s) = (unsigned short)(((unsigned char *)(cp))[0] << 8 | ((unsigned char *)(cp))[1]);      \
        (cp) += 2;                                                                                 \
    } while (0)
#define GETLONG(l, cp)                                                                             \
    do {                                                                                           \
        (l) = (unsigned long)((unsigned char *)(cp))[0] << 24 |                                    \
              (unsigned long)((unsigned char *)(cp))[1] << 16 |                                    \
              (unsigned long)((unsigned char *)(cp))[2] << 8 | ((unsigned char *)(cp))[3];         \
        (cp) += 4;                                                                                 \
    } while (0)
#define PUTSHORT(s, cp)                                                                            \
    do {                                                                                           \
        ((unsigned char *)(cp))[0] = (unsigned char)((s) >> 8);                                    \
        ((unsigned char *)(cp))[1] = (unsigned char)(s);                                           \
        (cp) += 2;                                                                                 \
    } while (0)
#define PUTLONG(l, cp)                                                                             \
    do {                                                                                           \
        ((unsigned char *)(cp))[0] = (unsigned char)((l) >> 24);                                   \
        ((unsigned char *)(cp))[1] = (unsigned char)((l) >> 16);                                   \
        ((unsigned char *)(cp))[2] = (unsigned char)((l) >> 8);                                    \
        ((unsigned char *)(cp))[3] = (unsigned char)(l);                                           \
        (cp) += 4;                                                                                 \
    } while (0)

#ifdef __cplusplus
extern "C" {
#endif
unsigned short _getshort(const unsigned char *);
unsigned long _getlong(const unsigned char *);
void putshort(unsigned short, unsigned char *);
void putlong(unsigned long, unsigned char *);
#ifdef __cplusplus
}
#endif

#endif /* _ARPA_NAMESER_H_ */
