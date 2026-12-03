/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * A small TIFF reader and writer. The reader reads the stream from its
 * current position to the end into memory, then finds the image
 * directory of the image. It knows no compression, PackBits and LZW
 * (with the horizontal predictor). The writer writes one big-endian
 * image with no compression.
 */
#include <appkit/tiff.h>
#include <stdlib.h>
#include <string.h>

/* TIFF tags. */
enum {
    T_SUBFILE = 254,
    T_WIDTH = 256,
    T_HEIGHT = 257,
    T_BPS = 258,
    T_COMPRESSION = 259,
    T_PHOTOMETRIC = 262,
    T_STRIPOFFSETS = 273,
    T_SPP = 277,
    T_ROWSPERSTRIP = 278,
    T_STRIPBYTECOUNTS = 279,
    T_PLANAR = 284,
    T_PREDICTOR = 317,
    T_EXTRASAMPLES = 338
};

/* TIFF field types. */
enum { F_BYTE = 1, F_SHORT = 3, F_LONG = 4 };

/* The bytes of a TIFF file in memory. */
typedef struct {
    unsigned char *p;
    unsigned long n;
    int little;
} buf;

/* Read the rest of the stream into b. Return 0 on success. */
static int
load(NXStream *s, buf *b)
{
    unsigned long cap = 8192;
    int got;

    b->n = 0;
    b->p = malloc(cap);
    if (!b->p)
        return NX_ALLOC_ERROR;
    for (;;) {
        if (b->n == cap) {
            unsigned char *q = realloc(b->p, cap * 2);
            if (!q) {
                free(b->p);
                return NX_ALLOC_ERROR;
            }
            b->p = q;
            cap *= 2;
        }
        got = NXRead(s, b->p + b->n, (int)(cap - b->n));
        if (got <= 0)
            break;
        b->n += got;
    }
    return 0;
}

/* Get a 16-bit value at offset o, or 0 if o is out of the file. */
static unsigned
get16(const buf *b, unsigned long o)
{
    if (o + 2 > b->n)
        return 0;
    return b->little ? b->p[o] | b->p[o + 1] << 8 : b->p[o] << 8 | b->p[o + 1];
}

/* Get a 32-bit value at offset o, or 0 if o is out of the file. */
static unsigned long
get32(const buf *b, unsigned long o)
{
    if (o + 4 > b->n)
        return 0;
    if (b->little)
        return (unsigned long)b->p[o] | (unsigned long)b->p[o + 1] << 8 |
               (unsigned long)b->p[o + 2] << 16 | (unsigned long)b->p[o + 3] << 24;
    return (unsigned long)b->p[o] << 24 | (unsigned long)b->p[o + 1] << 16 |
           (unsigned long)b->p[o + 2] << 8 | b->p[o + 3];
}

/* Get value i of the field of the directory entry at e. */
static unsigned long
field(const buf *b, unsigned long e, unsigned i)
{
    unsigned type = get16(b, e + 2);
    unsigned long count = get32(b, e + 4);
    unsigned size = type == F_SHORT ? 2 : type == F_LONG ? 4 : 1;
    unsigned long o = size * count <= 4 ? e + 8 : get32(b, e + 8);

    if (i >= count)
        return 0;
    o += (unsigned long)i * size;
    if (type == F_SHORT)
        return get16(b, o);
    if (type == F_LONG)
        return get32(b, o);
    return o < b->n ? b->p[o] : 0;
}

/* Fill info for image number n of the file in b. Return 0 or an error.
 * predictor gets the predictor value. */
static int
parse(const buf *b, int n, NXTIFFInfo *info, int *predictor)
{
    unsigned long ifd, e, want = 0, offsets = 0, counts = 0;
    unsigned entries, i, photo = 1, extra = 0;
    int k, strips;

    memset(info, 0, sizeof(*info));
    info->imageNumber = n;
    if (b->n < 8 || (memcmp(b->p, "II", 2) != 0 && memcmp(b->p, "MM", 2) != 0))
        return NX_BAD_TIFF_FORMAT;
    info->endian = b->little ? NX_LITTLEENDIAN : NX_BIGENDIAN;
    info->version = get16(b, 2);
    if (info->version != 42)
        return NX_BAD_TIFF_FORMAT;
    info->firstIFD = get32(b, 4);
    for (ifd = info->firstIFD, k = 0; ifd && ifd < b->n && k < 1000; k++) {
        if (k == n)
            want = ifd;
        ifd = get32(b, ifd + 2 + 12 * get16(b, ifd));
    }
    info->numImages = k;
    if (n < 0 || n >= k)
        return NX_IMAGE_NOT_FOUND;
    info->image.bitsPerSample = 1;
    info->image.samplesPerPixel = 1;
    info->image.planarConfig = NX_MESHED;
    info->compression = NX_TIFF_COMPRESSION_NONE;
    info->rowsPerStrip = 0;
    *predictor = 1;
    entries = get16(b, want);
    for (i = 0; i < entries; i++) {
        e = want + 2 + 12 * i;
        switch (get16(b, e)) {
        case T_SUBFILE:
            info->subfileType = field(b, e, 0);
            break;
        case T_WIDTH:
            info->image.width = field(b, e, 0);
            break;
        case T_HEIGHT:
            info->image.height = field(b, e, 0);
            break;
        case T_BPS:
            info->image.bitsPerSample = field(b, e, 0);
            break;
        case T_COMPRESSION:
            info->compression = field(b, e, 0);
            break;
        case T_PHOTOMETRIC:
            photo = field(b, e, 0);
            break;
        case T_STRIPOFFSETS:
            offsets = e;
            break;
        case T_SPP:
            info->image.samplesPerPixel = field(b, e, 0);
            break;
        case T_ROWSPERSTRIP:
            info->rowsPerStrip = field(b, e, 0);
            break;
        case T_STRIPBYTECOUNTS:
            counts = e;
            break;
        case T_PLANAR:
            info->image.planarConfig = field(b, e, 0) == 2 ? NX_PLANAR : NX_MESHED;
            break;
        case T_PREDICTOR:
            *predictor = field(b, e, 0);
            break;
        case T_EXTRASAMPLES:
            extra = get32(b, e + 4);
            break;
        }
    }
    if (info->image.width <= 0 || info->image.height <= 0 || !offsets)
        return NX_BAD_TIFF_FORMAT;
    if (info->rowsPerStrip <= 0 || info->rowsPerStrip > info->image.height)
        info->rowsPerStrip = info->image.height;
    switch (info->image.bitsPerSample) {
    case 1:
    case 2:
    case 4:
    case 8:
        break;
    default:
        return NX_FORMAT_NOT_YET_SUPPORTED;
    }
    if (info->image.samplesPerPixel < 1 || info->image.samplesPerPixel > 5)
        return NX_FORMAT_NOT_YET_SUPPORTED;
    switch (photo) {
    case 0:
        info->image.photoInterp = 0;
        break;
    case 1:
        info->image.photoInterp = NX_MONOTONICMASK;
        break;
    case 2:
        info->image.photoInterp = NX_COLORMASK | NX_MONOTONICMASK;
        break;
    case 5:
        info->image.photoInterp = NX_COLORMASK;
        break;
    default:
        return NX_FORMAT_NOT_YET_SUPPORTED;
    }
    if (extra || info->image.samplesPerPixel == 2 ||
        (photo == 2 && info->image.samplesPerPixel == 4))
        info->image.photoInterp |= NX_ALPHAMASK;
    strips = (info->image.height + info->rowsPerStrip - 1) / info->rowsPerStrip;
    if (info->image.planarConfig == NX_PLANAR)
        strips *= info->image.samplesPerPixel;
    if (strips > NX_PAGEHEIGHT)
        return NX_FORMAT_NOT_YET_SUPPORTED;
    info->stripsPerImage = strips;
    for (k = 0; k < strips; k++) {
        info->stripOffsets[k] = field(b, offsets, k);
        info->stripByteCounts[k] =
            counts ? field(b, counts, k) : (unsigned)(b->n - field(b, offsets, k));
    }
    return 0;
}

/* Return the bytes of one row of one plane (planar) or of all samples
 * (meshed). */
static unsigned long
row_bytes(const NXImageInfo *im)
{
    int spp = im->planarConfig == NX_PLANAR ? 1 : im->samplesPerPixel;

    return ((unsigned long)im->width * im->bitsPerSample * spp + 7) / 8;
}

/* Decode PackBits data. Return the bytes written. */
static unsigned long
unpack_bits(const unsigned char *in, unsigned long n, unsigned char *out, unsigned long max)
{
    unsigned long i = 0, o = 0;

    while (i < n && o < max) {
        signed char c = (signed char)in[i++];
        if (c >= 0) {
            unsigned long len = (unsigned long)c + 1;
            if (i + len > n)
                len = n - i;
            if (o + len > max)
                len = max - o;
            memcpy(out + o, in + i, len);
            i += len;
            o += len;
        } else if (c != -128 && i < n) {
            unsigned long len = 1 - c;
            if (o + len > max)
                len = max - o;
            memset(out + o, in[i++], len);
            o += len;
        }
    }
    return o;
}

/* Decode LZW data (codes of 9 to 12 bits, high bit first). Return the
 * bytes written. */
static unsigned long
unpack_lzw(const unsigned char *in, unsigned long n, unsigned char *out, unsigned long max)
{
    static unsigned short prefix[4096];
    static unsigned char suffix[4096], first[4096];
    static unsigned short length[4096];
    unsigned long bitpos = 0, o = 0;
    int next = 258, width = 9, old = -1, code, i;

    for (i = 0; i < 256; i++) {
        suffix[i] = first[i] = (unsigned char)i;
        length[i] = 1;
    }
    while (o < max) {
        unsigned long byte = bitpos >> 3;
        unsigned v;
        if (bitpos + width > n * 8)
            break;
        v = (unsigned)in[byte] << 16 | (byte + 1 < n ? in[byte + 1] << 8 : 0) |
            (byte + 2 < n ? in[byte + 2] : 0);
        code = (v >> (24 - width - (bitpos & 7))) & ((1 << width) - 1);
        bitpos += width;
        if (code == 257)
            break;
        if (code == 256) {
            next = 258;
            width = 9;
            old = -1;
            continue;
        }
        if (old < 0) {
            if (code > 255)
                break;
            out[o++] = (unsigned char)code;
            old = code;
            continue;
        }
        if (code < next) {
            int c = code;
            unsigned long len = length[c], k;
            if (o + len > max)
                break;
            for (k = len; k > 0; k--) {
                out[o + k - 1] = suffix[c];
                c = prefix[c];
            }
            o += len;
            if (next < 4096) {
                prefix[next] = old;
                suffix[next] = first[code];
                first[next] = first[old];
                length[next] = length[old] + 1;
                next++;
            }
        } else if (code == next && next < 4096) {
            int c = old;
            unsigned long len = length[old] + 1, k;
            if (o + len > max)
                break;
            prefix[next] = old;
            suffix[next] = first[old];
            first[next] = first[old];
            length[next] = len;
            next++;
            out[o + len - 1] = first[old];
            for (k = len - 1; k > 0; k--) {
                out[o + k - 1] = suffix[c];
                c = prefix[c];
            }
            o += len;
        } else {
            break;
        }
        old = code;
        if (next + 1 >= (1 << width) && width < 12)
            width++;
    }
    return o;
}

/* Undo the horizontal predictor for 8-bit samples. */
static void
unpredict(unsigned char *data, const NXImageInfo *im, unsigned long rows)
{
    int spp = im->planarConfig == NX_PLANAR ? 1 : im->samplesPerPixel;
    unsigned long rb = row_bytes(im), r, i;

    for (r = 0; r < rows; r++) {
        unsigned char *row = data + r * rb;
        for (i = spp; i < rb; i++)
            row[i] = (unsigned char)(row[i] + row[i - spp]);
    }
}

/* Read the data of image number imageNumber into info. */
int
NXGetTIFFInfo(int imageNumber, NXStream *s, NXTIFFInfo *info)
{
    buf b;
    int predictor, err;

    err = load(s, &b);
    if (err) {
        info->error = err;
        return 0;
    }
    b.little = b.n >= 2 && b.p[0] == 'I';
    err = parse(&b, imageNumber, info, &predictor);
    free(b.p);
    info->error = err;
    return err == 0;
}

/* Read the pixels of image number imageNumber. */
void *
NXReadTIFF(int imageNumber, NXStream *s, NXTIFFInfo *info, void *data)
{
    buf b;
    int predictor, err, k, planes;
    unsigned long rb, plane_size, size, done = 0;
    unsigned char *out;

    err = load(s, &b);
    if (err) {
        info->error = err;
        return NULL;
    }
    b.little = b.n >= 2 && b.p[0] == 'I';
    err = parse(&b, imageNumber, info, &predictor);
    if (!err && info->compression != NX_TIFF_COMPRESSION_NONE &&
        info->compression != NX_TIFF_COMPRESSION_PACKBITS &&
        info->compression != NX_TIFF_COMPRESSION_LZW)
        err = NX_COMPRESSION_NOT_YET_SUPPORTED;
    if (!err && predictor == 2 && info->image.bitsPerSample != 8)
        err = NX_FORMAT_NOT_YET_SUPPORTED;
    if (err) {
        free(b.p);
        info->error = err;
        return NULL;
    }
    rb = row_bytes(&info->image);
    planes = info->image.planarConfig == NX_PLANAR ? info->image.samplesPerPixel : 1;
    plane_size = rb * info->image.height;
    size = plane_size * planes;
    out = data ? data : malloc(size ? size : 1);
    if (!out) {
        free(b.p);
        info->error = NX_ALLOC_ERROR;
        return NULL;
    }
    memset(out, 0, size);
    for (k = 0; k < info->stripsPerImage; k++) {
        int per_plane = info->stripsPerImage / planes;
        int plane = k / per_plane, strip = k % per_plane;
        unsigned long start = plane * plane_size + (unsigned long)strip * info->rowsPerStrip * rb;
        unsigned long want = plane * plane_size + plane_size - start, got;
        unsigned long off = info->stripOffsets[k], cnt = info->stripByteCounts[k];
        if (want > (unsigned long)info->rowsPerStrip * rb)
            want = (unsigned long)info->rowsPerStrip * rb;
        if (off > b.n)
            continue;
        if (cnt > b.n - off)
            cnt = b.n - off;
        if (info->compression == NX_TIFF_COMPRESSION_PACKBITS)
            got = unpack_bits(b.p + off, cnt, out + start, want);
        else if (info->compression == NX_TIFF_COMPRESSION_LZW)
            got = unpack_lzw(b.p + off, cnt, out + start, want);
        else {
            got = cnt < want ? cnt : want;
            memcpy(out + start, b.p + off, got);
        }
        if (predictor == 2)
            unpredict(out + start, &info->image, want / rb);
        done += got;
    }
    free(b.p);
    info->error = 0;
    (void)done;
    return out;
}

/* Put a 16-bit big-endian value. */
static void
put16(unsigned char *p, unsigned v)
{
    p[0] = (unsigned char)(v >> 8);
    p[1] = (unsigned char)v;
}

/* Put a 32-bit big-endian value. */
static void
put32(unsigned char *p, unsigned long v)
{
    p[0] = (unsigned char)(v >> 24);
    p[1] = (unsigned char)(v >> 16);
    p[2] = (unsigned char)(v >> 8);
    p[3] = (unsigned char)v;
}

/* Put a directory entry with one value, or with an offset. */
static unsigned char *
entry(unsigned char *p, unsigned tag, unsigned type, unsigned long count, unsigned long value)
{
    put16(p, tag);
    put16(p + 2, type);
    put32(p + 4, count);
    if (type == F_SHORT && count == 1) {
        put16(p + 8, value);
        put16(p + 10, 0);
    } else {
        put32(p + 8, value);
    }
    return p + 12;
}

/* Write an image with no compression. */
void
NXWriteTIFF(NXStream *s, NXImageInfo *image, void *data)
{
    unsigned char head[8 + 2 + 12 * 13 + 4 + 3 * 4 * 5], *p;
    int spp = image->samplesPerPixel, planes, i, n = 0;
    unsigned long rb, plane_size, ext, dataoff, photo;
    int alpha = (image->photoInterp & NX_ALPHAMASK) != 0;

    if (spp < 1 || spp > 5)
        return;
    rb = row_bytes(image);
    planes = image->planarConfig == NX_PLANAR ? spp : 1;
    plane_size = rb * image->height;
    if (image->photoInterp & NX_COLORMASK)
        photo = (spp - alpha) == 4 ? 5 : 2;
    else
        photo = (image->photoInterp & NX_MONOTONICMASK) ? 1 : 0;
    /* Layout: header, directory, arrays (bits per sample, offsets,
     * counts), pixels. */
    ext = 8 + 2 + 12 * 13 + 4;
    memset(head, 0, sizeof(head));
    memcpy(head, "MM", 2);
    put16(head + 2, 42);
    put32(head + 4, 8);
    p = head + 10;
    {
        unsigned long bps_off = ext, off_off = ext + 2 * spp, cnt_off = off_off + 4 * planes;
        dataoff = cnt_off + 4 * planes;
        p = entry(p, T_SUBFILE, F_LONG, 1, 0), n++;
        p = entry(p, T_WIDTH, F_LONG, 1, image->width), n++;
        p = entry(p, T_HEIGHT, F_LONG, 1, image->height), n++;
        p = entry(p, T_BPS, F_SHORT, spp, spp == 1 ? 0 : spp == 2 ? 0 : bps_off), n++;
        if (spp <= 2) {
            put16(p - 4, image->bitsPerSample);
            put16(p - 2, spp == 2 ? image->bitsPerSample : 0);
        }
        p = entry(p, T_COMPRESSION, F_SHORT, 1, 1), n++;
        p = entry(p, T_PHOTOMETRIC, F_SHORT, 1, photo), n++;
        p = entry(p, T_STRIPOFFSETS, F_LONG, planes, planes == 1 ? dataoff : off_off), n++;
        p = entry(p, T_SPP, F_SHORT, 1, spp), n++;
        p = entry(p, T_ROWSPERSTRIP, F_LONG, 1, image->height), n++;
        p = entry(p, T_STRIPBYTECOUNTS, F_LONG, planes, planes == 1 ? plane_size : cnt_off), n++;
        p = entry(p, T_PLANAR, F_SHORT, 1, planes == 1 ? 1 : 2), n++;
        if (alpha)
            p = entry(p, T_EXTRASAMPLES, F_SHORT, 1, 1), n++;
        put16(head + 8, n);
        put32(p, 0);
        p = head + ext;
        for (i = 0; i < spp; i++, p += 2)
            put16(p, image->bitsPerSample);
        for (i = 0; i < planes; i++, p += 4)
            put32(p, dataoff + i * plane_size);
        for (i = 0; i < planes; i++, p += 4)
            put32(p, plane_size);
    }
    NXWrite(s, head, (int)dataoff);
    NXWrite(s, data, (int)(plane_size * planes));
}
