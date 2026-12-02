/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * int __nx_spin_try_lock(spin_lock_t *p): set the lock word and return 1
 * if it was 0, else return 0. One instruction sets and tests the word, so
 * two threads cannot both get the lock.
 * void spin_unlock(spin_lock_t *p): set the lock word to 0.
 * vm_offset_t cthread_sp(void): return the stack pointer.
 */

#if defined(__m68k__)

	.text
	.align	1
	.globl	___nx_spin_try_lock
___nx_spin_try_lock:
	move.l	(4,%sp), %a0
	.short	0x4ad0		/* tas (%a0): the LLVM assembler does not know tas */
	bne	1f
	moveq	#1, %d0
	rts
1:	moveq	#0, %d0
	rts

	.align	1
	.globl	_spin_unlock
_spin_unlock:
	move.l	(4,%sp), %a0
	clr.l	(%a0)
	rts

	.align	1
	.globl	_cthread_sp
_cthread_sp:
	move.l	%sp, %d0
	rts

#elif defined(__i386__)

	.text
	.align	2
	.globl	___nx_spin_try_lock
___nx_spin_try_lock:
	movl	4(%esp), %ecx
	movl	$1, %eax
	xchgl	%eax, (%ecx)
	xorl	$1, %eax
	ret

	.align	2
	.globl	_spin_unlock
_spin_unlock:
	movl	4(%esp), %ecx
	movl	$0, (%ecx)
	ret

	.align	2
	.globl	_cthread_sp
_cthread_sp:
	movl	%esp, %eax
	ret

#else
#error "NeXTSTEP runs on the 68k and i386"
#endif
