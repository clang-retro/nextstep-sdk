/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The Mach kernel calls of the mach_host interface (NeXTSTEP SDK). */
#ifndef _MACH_MACH_HOST_H_
#define _MACH_MACH_HOST_H_

#include <mach/mach_types.h>

#ifdef __cplusplus
extern "C" {
#endif
kern_return_t host_processors(host_priv_t host_priv, processor_array_t *processor_list,
                              unsigned int *processor_listCnt);
kern_return_t host_info(host_t host, int flavor, host_info_t host_info_out,
                        unsigned int *host_info_outCnt);
kern_return_t processor_info(processor_t processor, int flavor, host_t *host,
                             processor_info_t processor_info_out,
                             unsigned int *processor_info_outCnt);
kern_return_t processor_start(processor_t processor);
kern_return_t processor_exit(processor_t processor);
kern_return_t processor_control(processor_t processor, processor_info_t processor_cmd,
                                unsigned int processor_cmdCnt);
kern_return_t processor_set_default(host_t host, processor_set_name_t *default_set);
kern_return_t processor_set_create(host_t host, processor_set_t *new_set,
                                   processor_set_name_t *new_name);
kern_return_t processor_set_destroy(processor_set_t set);
kern_return_t processor_set_info(processor_set_name_t set_name, int flavor, host_t *host,
                                 processor_set_info_t info_out, unsigned int *info_outCnt);
kern_return_t processor_assign(processor_t processor, processor_set_t new_set, boolean_t wait);
kern_return_t processor_get_assignment(processor_t processor,
                                       processor_set_name_t *assigned_set);
kern_return_t thread_assign(thread_t thread, processor_set_t new_set);
kern_return_t thread_assign_default(thread_t thread);
kern_return_t thread_get_assignment(thread_t thread, processor_set_name_t *assigned_set);
kern_return_t task_assign(task_t task, processor_set_t new_set, boolean_t assign_threads);
kern_return_t task_assign_default(task_t task, boolean_t assign_threads);
kern_return_t task_get_assignment(task_t task, processor_set_name_t *assigned_set);
kern_return_t host_kernel_version(host_t host, kernel_version_t kernel_version);
kern_return_t thread_priority(thread_t thread, int priority, boolean_t set_max);
kern_return_t thread_max_priority(thread_t thread, processor_set_t processor_set,
                                  int max_priority);
kern_return_t task_priority(task_t task, int priority, boolean_t change_threads);
kern_return_t processor_set_max_priority(processor_set_t processor_set, int max_priority,
                                         boolean_t change_threads);
kern_return_t thread_policy(thread_t thread, int policy, int data);
kern_return_t processor_set_policy_enable(processor_set_t processor_set, int policy);
kern_return_t processor_set_policy_disable(processor_set_t processor_set, int policy,
                                           boolean_t change_threads);
kern_return_t processor_set_tasks(processor_set_t processor_set, task_array_t *task_list,
                                  unsigned int *task_listCnt);
kern_return_t processor_set_threads(processor_set_t processor_set,
                                    thread_array_t *thread_list,
                                    unsigned int *thread_listCnt);
kern_return_t host_processor_sets(host_t host, processor_set_name_array_t *processor_sets,
                                  unsigned int *processor_setsCnt);
kern_return_t host_processor_set_priv(host_priv_t host_priv, processor_set_name_t set_name,
                                      processor_set_t *set);
#ifdef __cplusplus
}
#endif

#endif /* _MACH_MACH_HOST_H_ */
