/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* UNIX authentication of remote procedure calls (NeXTSTEP SDK). */
#ifndef _RPC_AUTH_UNIX_H_
#define _RPC_AUTH_UNIX_H_

#include <rpc/auth.h>

#define MAX_MACHINE_NAME 255
#define NGRPS 16 /* largest number of groups */

/* The UNIX credentials. */
struct authunix_parms {
    u_long aup_time;
    char *aup_machname;
    int aup_uid;
    int aup_gid;
    u_int aup_len;
    int *aup_gids;
};

/* The verifier of AUTH_SHORT. */
struct short_hand_verf {
    struct opaque_auth new_cred;
};

#ifdef __cplusplus
extern "C" {
#endif
bool_t xdr_authunix_parms(XDR *, struct authunix_parms *);
#ifdef __cplusplus
}
#endif

#endif /* _RPC_AUTH_UNIX_H_ */
