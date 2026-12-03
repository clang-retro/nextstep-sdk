/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The client calls of the network name service (message ids 1040 to
 * 1043). A name is a long-form string item of 80 bytes. */
#include <servers/netname.h>
#include <string.h>

#include "../mach/mig.h"

/* Add a name as a long-form string item of 80 bytes. */
static void
put_name(struct nx_mig *m, const char *name)
{
    netname_name_t buf;

    memset(buf, 0, sizeof(buf));
    strncpy(buf, name, sizeof(buf) - 1);
    __nx_mig_put_long(m, MSG_TYPE_STRING, 8 * sizeof(buf), 1, buf);
}

/* netname_check_in: MIG request 1040. */
kern_return_t
netname_check_in(port_t server_port, netname_name_t port_name, port_t signature, port_t port_id)
{
    struct nx_mig m;

    __nx_mig_begin(&m, server_port, 1040);
    put_name(&m, port_name);
    NX_MIG_PORT(&m, signature);
    NX_MIG_PORT(&m, port_id);
    return __nx_mig_call(&m);
}

/* netname_look_up: MIG request 1041. */
kern_return_t
netname_look_up(port_t server_port, netname_name_t host_name, netname_name_t port_name,
                port_t *port_id)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, server_port, 1041);
    put_name(&m, host_name);
    put_name(&m, port_name);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, port_id, 1, NULL);
    return r;
}

/* netname_check_out: MIG request 1042. */
kern_return_t
netname_check_out(port_t server_port, netname_name_t port_name, port_t signature)
{
    struct nx_mig m;

    __nx_mig_begin(&m, server_port, 1042);
    put_name(&m, port_name);
    NX_MIG_PORT(&m, signature);
    return __nx_mig_call(&m);
}

/* netname_version: MIG request 1043. */
kern_return_t
netname_version(port_t server_port, netname_name_t version)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, server_port, 1043);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, version, 1, NULL);
    return r;
}
