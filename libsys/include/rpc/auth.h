/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Authentication of remote procedure calls, client side (NeXTSTEP SDK). */
#ifndef _RPC_AUTH_H_
#define _RPC_AUTH_H_

#include <rpc/types.h>
#include <rpc/xdr.h>

#define MAX_AUTH_BYTES 400
#define MAXNETNAMELEN 255

/* The status of an authentication. */
enum auth_stat {
    AUTH_OK = 0,
    AUTH_BADCRED = 1,      /* incorrect credentials */
    AUTH_REJECTEDCRED = 2, /* the client must start a new session */
    AUTH_BADVERF = 3,      /* incorrect verifier */
    AUTH_REJECTEDVERF = 4, /* the verifier expired or was used again */
    AUTH_TOOWEAK = 5,      /* not sufficiently secure */
    AUTH_INVALIDRESP = 6,  /* incorrect verifier in the reply */
    AUTH_FAILED = 7        /* other failure */
};

/* A DES key. */
union des_block {
    struct {
        uint32_t high;
        uint32_t low;
    } key;
    char c[8];
};
typedef union des_block des_block;

/* The credentials or the verifier of a message. */
struct opaque_auth {
    enum_t oa_flavor; /* kind of authentication */
    caddr_t oa_base;  /* the data */
    u_int oa_length;  /* the size of the data, MAX_AUTH_BYTES or less */
};

/* An authentication handle. The order of the fields is NeXT's order. */
typedef struct __rpc_auth {
    struct opaque_auth ah_cred;
    struct opaque_auth ah_verf;
    const struct auth_ops {
        void (*ah_nextverf)(struct __rpc_auth *);
        int (*ah_marshal)(struct __rpc_auth *, XDR *);
        int (*ah_validate)(struct __rpc_auth *, struct opaque_auth *);
        int (*ah_refresh)(struct __rpc_auth *);
        void (*ah_destroy)(struct __rpc_auth *);
    } *ah_ops;
    caddr_t ah_private;
    union des_block ah_key;
} AUTH;

#define AUTH_NEXTVERF(auth) ((*((auth)->ah_ops->ah_nextverf))(auth))
#define auth_nextverf(auth) AUTH_NEXTVERF(auth)
#define AUTH_MARSHALL(auth, xdrs) ((*((auth)->ah_ops->ah_marshal))(auth, xdrs))
#define auth_marshall(auth, xdrs) AUTH_MARSHALL(auth, xdrs)
#define AUTH_VALIDATE(auth, verfp) ((*((auth)->ah_ops->ah_validate))((auth), verfp))
#define auth_validate(auth, verfp) AUTH_VALIDATE(auth, verfp)
#define AUTH_REFRESH(auth) ((*((auth)->ah_ops->ah_refresh))(auth))
#define auth_refresh(auth) AUTH_REFRESH(auth)
#define AUTH_DESTROY(auth) ((*((auth)->ah_ops->ah_destroy))(auth))
#define auth_destroy(auth) AUTH_DESTROY(auth)

/* Kinds of authentication. */
#define AUTH_NONE 0
#define AUTH_NULL 0
#define AUTH_UNIX 1
#define AUTH_SHORT 2
#define AUTH_DES 3

extern struct opaque_auth _null_auth;

#ifdef __cplusplus
extern "C" {
#endif
bool_t xdr_des_block(XDR *, des_block *);
bool_t xdr_opaque_auth(XDR *, struct opaque_auth *);
AUTH *authnone_create(void);
AUTH *authunix_create(char *machname, int uid, int gid, int len, int *aup_gids);
AUTH *authunix_create_default(void);
#ifdef __cplusplus
}
#endif

#endif /* _RPC_AUTH_H_ */
