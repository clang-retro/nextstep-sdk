/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The file system table, /etc/fstab (NeXTSTEP SDK). */
#ifndef _FSTAB_H_
#define _FSTAB_H_

#define FSTAB    "/etc/fstab"
#define FSTAB_RW "rw"
#define FSTAB_RQ "rq"
#define FSTAB_RO "ro"
#define FSTAB_SW "sw"
#define FSTAB_XX "xx"

/* One file system of /etc/fstab. */
struct fstab {
    char *fs_spec;
    char *fs_file;
    char *fs_type;
    int fs_freq;
    int fs_passno;
    char *fs_vfstype;
    char *fs_mntops;
};

#ifdef __cplusplus
extern "C" {
#endif
struct fstab *getfsent(void);
struct fstab *getfsspec(const char *);
struct fstab *getfsfile(const char *);
struct fstab *getfstype(const char *);
int setfsent(void);
void endfsent(void);
#ifdef __cplusplus
}
#endif

#endif /* _FSTAB_H_ */
