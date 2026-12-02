/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The printer data base. */
#ifndef _PRINTERDB_H_
#define _PRINTERDB_H_

typedef struct prdb_property {
    char *pp_key;   /* the name of the property */
    char *pp_value; /* its value ("" for a flag) */
} prdb_property;

typedef struct prdb_ent {
    char **pe_name;         /* the names of the printer, ending with null */
    unsigned pe_nprops;     /* the number of properties */
    prdb_property *pe_prop; /* the properties */
} prdb_ent;

#ifdef __cplusplus
extern "C" {
#endif
void prdb_set(const char *);
const prdb_ent *prdb_get(void);
const prdb_ent *prdb_getbyname(const char *);
void prdb_end(void);
#ifdef __cplusplus
}
#endif

#endif /* _PRINTERDB_H_ */
