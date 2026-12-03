/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Pasteboard: data of one or more types that programs exchange. Also the
 * standard pasteboard types and pasteboard names, and the functions that
 * change file types to pasteboard types. With no pasteboard server, a
 * pasteboard is shared only in the program.
 */
#ifndef PASTEBOARD_H
#define PASTEBOARD_H

#import <objc/Object.h>
#import <objc/hashtable.h>
#import <objc/objc.h>
#import <streams/streams.h>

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

@interface Pasteboard : Object {
    id owner;
    int _realChangeCount;
    int _ourChangeCount;
    int _server;
    id *_ownerArray;
    int _numTypes;
    NXAtom *_typesArray;
    int _client;
    BOOL *_typesProvided;
    NXAtom _name;
    NXAtom _host;
    int _serverVersion;
    void *_data;
}

/* Get a pasteboard. new gives the general pasteboard. */
+ new;
+ newName:(const char *)name;
+ newUnique;
+ (NXAtom *)typesFilterableTo:(const char *)type;
+ newByFilteringFile:(const char *)filename;
+ newByFilteringTypesInPasteboard:(Pasteboard *)pboard;
+ allocFromZone:(NXZone *)zone;
+ alloc;
- (NXAtom)name;
- free;
- freeGlobally;

/* Write: declare the types, then write the data of each type. */
- (int)declareTypes:(const char *const *)newTypes num:(int)numTypes owner:newOwner;
- (int)addTypes:(const char *const *)newTypes num:(int)numTypes owner:newOwner;
- (int)changeCount;
- writeType:(const char *)dataType data:(const char *)theData length:(int)numBytes;
- writeType:(const char *)dataType fromStream:(NXStream *)stream;

/* Read. The data is a copy. Release it with deallocatePasteboardData. */
- (const NXAtom *)types;
- (const char *)findAvailableTypeFrom:(const char *const *)types num:(int)numTypes;
- readType:(const char *)dataType data:(char **)theData length:(int *)numBytes;
- (NXStream *)readTypeToStream:(const char *)dataType;
- deallocatePasteboardData:(char *)data length:(int)numBytes;
@end

/* The contents of files. */
@interface Pasteboard (FileContents)
- (BOOL)writeFileContents:(const char *)filename;
- (char *)readFileContentsType:(const char *)type toFile:(const char *)filename;
@end

/* The messages that a pasteboard sends to its owner. */
@interface Object (PasteboardOwner)
- pasteboard:sender provideData:(NXAtom)type;
- pasteboardChangedOwner:sender;
@end

#endif /* PASTEBOARD_H */
