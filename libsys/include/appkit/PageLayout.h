/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Paper sizes. The PageLayout class comes in a later release of this
 * SDK. */
#ifndef PAGELAYOUT_H
#define PAGELAYOUT_H

#include <appkit/graphics.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Get the size in points of the paper paperName ("Letter", "Legal",
 * "A4" and the other names of the PostScript document conventions), or
 * NULL if the name is not known. The case of the name is not important. */
extern const NXSize *NXFindPaperSize(const char *paperName);

#ifdef __cplusplus
}
#endif

#endif /* PAGELAYOUT_H */
