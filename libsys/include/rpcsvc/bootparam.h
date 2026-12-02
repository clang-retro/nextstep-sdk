/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The protocol of the boot parameter server (NeXTSTEP SDK). */
#ifndef _RPCSVC_BOOTPARAM_H_
#define _RPCSVC_BOOTPARAM_H_

#include <rpc/rpc.h>

#ifndef MAX_MACHINE_NAME
#define MAX_MACHINE_NAME 255
#endif
#define MAX_PATH_LEN 1024
#define MAX_FILEID 32
#define IP_ADDR_TYPE 1

#define BOOTPARAMPROG 100026
#define BOOTPARAMVERS 1
#define BOOTPARAMPROC_WHOAMI 1
#define BOOTPARAMPROC_GETFILE 2

typedef char *bp_machine_name_t;
typedef char *bp_path_t;
typedef char *bp_fileid_t;

/* An internet address as four bytes. */
struct ip_addr_t {
    char net;
    char host;
    char lh;
    char impno;
};
typedef struct ip_addr_t ip_addr_t;

/* An address. The only type is IP_ADDR_TYPE. */
struct bp_address {
    int address_type;
    union {
        ip_addr_t ip_addr;
    } bp_address;
};
typedef struct bp_address bp_address;

struct bp_whoami_arg {
    bp_address client_address;
};
typedef struct bp_whoami_arg bp_whoami_arg;

struct bp_whoami_res {
    bp_machine_name_t client_name;
    bp_machine_name_t domain_name;
    bp_address router_address;
};
typedef struct bp_whoami_res bp_whoami_res;

struct bp_getfile_arg {
    bp_machine_name_t client_name;
    bp_fileid_t file_id;
};
typedef struct bp_getfile_arg bp_getfile_arg;

struct bp_getfile_res {
    bp_machine_name_t server_name;
    bp_address server_address;
    bp_path_t server_path;
};
typedef struct bp_getfile_res bp_getfile_res;

#ifdef __cplusplus
extern "C" {
#endif
bool_t xdr_bp_machine_name_t(XDR *, bp_machine_name_t *);
bool_t xdr_bp_path_t(XDR *, bp_path_t *);
bool_t xdr_bp_fileid_t(XDR *, bp_fileid_t *);
bool_t xdr_ip_addr_t(XDR *, ip_addr_t *);
bool_t xdr_bp_address(XDR *, bp_address *);
bool_t xdr_bp_whoami_arg(XDR *, bp_whoami_arg *);
bool_t xdr_bp_whoami_res(XDR *, bp_whoami_res *);
bool_t xdr_bp_getfile_arg(XDR *, bp_getfile_arg *);
bool_t xdr_bp_getfile_res(XDR *, bp_getfile_res *);
#ifdef __cplusplus
}
#endif

#endif /* _RPCSVC_BOOTPARAM_H_ */
