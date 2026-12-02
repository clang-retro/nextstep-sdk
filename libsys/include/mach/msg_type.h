/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Type names of the data in Mach messages (NeXTSTEP SDK). */
#ifndef _MACH_MSG_TYPE_H_
#define _MACH_MSG_TYPE_H_

#define MSG_TYPE_UNSTRUCTURED   0
#define MSG_TYPE_BIT            0
#define MSG_TYPE_BOOLEAN        0
#define MSG_TYPE_INTEGER_16     1
#define MSG_TYPE_INTEGER_32     2
#define MSG_TYPE_PORT_OWNERSHIP 3
#define MSG_TYPE_PORT_RECEIVE   4
#define MSG_TYPE_PORT_ALL       5
#define MSG_TYPE_PORT           6
#define MSG_TYPE_CHAR           8
#define MSG_TYPE_BYTE           9
#define MSG_TYPE_INTEGER_8      9
#define MSG_TYPE_REAL           10
#define MSG_TYPE_STRING         12
#define MSG_TYPE_STRING_C       12
#define MSG_TYPE_PORT_NAME      15
#define MSG_TYPE_LAST           16

#endif /* _MACH_MSG_TYPE_H_ */
