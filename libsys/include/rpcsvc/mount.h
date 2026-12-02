/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The protocol of the NFS mount server (NeXTSTEP SDK). */
#ifndef _RPCSVC_MOUNT_H_
#define _RPCSVC_MOUNT_H_

#include <rpc/rpc.h>
#include <sys/types.h>

#define MOUNTPROG 100005
#define MOUNTPROC_MNT 1
#define MOUNTPROC_DUMP 2
#define MOUNTPROC_UMNT 3
#define MOUNTPROC_UMNTALL 4
#define MOUNTPROC_EXPORT 5
#define MOUNTPROC_EXPORTALL 6
#define MOUNTVERS_ORIG 1
#define MOUNTVERS 1

#define MNTPATHLEN 1024 /* largest path */
#define MNTNAMLEN 255   /* largest host name */

#ifndef NFS_FHSIZE
#define NFS_FHSIZE 32
/* An NFS file handle. Its contents are private to the server. */
typedef struct {
    char fh_data[NFS_FHSIZE];
} fhandle_t;
#endif

/* An entry of the list of mounts (MOUNTPROC_DUMP). */
struct mountlist {
    char *ml_name; /* the host */
    char *ml_path; /* the mounted directory */
    struct mountlist *ml_nxt;
};

/* The result of MOUNTPROC_MNT. */
struct fhstatus {
    int fhs_status; /* 0, or an error number */
    fhandle_t fhs_fh;
};

/* A group of hosts that can mount an exported directory. */
struct groups {
    char *g_name;
    struct groups *g_next;
};

/* An entry of the list of exported directories (MOUNTPROC_EXPORT). */
struct exports {
    dev_t ex_dev;  /* not sent */
    char *ex_name; /* the directory */
    struct groups *ex_groups;
    struct exports *ex_next;
    short ex_rootmap; /* not sent */
    short ex_flags;   /* not sent */
};

#ifdef __cplusplus
extern "C" {
#endif
bool_t xdr_path(XDR *, char **);
bool_t xdr_fhandle(XDR *, fhandle_t *);
bool_t xdr_fhstatus(XDR *, struct fhstatus *);
bool_t xdr_mountlist(XDR *, struct mountlist **);
bool_t xdr_exports(XDR *, struct exports **);
#ifdef __cplusplus
}
#endif

#endif /* _RPCSVC_MOUNT_H_ */
