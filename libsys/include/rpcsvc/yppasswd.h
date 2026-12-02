/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The protocol of the YP password server (NeXTSTEP SDK). */
#ifndef _RPCSVC_YPPASSWD_H_
#define _RPCSVC_YPPASSWD_H_

#include <pwd.h>
#include <rpc/rpc.h>

#define YPPASSWDPROG 100009
#define YPPASSWDPROC_UPDATE 1
#define YPPASSWDVERS_ORIG 1
#define YPPASSWDVERS 1

/* The arguments of YPPASSWDPROC_UPDATE. */
struct yppasswd {
    char *oldpass;       /* the old password, not encrypted */
    struct passwd newpw; /* the new entry, with the encrypted password */
};

#ifdef __cplusplus
extern "C" {
#endif
bool_t xdr_yppasswd(XDR *, struct yppasswd *);
int yppasswd(char *oldpass, struct passwd *newpw);
#ifdef __cplusplus
}
#endif

#endif /* _RPCSVC_YPPASSWD_H_ */
