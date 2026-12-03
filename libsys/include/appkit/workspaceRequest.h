/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The file types that the Workspace Manager gives for files that are not
 * documents. */
#ifndef WORKSPACEREQUEST_H
#define WORKSPACEREQUEST_H

#include <objc/hashtable.h>

#ifdef __cplusplus
extern "C" {
#endif

extern NXAtom NXPlainFileType;        /* "": a file with no extension */
extern NXAtom NXDirectoryFileType;    /* "\"\"": a directory */
extern NXAtom NXApplicationFileType;  /* "app": an application */
extern NXAtom NXFilesystemFileType;   /* "'/'": the root of a file system */
extern NXAtom NXShellCommandFileType; /* "'SH'": a shell command */

#ifdef __cplusplus
}
#endif

#endif /* WORKSPACEREQUEST_H */
