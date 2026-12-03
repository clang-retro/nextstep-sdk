/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The pasteboard type and the file name extension of a data link. The
 * NXDataLink class comes in a later release of this SDK. */
#ifndef NXDATALINK_H
#define NXDATALINK_H

#include <objc/hashtable.h>

#ifdef __cplusplus
extern "C" {
#endif

extern NXAtom NXDataLinkPboardType;
/* The extension of a file that holds a link: "objlink". */
extern NXAtom NXDataLinkFilenameExtension;

#ifdef __cplusplus
}
#endif

#endif /* NXDATALINK_H */
