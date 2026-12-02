/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Typed streams: archives of typed values and objects (NeXTSTEP SDK). */
#ifndef _OBJC_TYPEDSTREAM_H_
#define _OBJC_TYPEDSTREAM_H_

#include <objc/objc.h>
#include <objc/zone.h>
#include <streams/streams.h>

/* An open typed stream. The structure is private. */
typedef struct _NXTypedStream NXTypedStream;

#define NXSYSTEMVERSION082 82
#define NXSYSTEMVERSION083 83
#define NXSYSTEMVERSION090 90
#define NXSYSTEMVERSION0900 900
#define NXSYSTEMVERSION0901 901
#define NXSYSTEMVERSION0905 905
#define NXSYSTEMVERSION0930 930
#define NXSYSTEMVERSION NXSYSTEMVERSION0930

#define TYPEDSTREAM_ERROR_RBASE 8000

enum TypedstreamErrors {
    TYPEDSTREAM_CALLER_ERROR = TYPEDSTREAM_ERROR_RBASE,
    TYPEDSTREAM_FILE_INCONSISTENCY,
    TYPEDSTREAM_CLASS_ERROR,
    TYPEDSTREAM_TYPE_DESCRIPTOR_ERROR,
    TYPEDSTREAM_WRITE_REFERENCE_ERROR,
    TYPEDSTREAM_INTERNAL_ERROR
};

#ifdef __cplusplus
extern "C" {
#endif

NXTypedStream *NXOpenTypedStream(NXStream *physical, int mode);
NXTypedStream *NXOpenTypedStreamForFile(const char *fileName, int mode);
void NXSetTypedStreamZone(NXTypedStream *stream, NXZone *zone);
NXZone *NXGetTypedStreamZone(NXTypedStream *stream);
BOOL NXEndOfTypedStream(NXTypedStream *stream);
void NXFlushTypedStream(NXTypedStream *stream);
void NXCloseTypedStream(NXTypedStream *stream);
void NXWriteType(NXTypedStream *stream, const char *type, const void *data);
void NXReadType(NXTypedStream *stream, const char *type, void *data);
void NXWriteTypes(NXTypedStream *stream, const char *type, ...);
void NXReadTypes(NXTypedStream *stream, const char *type, ...);
void NXWriteArray(NXTypedStream *stream, const char *itemType, int count, const void *data);
void NXReadArray(NXTypedStream *stream, const char *itemType, int count, void *data);
void NXWriteObject(NXTypedStream *stream, id object);
id NXReadObject(NXTypedStream *stream);
void NXWriteRootObject(NXTypedStream *stream, id object);
void NXWriteObjectReference(NXTypedStream *stream, id object);
char *NXWriteRootObjectToBuffer(id object, int *length);
id NXReadObjectFromBuffer(const char *buffer, int length);
id NXReadObjectFromBufferWithZone(const char *buffer, int length, NXZone *zone);
void NXFreeObjectBuffer(char *buffer, int length);
int NXSystemVersion(NXTypedStream *stream);
int NXTypedStreamClassVersion(NXTypedStream *stream, const char *className);
BOOL NXTypedStreamIsSwapped(NXTypedStream *stream);

#ifdef __cplusplus
}
#endif

#endif /* _OBJC_TYPEDSTREAM_H_ */
