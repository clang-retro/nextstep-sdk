/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The ports and values that mach_init sets (NeXTSTEP SDK). */
#ifndef _MACH_MACH_INIT_H_
#define _MACH_MACH_INIT_H_

#include <mach/mach_types.h>

#ifdef __cplusplus
extern "C" {
#endif
extern port_t task_self_;
extern port_t name_server_port;
extern port_t bootstrap_port;
extern vm_size_t vm_page_size;

int mach_init(void);
void slot_name(cpu_type_t cpu_type, cpu_subtype_t cpu_subtype, char **cpu_name,
               char **cpu_subname);

#define task_self() task_self_

#define trunc_page(x) ((vm_offset_t)(x) & ~((vm_offset_t)vm_page_size - 1))
#define round_page(x) trunc_page((vm_offset_t)(x) + (vm_page_size - 1))
#ifdef __cplusplus
}
#endif

#endif /* _MACH_MACH_INIT_H_ */
