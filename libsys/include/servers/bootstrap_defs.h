/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The types and the return codes of the bootstrap server. */
#ifndef _BOOTSTRAP_DEFS_
#define _BOOTSTRAP_DEFS_

#include <mach/mach.h>

#define BOOTSTRAP_MAX_NAME_LEN 128
#define BOOTSTRAP_MAX_CMD_LEN 512

/* A service name. */
typedef char name_t[BOOTSTRAP_MAX_NAME_LEN];
/* An out-of-line array of service names. */
typedef name_t *name_array_t;
/* An out-of-line array of booleans. */
typedef boolean_t *bool_array_t;

#define BOOTSTRAP_MAX_LOOKUP_COUNT 20

#define BOOTSTRAP_SUCCESS 0
#define BOOTSTRAP_NOT_PRIVILEGED 1100
#define BOOTSTRAP_NAME_IN_USE 1101
#define BOOTSTRAP_UNKNOWN_SERVICE 1102
#define BOOTSTRAP_SERVICE_ACTIVE 1103
#define BOOTSTRAP_BAD_COUNT 1104
#define BOOTSTRAP_NO_MEMORY 1105

#ifdef __cplusplus
extern "C" {
#endif

/* Get a bootstrap port with no privileges (a subset for this task). */
extern kern_return_t bootstrap_get_unpriv_port(port_t bootstrap_port, port_t *unpriv_port);

#ifdef __cplusplus
}
#endif

#endif /* _BOOTSTRAP_DEFS_ */
