/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Mounted file system tables, /etc/fstab and /etc/mtab (NeXTSTEP SDK). */
#ifndef _MNTENT_H_
#define _MNTENT_H_

#include <stdio.h>

#define MNTTAB   "/etc/fstab"
#define MOUNTED  "/etc/mtab"
#define MNTMAXSTR 128

#define MNTTYPE_43     "4.3"
#define MNTTYPE_42     "4.2"
#define MNTTYPE_NFS    "nfs"
#define MNTTYPE_PC     "dos"
#define MNTTYPE_CFS    "cfs"
#define MNTTYPE_SWAP   "swap"
#define MNTTYPE_IGNORE "ignore"
#define MNTTYPE_LO     "lo"

#define MNTOPT_RO      "ro"
#define MNTOPT_RW      "rw"
#define MNTOPT_QUOTA   "quota"
#define MNTOPT_NOQUOTA "noquota"
#define MNTOPT_SOFT    "soft"
#define MNTOPT_HARD    "hard"
#define MNTOPT_NOSUID  "nosuid"
#define MNTOPT_INTR    "intr"
#define MNTOPT_BG      "bg"

/* One line of a file system table. */
struct mntent {
    char *mnt_fsname;
    char *mnt_dir;
    char *mnt_type;
    char *mnt_opts;
    int mnt_freq;
    int mnt_passno;
};

#ifdef __cplusplus
extern "C" {
#endif
FILE *setmntent(const char *, const char *);
struct mntent *getmntent(FILE *);
int addmntent(FILE *, const struct mntent *);
char *hasmntopt(const struct mntent *, const char *);
int endmntent(FILE *);
#ifdef __cplusplus
}
#endif

#endif /* _MNTENT_H_ */
