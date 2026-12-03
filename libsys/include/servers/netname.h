/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The client calls of the network name service (MIG subsystem 1040).
 * Send them to name_server_port. The host name "" or "*" means the
 * local host.
 */
#ifndef _netname
#define _netname

#include <mach/kern_return.h>
#include <mach/message.h>
#include <mach/port.h>
#include <servers/netname_defs.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Give the name port_name to the port port_id. Use signature to check out. */
extern kern_return_t netname_check_in(port_t server_port, netname_name_t port_name,
                                      port_t signature, port_t port_id);
/* Find the port that has the name port_name on the host host_name. */
extern kern_return_t netname_look_up(port_t server_port, netname_name_t host_name,
                                     netname_name_t port_name, port_t *port_id);
/* Remove the name port_name. The signature must be the one of the check-in. */
extern kern_return_t netname_check_out(port_t server_port, netname_name_t port_name,
                                       port_t signature);
/* Get the version string of the name server. */
extern kern_return_t netname_version(port_t server_port, netname_name_t version);

#ifdef __cplusplus
}
#endif

#endif /* _netname */
