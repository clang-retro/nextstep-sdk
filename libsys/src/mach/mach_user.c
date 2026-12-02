/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The calls of the mach interface (message ids 2000 to 2103). Each function
 * sends one request to the kernel with the MIG engine (mig.h) and waits for the
 * reply. The message ids and the types of the arguments are those of the
 * Mach 2.5 interface. */
#include "mig.h"

/* task_create: MIG request 2007. */
kern_return_t
task_create(task_t target_task, boolean_t inherit_memory, task_t *child_task)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, target_task, 2007);
    NX_MIG_BOOL(&m, inherit_memory);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, child_task, 1, NULL);
    return r;
}

/* task_terminate: MIG request 2008. */
kern_return_t
task_terminate(task_t target_task)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, target_task, 2008);
    r = __nx_mig_call(&m);
    return r;
}

/* task_threads: MIG request 2011. */
kern_return_t
task_threads(task_t target_task, thread_array_t *thread_list, unsigned int *thread_listCnt)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, target_task, 2011);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, thread_list, 0, thread_listCnt);
    return r;
}

/* thread_terminate: MIG request 2016. */
kern_return_t
thread_terminate(thread_t target_thread)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, target_thread, 2016);
    r = __nx_mig_call(&m);
    return r;
}

/* vm_allocate: MIG request 2021. */
kern_return_t
vm_allocate(vm_task_t target_task, vm_address_t *address, vm_size_t size, boolean_t anywhere)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, target_task, 2021);
    NX_MIG_INT(&m, *address);
    NX_MIG_INT(&m, size);
    NX_MIG_BOOL(&m, anywhere);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, address, 1, NULL);
    return r;
}

/* vm_deallocate: MIG request 2023. */
kern_return_t
vm_deallocate(vm_task_t target_task, vm_address_t address, vm_size_t size)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, target_task, 2023);
    NX_MIG_INT(&m, address);
    NX_MIG_INT(&m, size);
    r = __nx_mig_call(&m);
    return r;
}

/* vm_protect: MIG request 2024. */
kern_return_t
vm_protect(vm_task_t target_task, vm_address_t address, vm_size_t size, boolean_t set_maximum,
           vm_prot_t new_protection)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, target_task, 2024);
    NX_MIG_INT(&m, address);
    NX_MIG_INT(&m, size);
    NX_MIG_BOOL(&m, set_maximum);
    NX_MIG_INT(&m, new_protection);
    r = __nx_mig_call(&m);
    return r;
}

/* vm_inherit: MIG request 2025. */
kern_return_t
vm_inherit(vm_task_t target_task, vm_address_t address, vm_size_t size,
           vm_inherit_t new_inheritance)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, target_task, 2025);
    NX_MIG_INT(&m, address);
    NX_MIG_INT(&m, size);
    NX_MIG_INT(&m, new_inheritance);
    r = __nx_mig_call(&m);
    return r;
}

/* vm_read: MIG request 2026. */
kern_return_t
vm_read(vm_task_t target_task, vm_address_t address, vm_size_t size, pointer_t *data,
        unsigned int *dataCnt)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, target_task, 2026);
    NX_MIG_INT(&m, address);
    NX_MIG_INT(&m, size);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, data, 0, dataCnt);
    return r;
}

/* vm_write: MIG request 2027. */
kern_return_t
vm_write(vm_task_t target_task, vm_address_t address, pointer_t data, unsigned int dataCnt)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, target_task, 2027);
    NX_MIG_INT(&m, address);
    __nx_mig_put_ool(&m, MSG_TYPE_BYTE, 8, dataCnt, (const void *)data);
    r = __nx_mig_call(&m);
    return r;
}

/* vm_copy: MIG request 2028. */
kern_return_t
vm_copy(vm_task_t target_task, vm_address_t source_address, vm_size_t size,
        vm_address_t dest_address)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, target_task, 2028);
    NX_MIG_INT(&m, source_address);
    NX_MIG_INT(&m, size);
    NX_MIG_INT(&m, dest_address);
    r = __nx_mig_call(&m);
    return r;
}

/* vm_region: MIG request 2029. */
kern_return_t
vm_region(vm_task_t target_task, vm_address_t *address, vm_size_t *size, vm_prot_t *protection,
          vm_prot_t *max_protection, vm_inherit_t *inheritance, boolean_t *is_shared,
          memory_object_name_t *object_name, vm_offset_t *offset)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, target_task, 2029);
    NX_MIG_INT(&m, *address);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, address, 1, NULL);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, size, 1, NULL);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, protection, 1, NULL);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, max_protection, 1, NULL);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, inheritance, 1, NULL);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, is_shared, 1, NULL);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, object_name, 1, NULL);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, offset, 1, NULL);
    return r;
}

/* vm_statistics: MIG request 2030. */
kern_return_t
vm_statistics(vm_task_t target_task, vm_statistics_data_t *vm_stats)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, target_task, 2030);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, vm_stats, 13, NULL);
    return r;
}

/* task_by_unix_pid: MIG request 2031. */
kern_return_t
task_by_unix_pid(task_t target_task, int process_id, task_t *result_task)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, target_task, 2031);
    NX_MIG_INT(&m, process_id);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, result_task, 1, NULL);
    return r;
}

/* unix_pid: MIG request 2035. */
kern_return_t
unix_pid(task_t target_task, int *process_id)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, target_task, 2035);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, process_id, 1, NULL);
    return r;
}

/* netipc_listen: MIG request 2036. */
kern_return_t
netipc_listen(port_t request_port, int src_addr, int dst_addr, int src_port, int dst_port,
              int protocol, port_t ipc_port)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, request_port, 2036);
    NX_MIG_INT(&m, src_addr);
    NX_MIG_INT(&m, dst_addr);
    NX_MIG_INT(&m, src_port);
    NX_MIG_INT(&m, dst_port);
    NX_MIG_INT(&m, protocol);
    NX_MIG_PORT(&m, ipc_port);
    r = __nx_mig_call(&m);
    return r;
}

/* netipc_ignore: MIG request 2037. */
kern_return_t
netipc_ignore(port_t request_port, port_t ipc_port)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, request_port, 2037);
    NX_MIG_PORT(&m, ipc_port);
    r = __nx_mig_call(&m);
    return r;
}

/* xxx_host_info: MIG request 2047. */
kern_return_t
xxx_host_info(port_t target_task, machine_info_data_t *info)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, target_task, 2047);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, info, 5, NULL);
    return r;
}

/* xxx_slot_info: MIG request 2048. */
kern_return_t
xxx_slot_info(task_t target_task, int slot, machine_slot_data_t *info)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, target_task, 2048);
    NX_MIG_INT(&m, slot);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, info, 8, NULL);
    return r;
}

/* xxx_cpu_control: MIG request 2049. */
kern_return_t
xxx_cpu_control(task_t target_task, int cpu, boolean_t running)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, target_task, 2049);
    NX_MIG_INT(&m, cpu);
    NX_MIG_BOOL(&m, running);
    r = __nx_mig_call(&m);
    return r;
}

/* task_suspend: MIG request 2056. */
kern_return_t
task_suspend(task_t target_task)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, target_task, 2056);
    r = __nx_mig_call(&m);
    return r;
}

/* task_resume: MIG request 2057. */
kern_return_t
task_resume(task_t target_task)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, target_task, 2057);
    r = __nx_mig_call(&m);
    return r;
}

/* task_get_special_port: MIG request 2058. */
kern_return_t
task_get_special_port(task_t task, int which_port, port_t *special_port)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, task, 2058);
    NX_MIG_INT(&m, which_port);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, special_port, 1, NULL);
    return r;
}

/* task_set_special_port: MIG request 2059. */
kern_return_t
task_set_special_port(task_t task, int which_port, port_t special_port)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, task, 2059);
    NX_MIG_INT(&m, which_port);
    NX_MIG_PORT(&m, special_port);
    r = __nx_mig_call(&m);
    return r;
}

/* task_info: MIG request 2060. */
kern_return_t
task_info(task_t target_task, int flavor, task_info_t task_info_out, unsigned int *task_info_outCnt)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, target_task, 2060);
    NX_MIG_INT(&m, flavor);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, task_info_out, *task_info_outCnt, task_info_outCnt);
    return r;
}

/* thread_create: MIG request 2061. */
kern_return_t
thread_create(task_t parent_task, thread_t *child_thread)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, parent_task, 2061);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, child_thread, 1, NULL);
    return r;
}

/* thread_suspend: MIG request 2062. */
kern_return_t
thread_suspend(thread_t target_thread)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, target_thread, 2062);
    r = __nx_mig_call(&m);
    return r;
}

/* thread_resume: MIG request 2063. */
kern_return_t
thread_resume(thread_t target_thread)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, target_thread, 2063);
    r = __nx_mig_call(&m);
    return r;
}

/* thread_abort: MIG request 2064. */
kern_return_t
thread_abort(thread_t target_thread)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, target_thread, 2064);
    r = __nx_mig_call(&m);
    return r;
}

/* thread_get_state: MIG request 2065. */
kern_return_t
thread_get_state(thread_t target_thread, int flavor, thread_state_t old_state,
                 unsigned int *old_stateCnt)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, target_thread, 2065);
    NX_MIG_INT(&m, flavor);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, old_state, *old_stateCnt, old_stateCnt);
    return r;
}

/* thread_set_state: MIG request 2066. */
kern_return_t
thread_set_state(thread_t target_thread, int flavor, thread_state_t new_state,
                 unsigned int new_stateCnt)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, target_thread, 2066);
    NX_MIG_INT(&m, flavor);
    if (new_stateCnt > 1024)
        return MIG_ARRAY_TOO_LARGE;
    __nx_mig_put_long(&m, MSG_TYPE_INTEGER_32, 32, new_stateCnt, new_state);
    r = __nx_mig_call(&m);
    return r;
}

/* thread_get_special_port: MIG request 2067. */
kern_return_t
thread_get_special_port(thread_t thread, int which_port, port_t *special_port)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, thread, 2067);
    NX_MIG_INT(&m, which_port);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, special_port, 1, NULL);
    return r;
}

/* thread_set_special_port: MIG request 2068. */
kern_return_t
thread_set_special_port(thread_t thread, int which_port, port_t special_port)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, thread, 2068);
    NX_MIG_INT(&m, which_port);
    NX_MIG_PORT(&m, special_port);
    r = __nx_mig_call(&m);
    return r;
}

/* thread_info: MIG request 2069. */
kern_return_t
thread_info(thread_t target_thread, int flavor, thread_info_t thread_info_out,
            unsigned int *thread_info_outCnt)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, target_thread, 2069);
    NX_MIG_INT(&m, flavor);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, thread_info_out, *thread_info_outCnt, thread_info_outCnt);
    return r;
}

/* port_names: MIG request 2073. */
kern_return_t
port_names(task_t task, port_name_array_t *port_names_p, unsigned int *port_names_pCnt,
           port_type_array_t *port_types, unsigned int *port_typesCnt)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, task, 2073);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, port_names_p, 0, port_names_pCnt);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, port_types, 0, port_typesCnt);
    return r;
}

/* port_type: MIG request 2074. */
kern_return_t
port_type(task_t task, port_name_t port_name, port_type_t *port_type_p)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, task, 2074);
    NX_MIG_INT(&m, port_name);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, port_type_p, 1, NULL);
    return r;
}

/* port_rename: MIG request 2075. */
kern_return_t
port_rename(task_t task, port_name_t old_name, port_name_t new_name)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, task, 2075);
    NX_MIG_INT(&m, old_name);
    NX_MIG_INT(&m, new_name);
    r = __nx_mig_call(&m);
    return r;
}

/* port_allocate: MIG request 2076. */
kern_return_t
port_allocate(task_t task, port_name_t *port_name)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, task, 2076);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, port_name, 1, NULL);
    return r;
}

/* port_deallocate: MIG request 2077. */
kern_return_t
port_deallocate(task_t task, port_name_t port_name)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, task, 2077);
    NX_MIG_INT(&m, port_name);
    r = __nx_mig_call(&m);
    return r;
}

/* port_set_backlog: MIG request 2078. */
kern_return_t
port_set_backlog(task_t task, port_name_t port_name, int backlog)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, task, 2078);
    NX_MIG_INT(&m, port_name);
    NX_MIG_INT(&m, backlog);
    r = __nx_mig_call(&m);
    return r;
}

/* port_status: MIG request 2079. */
kern_return_t
port_status(task_t task, port_name_t port_name, port_set_name_t *enabled, int *num_msgs,
            int *backlog, boolean_t *ownership, boolean_t *receive_rights)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, task, 2079);
    NX_MIG_INT(&m, port_name);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, enabled, 1, NULL);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, num_msgs, 1, NULL);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, backlog, 1, NULL);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, ownership, 1, NULL);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, receive_rights, 1, NULL);
    return r;
}

/* port_set_allocate: MIG request 2080. */
kern_return_t
port_set_allocate(task_t task, port_set_name_t *set_name)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, task, 2080);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, set_name, 1, NULL);
    return r;
}

/* port_set_deallocate: MIG request 2081. */
kern_return_t
port_set_deallocate(task_t task, port_set_name_t set_name)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, task, 2081);
    NX_MIG_INT(&m, set_name);
    r = __nx_mig_call(&m);
    return r;
}

/* port_set_add: MIG request 2082. */
kern_return_t
port_set_add(task_t task, port_set_name_t set_name, port_name_t port_name)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, task, 2082);
    NX_MIG_INT(&m, set_name);
    NX_MIG_INT(&m, port_name);
    r = __nx_mig_call(&m);
    return r;
}

/* port_set_remove: MIG request 2083. */
kern_return_t
port_set_remove(task_t task, port_name_t port_name)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, task, 2083);
    NX_MIG_INT(&m, port_name);
    r = __nx_mig_call(&m);
    return r;
}

/* port_set_status: MIG request 2084. */
kern_return_t
port_set_status(task_t task, port_set_name_t set_name, port_name_array_t *members,
                unsigned int *membersCnt)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, task, 2084);
    NX_MIG_INT(&m, set_name);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, members, 0, membersCnt);
    return r;
}

/* port_insert_send: MIG request 2085. */
kern_return_t
port_insert_send(task_t task, port_t my_port, port_name_t his_name)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, task, 2085);
    NX_MIG_PORT(&m, my_port);
    NX_MIG_INT(&m, his_name);
    r = __nx_mig_call(&m);
    return r;
}

/* port_extract_send: MIG request 2086. */
kern_return_t
port_extract_send(task_t task, port_name_t his_name, port_t *his_port)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, task, 2086);
    NX_MIG_INT(&m, his_name);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, his_port, 1, NULL);
    return r;
}

/* port_insert_receive: MIG request 2087. */
kern_return_t
port_insert_receive(task_t task, port_all_t my_port, port_name_t his_name)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, task, 2087);
    __nx_mig_put(&m, MSG_TYPE_PORT_ALL, 32, 1, &my_port);
    NX_MIG_INT(&m, his_name);
    r = __nx_mig_call(&m);
    return r;
}

/* port_extract_receive: MIG request 2088. */
kern_return_t
port_extract_receive(task_t task, port_name_t his_name, port_all_t *his_port)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, task, 2088);
    NX_MIG_INT(&m, his_name);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, his_port, 1, NULL);
    return r;
}

/* port_set_backup: MIG request 2098. */
kern_return_t
port_set_backup(task_t task, port_name_t port_name, port_t backup, port_t *previous)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, task, 2098);
    NX_MIG_INT(&m, port_name);
    NX_MIG_PORT(&m, backup);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, previous, 1, NULL);
    return r;
}

/* vm_machine_attribute: MIG request 2099. */
kern_return_t
vm_machine_attribute(vm_task_t target_task, vm_address_t address, vm_size_t size,
                     vm_machine_attribute_t attribute, vm_machine_attribute_val_t *value)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, target_task, 2099);
    NX_MIG_INT(&m, address);
    NX_MIG_INT(&m, size);
    NX_MIG_INT(&m, attribute);
    NX_MIG_INT(&m, *value);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, value, 1, NULL);
    return r;
}

/* vm_synchronize: MIG request 2101. */
kern_return_t
vm_synchronize(vm_task_t target_task, vm_address_t address, vm_size_t size)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, target_task, 2101);
    NX_MIG_INT(&m, address);
    NX_MIG_INT(&m, size);
    r = __nx_mig_call(&m);
    return r;
}

/* vm_set_policy: MIG request 2102. */
kern_return_t
vm_set_policy(vm_task_t target_task, vm_address_t address, vm_size_t size, int policy)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, target_task, 2102);
    NX_MIG_INT(&m, address);
    NX_MIG_INT(&m, size);
    NX_MIG_INT(&m, policy);
    r = __nx_mig_call(&m);
    return r;
}

/* vm_deactivate: MIG request 2103. */
kern_return_t
vm_deactivate(vm_task_t target_task, vm_address_t address, vm_size_t size, int when)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, target_task, 2103);
    NX_MIG_INT(&m, address);
    NX_MIG_INT(&m, size);
    NX_MIG_INT(&m, when);
    r = __nx_mig_call(&m);
    return r;
}
