/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Pasteboard: data of one or more types. There is no pasteboard server:
 * the pasteboards are in the memory of the program. Each name has one
 * Pasteboard object. The owner can give the data of a type when it is
 * read the first time (pasteboard:provideData:).
 */
#import <appkit/Pasteboard.h>
#import <appkit/color.h>
#import <appkit/graphics.h>
#import <objc/List.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* The data of each type of a pasteboard. */
typedef struct {
    char **bytes;
    int *lengths;
} pbData;

#define DATA ((pbData *)_data)

/* All the pasteboards. */
static List *pasteboards;

/* Return the index of the type in the pasteboard, or -1. */
static int
type_index(Pasteboard *pb, NXAtom *types, int n, const char *type)
{
    int i;

    (void)pb;
    if (!type)
        return -1;
    for (i = 0; i < n; i++)
        if (types[i] == type || strcmp(types[i], type) == 0)
            return i;
    return -1;
}

/* Return a copy of the file name extension (after the last period of
 * the last part), or "". */
static const char *
extension(const char *filename)
{
    const char *dot, *slash;

    if (!filename)
        return "";
    dot = strrchr(filename, '.');
    slash = strrchr(filename, '/');
    if (!dot || (slash && dot < slash))
        return "";
    return dot + 1;
}

@implementation Pasteboard

/* Get the general pasteboard. */
+ new { return [self newName:NXGeneralPboard]; }

/* Get the pasteboard with the name. Make it if it does not exist. */
+ newName:(const char *)name
{
    NXAtom atom = NXUniqueString(name ? name : NXGeneralPboard);
    unsigned i;
    Pasteboard *pb;

    if (!pasteboards)
        pasteboards = [[List alloc] init];
    for (i = 0; i < [pasteboards count]; i++) {
        pb = [pasteboards objectAt:i];
        if ([pb name] == atom)
            return pb;
    }
    pb = [[self alloc] init];
    pb->_name = atom;
    pb->_host = NXUniqueString("");
    pb->_data = calloc(1, sizeof(pbData));
    pb->_typesArray = calloc(1, sizeof(NXAtom));
    [pasteboards addObject:pb];
    return pb;
}

/* Get a new pasteboard with a name that no other pasteboard has. */
+ newUnique
{
    static int counter;
    char name[64];

    snprintf(name, sizeof(name), "NXUniquePboard-%d", ++counter);
    return [self newName:name];
}

/* Get the types that the filters can change to type. There are no
 * filters: the list has only type. Free it with free. */
+ (NXAtom *)typesFilterableTo:(const char *)type
{
    NXAtom *list = calloc(2, sizeof(NXAtom));

    if (list && type)
        list[0] = NXUniqueString(type);
    return list;
}

/* Get a new pasteboard with the name of a file, as the types
 * NXFilenamePboardType and the file name type of the file. */
+ newByFilteringFile:(const char *)filename
{
    Pasteboard *pb = [self newUnique];
    const char *types[2];
    int n = filename ? (int)strlen(filename) : 0;

    types[0] = NXFilenamePboardType;
    types[1] = NXCreateFilenamePboardType(extension(filename));
    [pb declareTypes:types num:2 owner:nil];
    [pb writeType:types[0] data:filename length:n];
    [pb writeType:types[1] data:filename length:n];
    return pb;
}

/* Get a new pasteboard with a copy of all the types of pboard. There
 * are no filters, so there are no other types. */
+ newByFilteringTypesInPasteboard:(Pasteboard *)pboard
{
    Pasteboard *pb = [self newUnique];
    const NXAtom *types = [pboard types];
    int i, n = 0;

    while (types && types[n])
        n++;
    [pb declareTypes:types num:n owner:nil];
    for (i = 0; i < n; i++) {
        char *data;
        int len;
        if ([pboard readType:types[i] data:&data length:&len]) {
            [pb writeType:types[i] data:data length:len];
            [pboard deallocatePasteboardData:data length:len];
        }
    }
    return pb;
}

/* Get memory for a pasteboard. */
+ allocFromZone:(NXZone *)zone
{
    return [super allocFromZone:zone];
}

/* Get memory for a pasteboard. */
+ alloc
{
    return [super alloc];
}

/* Return the name. */
- (NXAtom)name
{
    return _name;
}

/* Other parts of the program can use the same pasteboard, so free does
 * not free it. Use freeGlobally. */
- free
{
    return nil;
}

/* Remove the data of all the types. */
- _clear
{
    int i;

    for (i = 0; i < _numTypes; i++)
        free(DATA->bytes[i]);
    free(DATA->bytes);
    free(DATA->lengths);
    free(_ownerArray);
    free(_typesProvided);
    DATA->bytes = NULL;
    DATA->lengths = NULL;
    _ownerArray = NULL;
    _typesProvided = NULL;
    _numTypes = 0;
    _typesArray[0] = NULL;
    return self;
}

/* Free the pasteboard and its data. The name can then be used again. */
- freeGlobally
{
    [self _clear];
    [pasteboards removeObject:self];
    free(_typesArray);
    free(_data);
    return [super free];
}

/* Add the types that the pasteboard does not have. Their owner is
 * newOwner. Return NO if there is no memory. */
- (BOOL)_appendTypes:(const char *const *)newTypes num:(int)numTypes owner:newOwner
{
    int i, max = _numTypes + (numTypes > 0 ? numTypes : 0);
    NXAtom *types = realloc(_typesArray, (max + 1) * sizeof(NXAtom));
    char **bytes;
    int *lengths;
    id *owners;
    BOOL *provided;

    if (!types)
        return NO;
    _typesArray = types;
    bytes = realloc(DATA->bytes, (max ? max : 1) * sizeof(char *));
    if (bytes)
        DATA->bytes = bytes;
    lengths = realloc(DATA->lengths, (max ? max : 1) * sizeof(int));
    if (lengths)
        DATA->lengths = lengths;
    owners = realloc(_ownerArray, (max ? max : 1) * sizeof(id));
    if (owners)
        _ownerArray = owners;
    provided = realloc(_typesProvided, (max ? max : 1) * sizeof(BOOL));
    if (provided)
        _typesProvided = provided;
    if (!bytes || !lengths || !owners || !provided)
        return NO;
    for (i = 0; i < numTypes; i++) {
        if (!newTypes[i] || type_index(self, _typesArray, _numTypes, newTypes[i]) >= 0)
            continue;
        _typesArray[_numTypes] = NXUniqueString(newTypes[i]);
        DATA->bytes[_numTypes] = NULL;
        DATA->lengths[_numTypes] = 0;
        _ownerArray[_numTypes] = newOwner;
        _typesProvided[_numTypes] = NO;
        _numTypes++;
    }
    _typesArray[_numTypes] = NULL;
    return YES;
}

/* Remove the old data and declare the types of the new data. The old
 * owner gets pasteboardChangedOwner:. Return the new change count. */
- (int)declareTypes:(const char *const *)newTypes num:(int)numTypes owner:newOwner
{
    id old = owner;

    [self _clear];
    owner = newOwner;
    _realChangeCount++;
    _ourChangeCount = _realChangeCount;
    [self _appendTypes:newTypes num:numTypes owner:newOwner];
    if (old && old != newOwner && [old respondsTo:@selector(pasteboardChangedOwner:)])
        [old pasteboardChangedOwner:self];
    return _realChangeCount;
}

/* Add types to the types that the pasteboard has. Return the change
 * count. */
- (int)addTypes:(const char *const *)newTypes num:(int)numTypes owner:newOwner
{
    [self _appendTypes:newTypes num:numTypes owner:newOwner];
    return _realChangeCount;
}

/* Return the change count. It increases each time that the types are
 * declared. */
- (int)changeCount
{
    return _realChangeCount;
}

/* Write the data of a declared type. Return nil if the type is not
 * declared or there is no memory. */
- writeType:(const char *)dataType data:(const char *)theData length:(int)numBytes
{
    int i = type_index(self, _typesArray, _numTypes, dataType);
    char *copy;

    if (i < 0 || numBytes < 0)
        return nil;
    copy = malloc(numBytes ? numBytes : 1);
    if (!copy)
        return nil;
    if (numBytes && theData)
        memcpy(copy, theData, numBytes);
    free(DATA->bytes[i]);
    DATA->bytes[i] = copy;
    DATA->lengths[i] = numBytes;
    _typesProvided[i] = YES;
    return self;
}

/* Write the data of a declared type from the start of a stream to its
 * end. */
- writeType:(const char *)dataType fromStream:(NXStream *)stream
{
    char *buf = NULL, *nb;
    int len = 0, max = 0, n;
    id result;

    if (!stream)
        return nil;
    NXSeek(stream, 0, NX_FROMSTART);
    for (;;) {
        if (len == max) {
            max = max ? max * 2 : 4096;
            nb = realloc(buf, max);
            if (!nb) {
                free(buf);
                return nil;
            }
            buf = nb;
        }
        n = NXRead(stream, buf + len, max - len);
        if (n <= 0)
            break;
        len += n;
    }
    result = [self writeType:dataType data:buf length:len];
    free(buf);
    return result;
}

/* Return the types, as a NULL-terminated list. */
- (const NXAtom *)types
{
    return _typesArray;
}

/* Return the first of the types that the pasteboard has, or NULL. If
 * numTypes is 0, the list ends with NULL. */
- (const char *)findAvailableTypeFrom:(const char *const *)types num:(int)numTypes
{
    int i, j;

    if (!types)
        return NULL;
    for (i = 0; numTypes > 0 ? i < numTypes : types[i] != NULL; i++) {
        j = type_index(self, _typesArray, _numTypes, types[i]);
        if (j >= 0)
            return _typesArray[j];
    }
    return NULL;
}

/* Read the data of a type. If the owner did not write it, ask the
 * owner (pasteboard:provideData:). The data is a copy: free it with
 * deallocatePasteboardData:length:. Return nil if there is no data. */
- readType:(const char *)dataType data:(char **)theData length:(int *)numBytes
{
    int i = type_index(self, _typesArray, _numTypes, dataType);
    id o;
    char *copy;

    if (theData)
        *theData = NULL;
    if (numBytes)
        *numBytes = 0;
    if (i < 0)
        return nil;
    if (!_typesProvided[i]) {
        o = _ownerArray[i] ? _ownerArray[i] : owner;
        if (o && [o respondsTo:@selector(pasteboard:provideData:)])
            [o pasteboard:self provideData:_typesArray[i]];
        if (!_typesProvided[i])
            return nil;
    }
    copy = malloc(DATA->lengths[i] + 1);
    if (!copy)
        return nil;
    memcpy(copy, DATA->bytes[i], DATA->lengths[i]);
    copy[DATA->lengths[i]] = 0;
    if (theData)
        *theData = copy;
    else
        free(copy);
    if (numBytes)
        *numBytes = DATA->lengths[i];
    return self;
}

/* Read the data of a type into a new memory stream. Close it with
 * NXCloseMemory(stream, NX_FREEBUFFER). Return NULL if there is no
 * data. */
- (NXStream *)readTypeToStream:(const char *)dataType
{
    char *data;
    int len;
    NXStream *s;

    if (![self readType:dataType data:&data length:&len])
        return NULL;
    s = NXOpenMemory(NULL, 0, NX_READWRITE);
    if (s) {
        NXWrite(s, data, len);
        NXSeek(s, 0, NX_FROMSTART);
    }
    free(data);
    return s;
}

/* Release the data that readType:data:length: gave. */
- deallocatePasteboardData:(char *)data length:(int)numBytes
{
    (void)numBytes;
    free(data);
    return self;
}

@end

@implementation Pasteboard (FileContents)

/* Write the contents of a file as the types NXFileContentsPboardType and
 * the file contents type of its extension. The pasteboard gets these
 * types if it does not have them. Return NO if the file cannot be read. */
- (BOOL)writeFileContents:(const char *)filename
{
    const char *types[2];
    NXStream *s;
    char *buf;
    int len, max;

    s = filename ? NXMapFile(filename, NX_READONLY) : NULL;
    if (!s)
        return NO;
    NXGetMemoryBuffer(s, &buf, &len, &max);
    types[0] = NXFileContentsPboardType;
    types[1] = NXCreateFileContentsPboardType(extension(filename));
    [self addTypes:types num:2 owner:owner];
    [self writeType:types[0] data:buf length:len];
    [self writeType:types[1] data:buf length:len];
    NXCloseMemory(s, NX_FREEBUFFER);
    return YES;
}

/* Write the data of a type to a file. A NULL type means the file
 * contents type of the extension of filename, or else
 * NXFileContentsPboardType. Return the file name (from malloc), or NULL. */
- (char *)readFileContentsType:(const char *)type toFile:(const char *)filename
{
    char *data;
    int len;
    FILE *f;
    char *result;

    if (!filename)
        return NULL;
    if (!type) {
        type = NXCreateFileContentsPboardType(extension(filename));
        if (type_index(self, _typesArray, _numTypes, type) < 0)
            type = NXFileContentsPboardType;
    }
    if (![self readType:type data:&data length:&len])
        return NULL;
    f = fopen(filename, "wb");
    if (!f) {
        free(data);
        return NULL;
    }
    if (len && fwrite(data, 1, len, f) != (size_t)len) {
        fclose(f);
        free(data);
        return NULL;
    }
    fclose(f);
    free(data);
    result = strdup(filename);
    return result;
}

@end

/* Write a color to a pasteboard as the type NXColorPboardType. The data
 * is a typed stream with the color. */
void
NXWriteColorToPasteboard(id pasteboard, NXColor color)
{
    NXStream *s = NXOpenMemory(NULL, 0, NX_WRITEONLY);
    NXTypedStream *ts;
    char *buf;
    int len, max;

    if (!s)
        return;
    ts = NXOpenTypedStream(s, NX_WRITEONLY);
    if (ts) {
        NXWriteColor(ts, color);
        NXCloseTypedStream(ts);
        NXGetMemoryBuffer(s, &buf, &len, &max);
        [pasteboard writeType:NXColorPboardType data:buf length:len];
    }
    NXCloseMemory(s, NX_FREEBUFFER);
}

/* Read a color from a pasteboard. Return black if there is no color. */
NXColor
NXReadColorFromPasteboard(id pasteboard)
{
    NXColor color = NXConvertGrayToColor(NX_BLACK);
    NXStream *s;
    NXTypedStream *ts;
    char *data;
    int len;

    if (![pasteboard readType:NXColorPboardType data:&data length:&len])
        return color;
    s = NXOpenMemory(data, len, NX_READONLY);
    if (s) {
        ts = NXOpenTypedStream(s, NX_READONLY);
        if (ts) {
            color = NXReadColor(ts);
            NXCloseTypedStream(ts);
        }
        NXCloseMemory(s, NX_SAVEBUFFER);
    }
    [pasteboard deallocatePasteboardData:data length:len];
    return color;
}
