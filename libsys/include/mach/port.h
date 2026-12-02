/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Mach port names and port types (NeXTSTEP SDK). */
#ifndef _MACH_PORT_H_
#define _MACH_PORT_H_

#include <mach/boolean.h>

typedef int port_name_t;
typedef port_name_t port_set_name_t;
typedef port_name_t port_t;
typedef port_t port_all_t;
typedef port_name_t *port_name_array_t;
typedef int port_type_t;
typedef port_type_t *port_type_array_t;
typedef port_t *port_array_t;

#define PORT_NULL     ((port_name_t)0)
#define PORT_ENABLED  ((port_set_name_t)-1)
#define PORT_BACKLOG_DEFAULT 5
#define PORT_BACKLOG_MAX     16

#define PORT_TYPE_NONE         0
#define PORT_TYPE_SEND         1
#define PORT_TYPE_RECEIVE      3
#define PORT_TYPE_OWN          5
#define PORT_TYPE_RECEIVE_OWN  7
#define PORT_TYPE_SET          9
#define PORT_TYPE_LAST         10

#define PORT_VALID(name) ((name) != PORT_NULL)

#endif /* _MACH_PORT_H_ */
