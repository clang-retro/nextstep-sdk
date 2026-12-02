/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */

/*
 * int sigsetjmp(sigjmp_buf env, int savemask)
 *
 * The function form of picolibc's sigsetjmp macro. It calls
 * __sigjmp_getsigs(env, savemask) and then jumps to setjmp with the
 * jmp_buf in env (at offset 8, after savesigs and the signal set), so
 * that setjmp returns to the caller of sigsetjmp. sigjmp.c checks the
 * offset.
 */

#if defined(__m68k__)

	.text
	.align	1
	.globl	_sigsetjmp
_sigsetjmp:
	move.l	(8,%sp), -(%sp)
	move.l	(8,%sp), -(%sp)
	jsr	___sigjmp_getsigs
	lea	(8,%sp), %sp
	move.l	(4,%sp), %d0
	add.l	#8, %d0
	move.l	%d0, (4,%sp)
	jmp	_setjmp

#elif defined(__i386__)

	.text
	.align	2
	.globl	_sigsetjmp
_sigsetjmp:
	pushl	8(%esp)
	pushl	8(%esp)
	call	___sigjmp_getsigs
	addl	$8, %esp
	addl	$8, 4(%esp)
	jmp	_setjmp

#else
#error "NeXTSTEP runs on the 68k and i386"
#endif
