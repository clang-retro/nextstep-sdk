/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Byte orders (NeXTSTEP SDK). */
#ifndef _ARCHITECTURE_BYTE_ORDER_H_
#define _ARCHITECTURE_BYTE_ORDER_H_

/* The byte order of a processor or of data. */
enum NXByteOrder {
    NX_UnknownByteOrder,
    NX_LittleEndian,
    NX_BigEndian
};

/* Return the byte order of this processor. */
static __inline__ enum NXByteOrder
NXHostByteOrder(void)
{
#ifdef __BIG_ENDIAN__
    return NX_BigEndian;
#else
    return NX_LittleEndian;
#endif
}

/* Swap the bytes of a 16-bit value. */
static __inline__ unsigned short
NXSwapShort(unsigned short x)
{
    return (unsigned short)((x << 8) | (x >> 8));
}

/* Swap the bytes of a 32-bit value. */
static __inline__ unsigned long
NXSwapLong(unsigned long x)
{
    return __builtin_bswap32((unsigned int)x);
}

/* Swap the bytes of an int. */
static __inline__ unsigned int
NXSwapInt(unsigned int x)
{
    return __builtin_bswap32(x);
}

#endif /* _ARCHITECTURE_BYTE_ORDER_H_ */
