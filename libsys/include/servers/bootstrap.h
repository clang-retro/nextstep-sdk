/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The client calls of the bootstrap server (MIG subsystem 400). Send
 * them to bootstrap_port. A server checks in a service name and gets the
 * receive rights of its port. A client looks up the name and gets the
 * send rights.
 */
#ifndef _bootstrap
#define _bootstrap

#include <mach/kern_return.h>
#include <mach/message.h>
#include <mach/port.h>
#include <servers/bootstrap_defs.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Get all the rights of the port of a service that the server knows. */
extern kern_return_t bootstrap_check_in(port_t bootstrap_port, name_t service_name,
                                        port_all_t *service_port);
/* Give the name service_name to service_port. */
extern kern_return_t bootstrap_register(port_t bootstrap_port, name_t service_name,
                                        port_t service_port);
/* Get the send rights of the port of service_name. */
extern kern_return_t bootstrap_look_up(port_t bootstrap_port, name_t service_name,
                                       port_t *service_port);
/* Look up service_namesCnt names. all_services_known is FALSE if a name
 * is not known (its port is PORT_NULL). */
extern kern_return_t bootstrap_look_up_array(port_t bootstrap_port, name_array_t service_names,
                                             unsigned int service_namesCnt,
                                             port_array_t *service_ports,
                                             unsigned int *service_portsCnt,
                                             boolean_t *all_services_known);
/* Find if the server of service_name is active. */
extern kern_return_t bootstrap_status(port_t bootstrap_port, name_t service_name,
                                      boolean_t *service_active);
/* Get the names, the servers and the states of all the services. */
extern kern_return_t bootstrap_info(port_t bootstrap_port, name_array_t *service_names,
                                    unsigned int *service_namesCnt, name_array_t *server_names,
                                    unsigned int *server_namesCnt, bool_array_t *service_active,
                                    unsigned int *service_activeCnt);
/* Make a bootstrap port that lives while requestor_port lives. */
extern kern_return_t bootstrap_subset(port_t bootstrap_port, port_t requestor_port,
                                      port_t *subset_port);
/* Make a service that has no server yet. */
extern kern_return_t bootstrap_create_service(port_t bootstrap_port, name_t service_name,
                                              port_t *service_port);

#ifdef __cplusplus
}
#endif

#endif /* _bootstrap */
