/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Read and write TIFF images. The reader knows images with no
 * compression, PackBits compression and LZW compression. The writer
 * writes images with no compression.
 */
#ifndef TIFF_H
#define TIFF_H

#include <appkit/graphics.h>
#include <streams/streams.h>

/* The largest number of strips in an image. */
#define NX_PAGEHEIGHT 2048

#define NX_BIGENDIAN 0
#define NX_LITTLEENDIAN 1

/* The values of the error field. */
#define NX_BAD_TIFF_FORMAT 1
#define NX_IMAGE_NOT_FOUND 2
#define NX_ALLOC_ERROR 3
#define NX_FORMAT_NOT_YET_SUPPORTED 4
#define NX_FILE_IO_ERROR 5
#define NX_COMPRESSION_NOT_YET_SUPPORTED 6
#define NX_TIFF_CANT_APPEND 7

/* The compression values. */
#define NX_TIFF_COMPRESSION_NONE 1
#define NX_TIFF_COMPRESSION_CCITTFAX3 3
#define NX_TIFF_COMPRESSION_CCITTFAX4 4
#define NX_TIFF_COMPRESSION_LZW 5
#define NX_TIFF_COMPRESSION_JPEG 6
#define NX_TIFF_COMPRESSION_NEXT 32766
#define NX_TIFF_COMPRESSION_PACKBITS 32773
#define NX_TIFF_COMPRESSION_OLDJPEG 32865

/* The format of the data of an image. */
typedef struct _NXImageInfo {
    int width;           /* the width in pixels */
    int height;          /* the height in pixels */
    int bitsPerSample;   /* the bits of each sample */
    int samplesPerPixel; /* the samples (channels) of each pixel */
    int planarConfig;    /* NX_MESHED or NX_PLANAR */
    int photoInterp;     /* NX_MONOTONICMASK, NX_COLORMASK and NX_ALPHAMASK */
} NXImageInfo;

/* The data of one image of a TIFF file. */
typedef struct _NXTIFFInfo {
    int imageNumber;
    NXImageInfo image;
    int subfileType;
    int rowsPerStrip;
    int stripsPerImage;
    int compression;
    int numImages; /* the number of images in the file */
    int endian;    /* NX_BIGENDIAN or NX_LITTLEENDIAN */
    int version;   /* 42 */
    int error;     /* 0 or an error value */
    int firstIFD;  /* the offset of the first image directory */
    unsigned int stripOffsets[NX_PAGEHEIGHT];
    unsigned int stripByteCounts[NX_PAGEHEIGHT];
} NXTIFFInfo;

#ifdef __cplusplus
extern "C" {
#endif

/* Read the data of image imageNumber (from 0) into info. Return 1 on
 * success, or 0 and set info->error. */
extern int NXGetTIFFInfo(int imageNumber, NXStream *s, NXTIFFInfo *info);
/* Read image imageNumber into data, or into memory from malloc if data
 * is NULL. Each row starts on a byte. Planar data has one plane after
 * the other. Return the data, or NULL and set info->error. */
extern void *NXReadTIFF(int imageNumber, NXStream *s, NXTIFFInfo *info, void *data);
/* Write an image with no compression. For planar data, data points to
 * the planes, one after the other. */
extern void NXWriteTIFF(NXStream *s, NXImageInfo *image, void *data);

#ifdef __cplusplus
}
#endif

#endif /* TIFF_H */
