/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The signal trampoline and sigreturn.
 *
 * sigvec gives the kernel __sigtramp as the handler of each caught
 * signal. The kernel calls __sigtramp on a stack that holds the signal
 * number, the code and the address of a struct sigcontext (in this
 * order, with no return address). __sigtramp saves the scratch
 * registers, calls __sigcatch[sig](sig, code, scp), restores the
 * registers, and calls sigreturn(scp) (system call 103). The kernel reads
 * the argument of sigreturn from the user stack, as for a call: the
 * address of the sigcontext is above a return address slot.
 */

#if defined(__m68k__)

	.text
	.align	1
	.globl	___sigtramp
___sigtramp:
	movem.l	%d0-%d1/%a0-%a1, -(%sp)
	move.l	(16,%sp), %d0
	add.l	%d0, %d0
	add.l	%d0, %d0
	lea	___sigcatch, %a0
	move.l	%a0, %d1		/* no adda in the LLVM assembler */
	add.l	%d0, %d1
	move.l	%d1, %a0
	move.l	(%a0), %a0
	move.l	(24,%sp), -(%sp)	/* scp */
	move.l	(24,%sp), -(%sp)	/* code */
	move.l	(24,%sp), -(%sp)	/* sig */
	jsr	(%a0)
	lea	(12,%sp), %sp
	movem.l	(%sp)+, %d0-%d1/%a0-%a1
	lea	(4,%sp), %sp		/* scp is now at (4,%sp) */
	moveq	#103, %d0
	trap	#4
	jmp	_abort

	.align	1
	.globl	_sigreturn
_sigreturn:
	move.l	%sp, %a0
	move.l	(4,%a0), %d1
	moveq	#103, %d0
	trap	#4
	move.l	%d0, (4,%sp)
	jmp	___nextstep_error

#elif defined(__i386__)

	.text
	.align	2
	.globl	___sigtramp
___sigtramp:
	pushl	%eax
	pushl	%ecx
	pushl	%edx
	cld
	movl	12(%esp), %eax
	movl	___sigcatch(,%eax,4), %eax
	pushl	20(%esp)		/* scp */
	pushl	20(%esp)		/* code */
	pushl	20(%esp)		/* sig */
	call	*%eax
	addl	$12, %esp
	popl	%edx
	popl	%ecx
	popl	%eax
	addl	$4, %esp		/* scp is now at 4(%esp) */
	movl	$103, %eax
	lcall	$0x2b, $0
	call	_abort

	.align	2
	.globl	_sigreturn
_sigreturn:
	movl	$103, %eax
	lcall	$0x2b, $0
	pushl	%eax
	call	___nextstep_error
	addl	$4, %esp
	ret

#else
#error "NeXTSTEP runs on the 68k and i386"
#endif
