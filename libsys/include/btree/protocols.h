/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Key comparison functions for B-trees (NeXTSTEP SDK). The SDK supplies
 * the C comparison functions; it does not supply the IXBTree classes. */
#ifndef _BTREE_PROTOCOLS_H_
#define _BTREE_PROTOCOLS_H_

/* Each function compares the key data1 (length1 bytes) with the key
 * data2 (length2 bytes). It returns a negative value, zero or a positive
 * value if data1 is less than, equal to or greater than data2. A plural
 * name (for example IXCompareLongs) compares arrays: element by element,
 * then the shorter array is less. */
#define IX_COMPARATOR(name)                                                         \
    int name(const void *data1, unsigned short length1, const void *data2,          \
             unsigned short length2, const void *context)

#ifdef __cplusplus
extern "C" {
#endif
IX_COMPARATOR(IXCompareStrings);
IX_COMPARATOR(IXCompareMonocaseStrings);
IX_COMPARATOR(IXCompareBytes);
IX_COMPARATOR(IXCompareUnsignedBytes);
IX_COMPARATOR(IXCompareShort);
IX_COMPARATOR(IXCompareShorts);
IX_COMPARATOR(IXCompareUnsignedShort);
IX_COMPARATOR(IXCompareUnsignedShorts);
IX_COMPARATOR(IXCompareLong);
IX_COMPARATOR(IXCompareLongs);
IX_COMPARATOR(IXCompareUnsignedLong);
IX_COMPARATOR(IXCompareUnsignedLongs);
IX_COMPARATOR(IXCompareFloat);
IX_COMPARATOR(IXCompareFloats);
IX_COMPARATOR(IXCompareDouble);
IX_COMPARATOR(IXCompareDoubles);
#ifdef __cplusplus
}
#endif

#endif /* _BTREE_PROTOCOLS_H_ */
