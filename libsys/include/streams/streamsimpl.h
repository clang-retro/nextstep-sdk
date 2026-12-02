/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Functions to make new types of streams (NeXTSTEP SDK). */
#ifndef STREAMS_IMPL_H
#define STREAMS_IMPL_H

#include <objc/zone.h>
#include <streams/streams.h>

#define NX_DEFAULTBUFSIZE (16 * 1024)

#ifdef __cplusplus
extern "C" {
#endif
NXStream *NXStreamCreate(int mode, int createBuf);
NXStream *NXStreamCreateFromZone(int mode, int createBuf, NXZone *zone);
void NXStreamDestroy(NXStream *stream);
void NXChangeBuffer(NXStream *stream);
int NXFill(NXStream *stream);
int NXDefaultWrite(NXStream *stream, const void *buf, int count);
int NXDefaultRead(NXStream *stream, void *buf, int count);
#ifdef __cplusplus
}
#endif

#endif /* STREAMS_IMPL_H */
