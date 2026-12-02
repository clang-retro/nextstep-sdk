/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The types of the Mach kernel interface (NeXTSTEP SDK). */
#ifndef _MACH_MACH_TYPES_H_
#define _MACH_MACH_TYPES_H_

#include <mach/boolean.h>
#include <mach/host_info.h>
#include <mach/kern_return.h>
#include <mach/machine.h>
#include <mach/port.h>
#include <mach/task_info.h>
#include <mach/thread_info.h>
#include <mach/thread_status.h>
#include <mach/vm_inherit.h>
#include <mach/vm_prot.h>
#include <mach/vm_statistics.h>

typedef port_t task_t;
typedef port_t thread_t;
typedef port_t vm_task_t;
typedef port_t host_t;
typedef port_t host_priv_t;
typedef port_t processor_t;
typedef port_t processor_set_t;
typedef port_t processor_set_name_t;
typedef port_t memory_object_t;
typedef port_t memory_object_name_t;
typedef port_t memory_object_control_t;
typedef task_t *task_array_t;
typedef thread_t *thread_array_t;
typedef processor_t *processor_array_t;
typedef processor_set_t *processor_set_array_t;
typedef processor_set_name_t *processor_set_name_array_t;

typedef unsigned int vm_offset_t;
typedef unsigned int vm_size_t;
typedef vm_offset_t vm_address_t;
typedef vm_offset_t pointer_t;
typedef unsigned int natural_t;
typedef int integer_t;
typedef unsigned int vm_machine_attribute_t;
typedef int vm_machine_attribute_val_t;

#define TASK_NULL      ((task_t)0)
#define THREAD_NULL    ((thread_t)0)
#define HOST_NULL      ((host_t)0)
#define PROCESSOR_NULL ((processor_t)0)
#define PROCESSOR_SET_NULL ((processor_set_t)0)

#endif /* _MACH_MACH_TYPES_H_ */
