/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Objective-C message dispatch. Each function finds the IMP with
 * __objc_msg_lookup(class, selector) and jumps to it with the arguments
 * of the caller unchanged. A message to nil returns 0.
 *
 * objc_msgSend(self, op, ...)
 * objc_msgSend_stret(self, op, ...): the method returns a structure. On
 *   the 68k the address of the result is in a1 (as for objc_msgSend). On
 *   the i386 it is the first argument on the stack and the callee removes
 *   it.
 * objc_msgSend_fpret(self, op, ...): i386, the method returns a floating
 *   point value in st(0).
 * objc_msgSendSuper(super, op, ...), objc_msgSendSuper_stret: super points
 *   to {receiver, class}; the search starts at class and the method gets
 *   receiver as self.
 * objc_msgSendv(self, op, size, frame): send op with a copy of the size
 *   bytes of arguments at frame (self and op first).
 * _objc_msgForward: the IMP for a selector that no method answers. It
 *   sends forward:: with the selector and the address of the arguments.
 */

#if defined(__m68k__)

	.text
	.align	1
	.globl	_objc_msgSend
	.globl	_objc_msgSend_stret
	.globl	_objc_msgSend_fpret
_objc_msgSend:
_objc_msgSend_stret:
_objc_msgSend_fpret:
	move.l	(4,%sp), %d0
	beq	9f
	move.l	%a1, -(%sp)
	move.l	(12,%sp), -(%sp)
	move.l	%d0, %a0
	move.l	(%a0), -(%sp)
	jsr	___objc_msg_lookup
	lea	(8,%sp), %sp
	move.l	(%sp)+, %a1
	move.l	%d0, %a0
	jmp	(%a0)
9:	moveq	#0, %d0
	moveq	#0, %d1
	move.l	%d0, %a0
	rts

	.align	1
	.globl	_objc_msgSendSuper
	.globl	_objc_msgSendSuper_stret
_objc_msgSendSuper:
_objc_msgSendSuper_stret:
	move.l	%a1, -(%sp)
	move.l	(8,%sp), %a0
	move.l	(12,%sp), -(%sp)
	move.l	(4,%a0), -(%sp)
	jsr	___objc_msg_lookup
	lea	(8,%sp), %sp
	move.l	(%sp)+, %a1
	move.l	(4,%sp), %a0
	move.l	(%a0), (4,%sp)
	move.l	%d0, %a0
	jmp	(%a0)

	.align	1
	.globl	_objc_msgSendv
_objc_msgSendv:
	move.l	%a2, -(%sp)
	move.l	%a3, -(%sp)
	move.l	%sp, %a3
	move.l	(20,%a3), %d0
	moveq	#3, %d1
	add.l	%d1, %d0
	moveq	#-4, %d1
	and.l	%d1, %d0
	move.l	%sp, %d1
	sub.l	%d0, %d1
	move.l	%d1, %sp
	move.l	(24,%a3), %a0
	move.l	%sp, %a2
	lsr.l	#2, %d0
	moveq	#-1, %d1
	bra	2f
1:	move.l	(%a0)+, (%a2)+
	add.l	%d1, %d0
2:	move.l	%d0, %d0		/* set the flags: no tst in the LLVM assembler */
	bne	1b
	move.l	(12,%a3), (0,%sp)
	move.l	(16,%a3), (4,%sp)
	jsr	_objc_msgSend
	move.l	%a3, %sp
	move.l	(%sp)+, %a3
	move.l	(%sp)+, %a2
	rts

	.align	1
	.globl	__objc_msgForward
__objc_msgForward:
	move.l	%a2, -(%sp)
	move.l	%sp, %a2
	lea	(8,%a2), %a0
	move.l	%a0, -(%sp)
	move.l	(12,%a2), -(%sp)
	move.l	___objc_forward_sel, -(%sp)
	move.l	(8,%a2), -(%sp)
	jsr	_objc_msgSend
	move.l	%a2, %sp
	move.l	(%sp)+, %a2
	rts

#elif defined(__i386__)

	.text
	.align	2
	.globl	_objc_msgSend
_objc_msgSend:
	movl	4(%esp), %eax
	testl	%eax, %eax
	je	9f
	pushl	8(%esp)
	pushl	(%eax)
	call	___objc_msg_lookup
	addl	$8, %esp
	jmp	*%eax
9:	xorl	%edx, %edx
	ret

	.align	2
	.globl	_objc_msgSend_fpret
_objc_msgSend_fpret:
	movl	4(%esp), %eax
	testl	%eax, %eax
	je	9f
	pushl	8(%esp)
	pushl	(%eax)
	call	___objc_msg_lookup
	addl	$8, %esp
	jmp	*%eax
9:	fldz
	ret

	.align	2
	.globl	_objc_msgSend_stret
_objc_msgSend_stret:
	movl	8(%esp), %eax
	testl	%eax, %eax
	je	9f
	pushl	12(%esp)
	pushl	(%eax)
	call	___objc_msg_lookup
	addl	$8, %esp
	jmp	*%eax
9:	ret	$4

	.align	2
	.globl	_objc_msgSendSuper
_objc_msgSendSuper:
	movl	4(%esp), %eax
	pushl	8(%esp)
	pushl	4(%eax)
	call	___objc_msg_lookup
	addl	$8, %esp
	movl	4(%esp), %ecx
	movl	(%ecx), %ecx
	movl	%ecx, 4(%esp)
	jmp	*%eax

	.align	2
	.globl	_objc_msgSendSuper_stret
_objc_msgSendSuper_stret:
	movl	8(%esp), %eax
	pushl	12(%esp)
	pushl	4(%eax)
	call	___objc_msg_lookup
	addl	$8, %esp
	movl	8(%esp), %ecx
	movl	(%ecx), %ecx
	movl	%ecx, 8(%esp)
	jmp	*%eax

	.align	2
	.globl	_objc_msgSendv
_objc_msgSendv:
	pushl	%ebp
	movl	%esp, %ebp
	pushl	%esi
	pushl	%edi
	movl	16(%ebp), %ecx
	addl	$3, %ecx
	andl	$-4, %ecx
	subl	%ecx, %esp
	movl	20(%ebp), %esi
	movl	%esp, %edi
	cld
	rep movsb
	movl	8(%ebp), %eax
	movl	%eax, 0(%esp)
	movl	12(%ebp), %eax
	movl	%eax, 4(%esp)
	call	_objc_msgSend
	leal	-8(%ebp), %esp
	popl	%edi
	popl	%esi
	popl	%ebp
	ret

	.align	2
	.globl	__objc_msgForward
__objc_msgForward:
	pushl	%ebp
	movl	%esp, %ebp
	leal	8(%ebp), %eax
	pushl	%eax
	pushl	12(%ebp)
	pushl	___objc_forward_sel
	pushl	8(%ebp)
	call	_objc_msgSend
	leave
	ret

#else
#error "NeXTSTEP runs on the 68k and i386"
#endif
