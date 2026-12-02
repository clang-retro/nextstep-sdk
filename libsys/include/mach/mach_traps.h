/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The Mach traps (NeXTSTEP SDK). */
#ifndef _MACH_MACH_TRAPS_H_
#define _MACH_MACH_TRAPS_H_

#include <mach/mach_types.h>
#include <mach/message.h>

#ifdef __cplusplus
extern "C" {
#endif
port_t(task_self)(void);
port_t thread_reply(void);
port_t task_notify(void);
port_t thread_self(void);
port_t mach_reply_port(void);
port_t mach_thread_self(void);
port_t mach_task_self(void);
port_t mach_host_self(void);
port_t task_by_pid(int pid);
port_t device_master_self(void);
kern_return_t init_process(void);
kern_return_t map_fd(int fd, vm_offset_t offset, vm_offset_t *va, boolean_t findspace,
                     vm_size_t size);
int mach_swapon(char *filename, int flags, long lowat, long hiwat);
kern_return_t kern_timestamp(void *tsp);
host_t host_self(void);
host_priv_t host_priv_self(void);
boolean_t swtch_pri(int pri);
boolean_t swtch(void);
kern_return_t thread_switch(int thread_name, int opt, int opt_time);
msg_return_t msg_send_trap(msg_header_t *header, msg_option_t option, msg_size_t send_size,
                           msg_timeout_t send_timeout);
msg_return_t msg_receive_trap(msg_header_t *header, msg_option_t option, msg_size_t rcv_size,
                              port_name_t rcv_name, msg_timeout_t rcv_timeout);
int mach_msg_trap(void *msg, int option, unsigned int send_size, unsigned int rcv_size,
                  port_t rcv_name, unsigned int timeout, port_t notify);
int mach_msg(void *msg, int option, unsigned int send_size, unsigned int rcv_size,
             port_t rcv_name, unsigned int timeout, port_t notify);
msg_return_t msg_rpc_trap(msg_header_t *header, msg_option_t option, msg_size_t send_size,
                          msg_size_t rcv_size, msg_timeout_t send_timeout,
                          msg_timeout_t rcv_timeout);
#ifdef __cplusplus
}
#endif

#endif /* _MACH_MACH_TRAPS_H_ */
