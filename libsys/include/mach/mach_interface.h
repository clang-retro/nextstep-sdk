/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The Mach kernel calls of the mach interface (NeXTSTEP SDK). */
#ifndef _MACH_MACH_INTERFACE_H_
#define _MACH_MACH_INTERFACE_H_

#include <mach/mach_types.h>

#ifdef __cplusplus
extern "C" {
#endif
kern_return_t task_create(task_t target_task, boolean_t inherit_memory, task_t *child_task);
kern_return_t task_terminate(task_t target_task);
kern_return_t task_threads(task_t target_task, thread_array_t *thread_list,
                           unsigned int *thread_listCnt);
kern_return_t thread_terminate(thread_t target_thread);
kern_return_t vm_allocate(vm_task_t target_task, vm_address_t *address, vm_size_t size,
                          boolean_t anywhere);
kern_return_t vm_deallocate(vm_task_t target_task, vm_address_t address, vm_size_t size);
kern_return_t vm_protect(vm_task_t target_task, vm_address_t address, vm_size_t size,
                         boolean_t set_maximum, vm_prot_t new_protection);
kern_return_t vm_inherit(vm_task_t target_task, vm_address_t address, vm_size_t size,
                         vm_inherit_t new_inheritance);
kern_return_t vm_read(vm_task_t target_task, vm_address_t address, vm_size_t size,
                      pointer_t *data, unsigned int *dataCnt);
kern_return_t vm_write(vm_task_t target_task, vm_address_t address, pointer_t data,
                       unsigned int dataCnt);
kern_return_t vm_copy(vm_task_t target_task, vm_address_t source_address, vm_size_t size,
                      vm_address_t dest_address);
kern_return_t vm_region(vm_task_t target_task, vm_address_t *address, vm_size_t *size,
                        vm_prot_t *protection, vm_prot_t *max_protection,
                        vm_inherit_t *inheritance, boolean_t *is_shared,
                        memory_object_name_t *object_name, vm_offset_t *offset);
kern_return_t vm_statistics(vm_task_t target_task, vm_statistics_data_t *vm_stats);
kern_return_t task_by_unix_pid(task_t target_task, int process_id, task_t *result_task);
kern_return_t unix_pid(task_t target_task, int *process_id);
kern_return_t netipc_listen(port_t request_port, int src_addr, int dst_addr, int src_port,
                            int dst_port, int protocol, port_t ipc_port);
kern_return_t netipc_ignore(port_t request_port, port_t ipc_port);
kern_return_t xxx_host_info(port_t target_task, machine_info_data_t *info);
kern_return_t xxx_slot_info(task_t target_task, int slot, machine_slot_data_t *info);
kern_return_t xxx_cpu_control(task_t target_task, int cpu, boolean_t running);
kern_return_t task_suspend(task_t target_task);
kern_return_t task_resume(task_t target_task);
kern_return_t task_get_special_port(task_t task, int which_port, port_t *special_port);
kern_return_t task_set_special_port(task_t task, int which_port, port_t special_port);
kern_return_t task_info(task_t target_task, int flavor, task_info_t task_info_out,
                        unsigned int *task_info_outCnt);
kern_return_t thread_create(task_t parent_task, thread_t *child_thread);
kern_return_t thread_suspend(thread_t target_thread);
kern_return_t thread_resume(thread_t target_thread);
kern_return_t thread_abort(thread_t target_thread);
kern_return_t thread_get_state(thread_t target_thread, int flavor, thread_state_t old_state,
                               unsigned int *old_stateCnt);
kern_return_t thread_set_state(thread_t target_thread, int flavor, thread_state_t new_state,
                               unsigned int new_stateCnt);
kern_return_t thread_get_special_port(thread_t thread, int which_port, port_t *special_port);
kern_return_t thread_set_special_port(thread_t thread, int which_port, port_t special_port);
kern_return_t thread_info(thread_t target_thread, int flavor, thread_info_t thread_info_out,
                          unsigned int *thread_info_outCnt);
kern_return_t port_names(task_t task, port_name_array_t *port_names_p,
                         unsigned int *port_names_pCnt, port_type_array_t *port_types,
                         unsigned int *port_typesCnt);
kern_return_t port_type(task_t task, port_name_t port_name, port_type_t *port_type_p);
kern_return_t port_rename(task_t task, port_name_t old_name, port_name_t new_name);
kern_return_t port_allocate(task_t task, port_name_t *port_name);
kern_return_t port_deallocate(task_t task, port_name_t port_name);
kern_return_t port_set_backlog(task_t task, port_name_t port_name, int backlog);
kern_return_t port_status(task_t task, port_name_t port_name, port_set_name_t *enabled,
                          int *num_msgs, int *backlog, boolean_t *ownership,
                          boolean_t *receive_rights);
kern_return_t port_set_allocate(task_t task, port_set_name_t *set_name);
kern_return_t port_set_deallocate(task_t task, port_set_name_t set_name);
kern_return_t port_set_add(task_t task, port_set_name_t set_name, port_name_t port_name);
kern_return_t port_set_remove(task_t task, port_name_t port_name);
kern_return_t port_set_status(task_t task, port_set_name_t set_name,
                              port_name_array_t *members, unsigned int *membersCnt);
kern_return_t port_insert_send(task_t task, port_t my_port, port_name_t his_name);
kern_return_t port_extract_send(task_t task, port_name_t his_name, port_t *his_port);
kern_return_t port_insert_receive(task_t task, port_all_t my_port, port_name_t his_name);
kern_return_t port_extract_receive(task_t task, port_name_t his_name, port_all_t *his_port);
kern_return_t port_set_backup(task_t task, port_name_t port_name, port_t backup,
                              port_t *previous);
kern_return_t vm_machine_attribute(vm_task_t target_task, vm_address_t address,
                                   vm_size_t size, vm_machine_attribute_t attribute,
                                   vm_machine_attribute_val_t *value);
kern_return_t vm_synchronize(vm_task_t target_task, vm_address_t address, vm_size_t size);
kern_return_t vm_set_policy(vm_task_t target_task, vm_address_t address, vm_size_t size,
                            int policy);
kern_return_t vm_deactivate(vm_task_t target_task, vm_address_t address, vm_size_t size,
                            int when);
#ifdef __cplusplus
}
#endif

#endif /* _MACH_MACH_INTERFACE_H_ */
