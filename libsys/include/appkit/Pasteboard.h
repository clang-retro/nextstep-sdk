/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The standard pasteboard types and pasteboard names, and the functions
 * that change file types to pasteboard types. The Pasteboard class comes
 * in a later release of this SDK.
 */
#ifndef PASTEBOARD_H
#define PASTEBOARD_H

#include <objc/hashtable.h>
#include <objc/objc.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The standard data types. */
extern NXAtom NXAsciiPboardType;
extern NXAtom NXPostScriptPboardType;
extern NXAtom NXTIFFPboardType;
extern NXAtom NXRTFPboardType;
extern NXAtom NXFilenamePboardType;
extern NXAtom NXTabularTextPboardType;
extern NXAtom NXFontPboardType;
extern NXAtom NXRulerPboardType;
extern NXAtom NXFileContentsPboardType;
extern NXAtom NXColorPboardType;
extern NXAtom NXFindPboardType;

/* The old names of the types. */
#define NXAsciiPboard NXAsciiPboardType
#define NXPostScriptPboard NXPostScriptPboardType
#define NXTIFFPboard NXTIFFPboardType
#define NXRTFPboard NXRTFPboardType
#define NXFilenamePboard NXFilenamePboardType
#define NXTabularTextPboard NXTabularTextPboardType
#define NXFindInfoPboard NXFindPboardType

/* The names of the standard pasteboards. */
extern NXAtom NXGeneralPboard;
extern NXAtom NXFontPboard;
extern NXAtom NXRulerPboard;
extern NXAtom NXFindPboard;
extern NXAtom NXDragPboard;

/* The old names of the pasteboards. */
#define NXSelectionPBName ((id)NXGeneralPboard)
#define NXRulerPBName ((id)NXRulerPboard)
#define NXFontPBName ((id)NXFontPboard)
#define NXFindInfoPBName ((id)NXFindPboard)
#define NXSelectionPboard ((id)NXGeneralPboard)

/* Make the pasteboard type for a file name or for the contents of a file
 * of the type fileType (usually the extension of the file name). */
extern NXAtom NXCreateFilenamePboardType(const char *fileType);
extern NXAtom NXCreateFileContentsPboardType(const char *fileType);
/* Get the file type of a pasteboard type that the two functions above
 * made, or NULL. */
extern const char *NXGetFileType(const char *pboardType);
/* Get the file types of a NULL-terminated list of pasteboard types. The
 * result is a NULL-terminated list in memory from malloc, or NULL if
 * there are no file types. Free it with free. */
extern const char **NXGetFileTypes(const char *const *pboardTypes);

#ifdef __cplusplus
}
#endif

#endif /* PASTEBOARD_H */
