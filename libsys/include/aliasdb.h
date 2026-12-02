/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The mail alias data base. */
#ifndef _ALIASDB_H_
#define _ALIASDB_H_

typedef struct aliasent {
    char *alias_name;           /* the alias */
    unsigned alias_members_len; /* the number of members */
    char **alias_members;       /* the addresses */
    int alias_local;            /* not 0 for a local alias */
} aliasent;

#ifdef __cplusplus
extern "C" {
#endif
void alias_setent(void);
aliasent *alias_getent(void);
void alias_endent(void);
aliasent *alias_getbyname(char *name);
#ifdef __cplusplus
}
#endif

#endif /* _ALIASDB_H_ */
