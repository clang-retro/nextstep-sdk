/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The file name functions of the Save panel. The SavePanel class comes
 * in a later release of this SDK. */
#ifndef SAVEPANEL_H
#define SAVEPANEL_H

#ifdef __cplusplus
extern "C" {
#endif

/* Complete the file name in path (a buffer of maxPathSize bytes). Return
 * the number of files that match. path gets the longest prefix that all
 * the matches share. If only one file matches and it is a directory, a
 * "/" is added. */
extern int NXCompleteFilename(char *path, int maxPathSize);
/* Expand "~" and "~user" at the start of path, in place. path must have
 * space for MAXPATHLEN bytes. Return path. */
extern char *NXExpandFilename(char *path);

#ifdef __cplusplus
}
#endif

#endif /* SAVEPANEL_H */
