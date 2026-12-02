/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Authentication of remote procedure calls, server side (NeXTSTEP SDK). */
#ifndef _RPC_SVC_AUTH_H_
#define _RPC_SVC_AUTH_H_

#include <rpc/auth.h>
#include <rpc/svc.h>

#ifdef __cplusplus
extern "C" {
#endif
enum auth_stat _authenticate(struct svc_req *rqst, struct rpc_msg *msg);
#ifdef __cplusplus
}
#endif

#endif /* _RPC_SVC_AUTH_H_ */
