/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* File system statistics (NeXTSTEP SDK). The layout is that of the
 * NeXTSTEP kernel. */
#ifndef _SYS_VFS_H_
#define _SYS_VFS_H_

/* A file system ID. */
typedef struct {
    long val[2];
} fsid_t;

/* The statistics of a mounted file system. */
struct statfs {
    long f_type;
    long f_bsize;
    long f_blocks;
    long f_bfree;
    long f_bavail;
    long f_files;
    long f_ffree;
    fsid_t f_fsid;
    long f_spare[7];
};

#ifdef __cplusplus
extern "C" {
#endif
int statfs(const char *, struct statfs *);
int fstatfs(int, struct statfs *);
#ifdef __cplusplus
}
#endif

#endif /* _SYS_VFS_H_ */
