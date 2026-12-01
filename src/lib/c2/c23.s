#include <asm.h>
#include <kernel_call.h>

	.set	noreorder
	.text
	.globl	strcmp
strcmp:
	KERNEL_JUMP(0xa0, 23)
