#include <asm.h>
#include <kernel_call.h>

	.set	noreorder
	.text
#if SDK_RELEASE >= 420
	.globl	firstfile2
firstfile2:
#else
	.globl	firstfile
firstfile:
#endif
	KERNEL_JUMP(0xb0, 66)
