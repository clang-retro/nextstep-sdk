/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Support functions for MIG interfaces (NeXTSTEP SDK). */
#ifndef _MACH_MIG_SUPPORT_H_
#define _MACH_MIG_SUPPORT_H_

#include <mach/mach_types.h>
#include <mach/message.h>

#ifdef __cplusplus
extern "C" {
#endif
void mig_init(void *first);
void mig_allocate(vm_address_t *addr_p, vm_size_t size);
void mig_deallocate(vm_address_t addr, vm_size_t size);
void mig_dealloc_reply_port(void);
port_t mig_get_reply_port(void);
void mig_reply_setup(const msg_header_t *request, msg_header_t *reply);
vm_size_t mig_strncpy(char *dest, const char *src, vm_size_t len);
#ifdef __cplusplus
}
#endif

#endif /* _MACH_MIG_SUPPORT_H_ */
