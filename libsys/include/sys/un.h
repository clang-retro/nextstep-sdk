/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* UNIX domain socket addresses (NeXTSTEP SDK). */
#ifndef _SYS_UN_H_
#define _SYS_UN_H_

#include <sys/socket.h>

/* A UNIX domain socket address: a path in the file system. */
struct sockaddr_un {
    unsigned short sun_family;
    char sun_path[108];
};

#endif /* _SYS_UN_H_ */
