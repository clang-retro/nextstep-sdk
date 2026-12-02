/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The Mach traps of the NeXTSTEP kernel. Each trap returns a
 * kern_return_t or a port in d0 or eax. The kernel does not set the carry
 * flag.
 *
 * 68k: the trap number in d0 (task_by_pid uses the negative number), the
 * arguments in d1 to d7, the stack pointer of the caller in a0, then
 * "trap #3".
 * i386: the negative trap number in eax (task_by_pid uses the positive
 * number), the arguments on the stack above the return address, then
 * "lcall $0x33,$0".
 */

#if defined(__m68k__)

	.text

/* task_self: Mach trap 10, 0 arguments. */
	.align	1
	.globl	_task_self
_task_self:
	move.l	%sp, %a0
	moveq	#10, %d0
	trap	#3
	rts

/* thread_reply: Mach trap 11, 0 arguments. */
	.align	1
	.globl	_thread_reply
_thread_reply:
	move.l	%sp, %a0
	moveq	#11, %d0
	trap	#3
	rts

/* task_notify: Mach trap 12, 0 arguments. */
	.align	1
	.globl	_task_notify
_task_notify:
	move.l	%sp, %a0
	moveq	#12, %d0
	trap	#3
	rts

/* thread_self: Mach trap 13, 0 arguments. */
	.align	1
	.globl	_thread_self
_thread_self:
	move.l	%sp, %a0
	moveq	#13, %d0
	trap	#3
	rts

/* msg_send_trap: Mach trap 20, 4 arguments. */
	.align	1
	.globl	_msg_send_trap
_msg_send_trap:
	move.l	%sp, %a0
	movem.l	%d2-%d4, -(%sp)
	move.l	(4,%a0), %d1
	move.l	(8,%a0), %d2
	move.l	(12,%a0), %d3
	move.l	(16,%a0), %d4
	moveq	#20, %d0
	trap	#3
	movem.l	(%sp)+, %d2-%d4
	rts

/* msg_receive_trap: Mach trap 21, 5 arguments. */
	.align	1
	.globl	_msg_receive_trap
_msg_receive_trap:
	move.l	%sp, %a0
	movem.l	%d2-%d5, -(%sp)
	move.l	(4,%a0), %d1
	move.l	(8,%a0), %d2
	move.l	(12,%a0), %d3
	move.l	(16,%a0), %d4
	move.l	(20,%a0), %d5
	moveq	#21, %d0
	trap	#3
	movem.l	(%sp)+, %d2-%d5
	rts

/* msg_rpc_trap: Mach trap 22, 6 arguments. */
	.align	1
	.globl	_msg_rpc_trap
_msg_rpc_trap:
	move.l	%sp, %a0
	movem.l	%d2-%d6, -(%sp)
	move.l	(4,%a0), %d1
	move.l	(8,%a0), %d2
	move.l	(12,%a0), %d3
	move.l	(16,%a0), %d4
	move.l	(20,%a0), %d5
	move.l	(24,%a0), %d6
	moveq	#22, %d0
	trap	#3
	movem.l	(%sp)+, %d2-%d6
	rts

/* mach_msg_trap: Mach trap 25, 7 arguments. */
	.align	1
	.globl	_mach_msg_trap
_mach_msg_trap:
	move.l	%sp, %a0
	movem.l	%d2-%d7, -(%sp)
	move.l	(4,%a0), %d1
	move.l	(8,%a0), %d2
	move.l	(12,%a0), %d3
	move.l	(16,%a0), %d4
	move.l	(20,%a0), %d5
	move.l	(24,%a0), %d6
	move.l	(28,%a0), %d7
	moveq	#25, %d0
	trap	#3
	movem.l	(%sp)+, %d2-%d7
	rts

/* mach_reply_port: Mach trap 26, 0 arguments. */
	.align	1
	.globl	_mach_reply_port
_mach_reply_port:
	move.l	%sp, %a0
	moveq	#26, %d0
	trap	#3
	rts

/* mach_thread_self: Mach trap 27, 0 arguments. */
	.align	1
	.globl	_mach_thread_self
_mach_thread_self:
	move.l	%sp, %a0
	moveq	#27, %d0
	trap	#3
	rts

/* mach_task_self: Mach trap 28, 0 arguments. */
	.align	1
	.globl	_mach_task_self
_mach_task_self:
	move.l	%sp, %a0
	moveq	#28, %d0
	trap	#3
	rts

/* mach_host_self: Mach trap 29, 0 arguments. */
	.align	1
	.globl	_mach_host_self
_mach_host_self:
	move.l	%sp, %a0
	moveq	#29, %d0
	trap	#3
	rts

/* task_by_pid: Mach trap 33, 1 argument. */
	.align	1
	.globl	_task_by_pid
_task_by_pid:
	move.l	%sp, %a0
	move.l	(4,%a0), %d1
	moveq	#-33, %d0
	trap	#3
	rts

/* lookupd_port: Mach trap 35, 1 argument. */
	.align	1
	.globl	_lookupd_port
_lookupd_port:
	move.l	%sp, %a0
	move.l	(4,%a0), %d1
	moveq	#35, %d0
	trap	#3
	rts

/* init_process: Mach trap 41, 0 arguments. */
	.align	1
	.globl	_init_process
_init_process:
	move.l	%sp, %a0
	moveq	#41, %d0
	trap	#3
	rts

/* map_fd: Mach trap 43, 5 arguments. */
	.align	1
	.globl	_map_fd
_map_fd:
	move.l	%sp, %a0
	movem.l	%d2-%d5, -(%sp)
	move.l	(4,%a0), %d1
	move.l	(8,%a0), %d2
	move.l	(12,%a0), %d3
	move.l	(16,%a0), %d4
	move.l	(20,%a0), %d5
	moveq	#43, %d0
	trap	#3
	movem.l	(%sp)+, %d2-%d5
	rts

/* mach_swapon: Mach trap 45, 4 arguments. */
	.align	1
	.globl	_mach_swapon
_mach_swapon:
	move.l	%sp, %a0
	movem.l	%d2-%d4, -(%sp)
	move.l	(4,%a0), %d1
	move.l	(8,%a0), %d2
	move.l	(12,%a0), %d3
	move.l	(16,%a0), %d4
	moveq	#45, %d0
	trap	#3
	movem.l	(%sp)+, %d2-%d4
	rts

/* kern_timestamp: Mach trap 51, 1 argument. */
	.align	1
	.globl	_kern_timestamp
_kern_timestamp:
	move.l	%sp, %a0
	move.l	(4,%a0), %d1
	moveq	#51, %d0
	trap	#3
	rts

/* host_self: Mach trap 55, 0 arguments. */
	.align	1
	.globl	_host_self
_host_self:
	move.l	%sp, %a0
	moveq	#55, %d0
	trap	#3
	rts

/* host_priv_self: Mach trap 56, 0 arguments. */
	.align	1
	.globl	_host_priv_self
_host_priv_self:
	move.l	%sp, %a0
	moveq	#56, %d0
	trap	#3
	rts

/* swtch_pri: Mach trap 59, 1 argument. */
	.align	1
	.globl	_swtch_pri
_swtch_pri:
	move.l	%sp, %a0
	move.l	(4,%a0), %d1
	moveq	#59, %d0
	trap	#3
	rts

/* swtch: Mach trap 60, 0 arguments. */
	.align	1
	.globl	_swtch
_swtch:
	move.l	%sp, %a0
	moveq	#60, %d0
	trap	#3
	rts

/* thread_switch: Mach trap 61, 3 arguments. */
	.align	1
	.globl	_thread_switch
_thread_switch:
	move.l	%sp, %a0
	movem.l	%d2-%d3, -(%sp)
	move.l	(4,%a0), %d1
	move.l	(8,%a0), %d2
	move.l	(12,%a0), %d3
	moveq	#61, %d0
	trap	#3
	movem.l	(%sp)+, %d2-%d3
	rts

/* event_port_by_tag: Mach trap 68, 1 argument. */
	.align	1
	.globl	_event_port_by_tag
_event_port_by_tag:
	move.l	%sp, %a0
	move.l	(4,%a0), %d1
	moveq	#68, %d0
	trap	#3
	rts

/* device_master_self: Mach trap 69, 0 arguments. */
	.align	1
	.globl	_device_master_self
_device_master_self:
	move.l	%sp, %a0
	moveq	#69, %d0
	trap	#3
	rts

#elif defined(__i386__)

	.text

/* task_self: Mach trap 10, 0 arguments. */
	.align	2
	.globl	_task_self
_task_self:
	movl	$-10, %eax
	lcall	$0x33, $0
	ret

/* thread_reply: Mach trap 11, 0 arguments. */
	.align	2
	.globl	_thread_reply
_thread_reply:
	movl	$-11, %eax
	lcall	$0x33, $0
	ret

/* task_notify: Mach trap 12, 0 arguments. */
	.align	2
	.globl	_task_notify
_task_notify:
	movl	$-12, %eax
	lcall	$0x33, $0
	ret

/* thread_self: Mach trap 13, 0 arguments. */
	.align	2
	.globl	_thread_self
_thread_self:
	movl	$-13, %eax
	lcall	$0x33, $0
	ret

/* msg_send_trap: Mach trap 20, 4 arguments. */
	.align	2
	.globl	_msg_send_trap
_msg_send_trap:
	movl	$-20, %eax
	lcall	$0x33, $0
	ret

/* msg_receive_trap: Mach trap 21, 5 arguments. */
	.align	2
	.globl	_msg_receive_trap
_msg_receive_trap:
	movl	$-21, %eax
	lcall	$0x33, $0
	ret

/* msg_rpc_trap: Mach trap 22, 6 arguments. */
	.align	2
	.globl	_msg_rpc_trap
_msg_rpc_trap:
	movl	$-22, %eax
	lcall	$0x33, $0
	ret

/* mach_msg_trap: Mach trap 25, 7 arguments. */
	.align	2
	.globl	_mach_msg_trap
_mach_msg_trap:
	movl	$-25, %eax
	lcall	$0x33, $0
	ret

/* mach_reply_port: Mach trap 26, 0 arguments. */
	.align	2
	.globl	_mach_reply_port
_mach_reply_port:
	movl	$-26, %eax
	lcall	$0x33, $0
	ret

/* mach_thread_self: Mach trap 27, 0 arguments. */
	.align	2
	.globl	_mach_thread_self
_mach_thread_self:
	movl	$-27, %eax
	lcall	$0x33, $0
	ret

/* mach_task_self: Mach trap 28, 0 arguments. */
	.align	2
	.globl	_mach_task_self
_mach_task_self:
	movl	$-28, %eax
	lcall	$0x33, $0
	ret

/* mach_host_self: Mach trap 29, 0 arguments. */
	.align	2
	.globl	_mach_host_self
_mach_host_self:
	movl	$-29, %eax
	lcall	$0x33, $0
	ret

/* task_by_pid: Mach trap 33, 1 argument. */
	.align	2
	.globl	_task_by_pid
_task_by_pid:
	movl	$33, %eax
	lcall	$0x33, $0
	ret

/* lookupd_port: Mach trap 35, 1 argument. */
	.align	2
	.globl	_lookupd_port
_lookupd_port:
	movl	$-35, %eax
	lcall	$0x33, $0
	ret

/* init_process: Mach trap 41, 0 arguments. */
	.align	2
	.globl	_init_process
_init_process:
	movl	$-41, %eax
	lcall	$0x33, $0
	ret

/* map_fd: Mach trap 43, 5 arguments. */
	.align	2
	.globl	_map_fd
_map_fd:
	movl	$-43, %eax
	lcall	$0x33, $0
	ret

/* mach_swapon: Mach trap 45, 4 arguments. */
	.align	2
	.globl	_mach_swapon
_mach_swapon:
	movl	$-45, %eax
	lcall	$0x33, $0
	ret

/* kern_timestamp: Mach trap 51, 1 argument. */
	.align	2
	.globl	_kern_timestamp
_kern_timestamp:
	movl	$-51, %eax
	lcall	$0x33, $0
	ret

/* host_self: Mach trap 55, 0 arguments. */
	.align	2
	.globl	_host_self
_host_self:
	movl	$-55, %eax
	lcall	$0x33, $0
	ret

/* host_priv_self: Mach trap 56, 0 arguments. */
	.align	2
	.globl	_host_priv_self
_host_priv_self:
	movl	$-56, %eax
	lcall	$0x33, $0
	ret

/* swtch_pri: Mach trap 59, 1 argument. */
	.align	2
	.globl	_swtch_pri
_swtch_pri:
	movl	$-59, %eax
	lcall	$0x33, $0
	ret

/* swtch: Mach trap 60, 0 arguments. */
	.align	2
	.globl	_swtch
_swtch:
	movl	$-60, %eax
	lcall	$0x33, $0
	ret

/* thread_switch: Mach trap 61, 3 arguments. */
	.align	2
	.globl	_thread_switch
_thread_switch:
	movl	$-61, %eax
	lcall	$0x33, $0
	ret

/* event_port_by_tag: Mach trap 68, 1 argument. */
	.align	2
	.globl	_event_port_by_tag
_event_port_by_tag:
	movl	$-68, %eax
	lcall	$0x33, $0
	ret

/* device_master_self: Mach trap 69, 0 arguments. */
	.align	2
	.globl	_device_master_self
_device_master_self:
	movl	$-69, %eax
	lcall	$0x33, $0
	ret

#else
#error "NeXTSTEP runs on the 68k and i386"
#endif
