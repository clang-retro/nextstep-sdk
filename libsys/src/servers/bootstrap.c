/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The client calls of the bootstrap server (message ids 400 to 410; 400,
 * 401 and 406 are not used). A name is a long-form string item of 128
 * bytes. An array of names is out of line. */
#include <servers/bootstrap.h>
#include <string.h>

#include "../mach/mig.h"

/* Add a service name as a long-form string item of 128 bytes. */
static void
put_name(struct nx_mig *m, const char *name)
{
    name_t buf;

    memset(buf, 0, sizeof(buf));
    strncpy(buf, name, sizeof(buf) - 1);
    __nx_mig_put_long(m, MSG_TYPE_STRING, 8 * sizeof(buf), 1, buf);
}

/* Send a request with one name and get one port: the form of
 * bootstrap_check_in, bootstrap_look_up and bootstrap_create_service. */
static kern_return_t
name_to_port(port_t bootstrap_port, int id, const char *name, port_t *port)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, bootstrap_port, id);
    put_name(&m, name);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, port, 1, NULL);
    return r;
}

/* bootstrap_check_in: MIG request 402. */
kern_return_t
bootstrap_check_in(port_t bootstrap_port, name_t service_name, port_all_t *service_port)
{
    return name_to_port(bootstrap_port, 402, service_name, service_port);
}

/* bootstrap_register: MIG request 403. */
kern_return_t
bootstrap_register(port_t bootstrap_port, name_t service_name, port_t service_port)
{
    struct nx_mig m;

    __nx_mig_begin(&m, bootstrap_port, 403);
    put_name(&m, service_name);
    NX_MIG_PORT(&m, service_port);
    return __nx_mig_call(&m);
}

/* bootstrap_look_up: MIG request 404. */
kern_return_t
bootstrap_look_up(port_t bootstrap_port, name_t service_name, port_t *service_port)
{
    return name_to_port(bootstrap_port, 404, service_name, service_port);
}

/* bootstrap_look_up_array: MIG request 405. */
kern_return_t
bootstrap_look_up_array(port_t bootstrap_port, name_array_t service_names,
                        unsigned int service_namesCnt, port_array_t *service_ports,
                        unsigned int *service_portsCnt, boolean_t *all_services_known)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, bootstrap_port, 405);
    __nx_mig_put_ool(&m, MSG_TYPE_STRING, 8 * sizeof(name_t), service_namesCnt, service_names);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, service_ports, 0, service_portsCnt);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, all_services_known, 1, NULL);
    return r;
}

/* bootstrap_status: MIG request 407. */
kern_return_t
bootstrap_status(port_t bootstrap_port, name_t service_name, boolean_t *service_active)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, bootstrap_port, 407);
    put_name(&m, service_name);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, service_active, 1, NULL);
    return r;
}

/* bootstrap_info: MIG request 408. */
kern_return_t
bootstrap_info(port_t bootstrap_port, name_array_t *service_names, unsigned int *service_namesCnt,
               name_array_t *server_names, unsigned int *server_namesCnt,
               bool_array_t *service_active, unsigned int *service_activeCnt)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, bootstrap_port, 408);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, service_names, 0, service_namesCnt);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, server_names, 0, server_namesCnt);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, service_active, 0, service_activeCnt);
    return r;
}

/* bootstrap_subset: MIG request 409. */
kern_return_t
bootstrap_subset(port_t bootstrap_port, port_t requestor_port, port_t *subset_port)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, bootstrap_port, 409);
    NX_MIG_PORT(&m, requestor_port);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, subset_port, 1, NULL);
    return r;
}

/* bootstrap_create_service: MIG request 410. */
kern_return_t
bootstrap_create_service(port_t bootstrap_port, name_t service_name, port_t *service_port)
{
    return name_to_port(bootstrap_port, 410, service_name, service_port);
}

/* Get a bootstrap port with no privileges: a subset of bootstrap_port
 * that lives while this task lives. */
kern_return_t
bootstrap_get_unpriv_port(port_t bootstrap_port, port_t *unpriv_port)
{
    return bootstrap_subset(bootstrap_port, task_self(), unpriv_port);
}
