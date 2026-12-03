/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Common macros of the Application Kit, and NXLogError. */
#ifndef NEXTSTD_H
#define NEXTSTD_H

#include <math.h>
#include <objc/zone.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#ifndef MAX
#define MAX(A, B) ((A) > (B) ? (A) : (B))
#endif
#ifndef MIN
#define MIN(A, B) ((A) < (B) ? (A) : (B))
#endif
#ifndef ABS
#define ABS(A) ((A) < 0 ? (-(A)) : (A))
#endif

#define NX_MALLOC(VAR, TYPE, NUM) ((VAR) = (TYPE *)malloc((unsigned)(NUM) * sizeof(TYPE)))
#define NX_REALLOC(VAR, TYPE, NUM) ((VAR) = (TYPE *)realloc((VAR), (unsigned)(NUM) * sizeof(TYPE)))
#define NX_FREE(PTR) free((PTR))
#define NX_ZONEMALLOC(Z, VAR, TYPE, NUM)                                                           \
    ((VAR) = (TYPE *)NXZoneMalloc((Z), (unsigned)(NUM) * sizeof(TYPE)))
#define NX_ZONEREALLOC(Z, VAR, TYPE, NUM)                                                          \
    ((VAR) = (TYPE *)NXZoneRealloc((Z), (char *)(VAR), (unsigned)(NUM) * sizeof(TYPE)))

#ifndef NBITSCHAR
#define NBITSCHAR 8
#endif
#ifndef NBITSINT
#define NBITSINT (sizeof(int) * NBITSCHAR)
#endif
#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* Writes a message to the standard error, after the program name. */
extern void NXLogError(const char *format, ...);

#ifdef __cplusplus
}
#endif

#ifndef NX_BLOCKASSERTS
#define NX_ASSERT(exp, str)                                                                        \
    {                                                                                              \
        if (!(exp))                                                                                \
            NXLogError("Assertion failed: %s\n", str);                                             \
    }
#else
#define NX_ASSERT(exp, str)                                                                        \
    {                                                                                              \
    }
#endif

#endif /* NEXTSTD_H */
