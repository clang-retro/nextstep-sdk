/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The protocol of the key server (NeXTSTEP SDK). */
#ifndef _RPC_KEY_PROT_H_
#define _RPC_KEY_PROT_H_

#include <rpc/rpc.h>

#define KEY_PROG 100029
#define KEY_VERS 1
#define KEY_SET 1
#define KEY_ENCRYPT 2
#define KEY_DECRYPT 3
#define KEY_GEN 4
#define KEY_GETCRED 5

#define PROOT 3
#define HEXMODULUS "d4a0ba0250b6fd2ec626e7efd637df76c716e22d0944b88b"
#define HEXKEYBYTES 48
#define KEYSIZE 192
#define KEYBYTES 24
#define KEYCHECKSUMSIZE 16
#define MAXGIDS 16

enum keystatus { KEY_SUCCESS = 0, KEY_NOSECRET = 1, KEY_UNKNOWN = 2, KEY_SYSTEMERR = 3 };
typedef enum keystatus keystatus;

typedef char keybuf[HEXKEYBYTES];
typedef char *netnamestr;

struct cryptkeyarg {
    netnamestr remotename;
    des_block deskey;
};
typedef struct cryptkeyarg cryptkeyarg;

/* The key is there only for KEY_SUCCESS. */
struct cryptkeyres {
    keystatus status;
    union {
        des_block deskey;
    } cryptkeyres_u;
};
typedef struct cryptkeyres cryptkeyres;

struct unixcred {
    int uid;
    int gid;
    struct {
        u_int gids_len;
        int *gids_val;
    } gids;
};
typedef struct unixcred unixcred;

/* The credentials are there only for KEY_SUCCESS. */
struct getcredres {
    keystatus status;
    union {
        unixcred cred;
    } getcredres_u;
};
typedef struct getcredres getcredres;

#ifdef __cplusplus
extern "C" {
#endif
bool_t xdr_keystatus(XDR *, keystatus *);
bool_t xdr_keybuf(XDR *, keybuf);
bool_t xdr_netnamestr(XDR *, netnamestr *);
bool_t xdr_cryptkeyarg(XDR *, cryptkeyarg *);
bool_t xdr_cryptkeyres(XDR *, cryptkeyres *);
bool_t xdr_unixcred(XDR *, unixcred *);
bool_t xdr_getcredres(XDR *, getcredres *);
#ifdef __cplusplus
}
#endif

#endif /* _RPC_KEY_PROT_H_ */
