/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */

/*
 * long __nx_syscall2(long n, long *second, long a, long b, long c, long d)
 *
 * Make a 4.3BSD system call that gives two results. The first result is
 * the return value. The second result (d1 on the 68k, edx on the i386)
 * goes to *second. On failure, the kernel sets the carry flag; the error
 * number goes to __nextstep_error, which sets errno and returns -1.
 */

#if defined(__m68k__)

	.text
	.align	1
	.globl	___nx_syscall2
___nx_syscall2:
	movem.l	%d2-%d4/%a2, -(%sp)
	move.l	(20,%sp), %d0
	move.l	(24,%sp), %a2
	move.l	(28,%sp), %d1
	move.l	(32,%sp), %d2
	move.l	(36,%sp), %d3
	move.l	(40,%sp), %d4
	trap	#4
	bcs	1f
	move.l	%d1, (%a2)
	movem.l	(%sp)+, %d2-%d4/%a2
	rts
1:	movem.l	(%sp)+, %d2-%d4/%a2
	move.l	%d0, (4,%sp)
	jmp	___nextstep_error

#elif defined(__i386__)

	.text
	.align	2
	.globl	___nx_syscall2
___nx_syscall2:
	movl	4(%esp), %eax
	pushl	24(%esp)
	pushl	24(%esp)
	pushl	24(%esp)
	pushl	24(%esp)
	pushl	$0
	lcall	$0x2b, $0
	jc	1f
	addl	$20, %esp
	movl	8(%esp), %ecx
	movl	%edx, (%ecx)
	ret
1:	addl	$20, %esp
	movl	%eax, 4(%esp)
	jmp	___nextstep_error

#else
#error "NeXTSTEP runs on the 68k and i386"
#endif
