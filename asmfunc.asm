section .text
bits 64
default rel
global dist_asm

dist_asm:
	mov r10, [rsp + 40] ;y2
	mov r11, [rsp + 48] ;z
	xor rax, rax

L1:
	movss xmm0, [r8 + rax*4] ;x2
	subss xmm0, [rdx + rax*4] ;x2 - x1
	movss xmm1, [r10 + rax*4] ;y2
	subss xmm1, [r9 + rax*4] ;y2 - y1
	mulss xmm0, xmm0 ;square the difference of x values
	mulss xmm1, xmm1 ;square the difference of y values
	addss xmm0, xmm1 ;add x and y
	sqrtss xmm0, xmm0 ;sqrt of sum 
	movss [r11 + rax*4], xmm0
	inc rax
	cmp eax, ecx
	jl L1
	ret