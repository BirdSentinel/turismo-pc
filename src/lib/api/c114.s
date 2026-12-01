#include <asm.h>
#include <kernel_call.h>

	.set	noreorder
	.text
#if SDK_RELEASE >= 420
	.word	0x21007350, 0x004236ad	/* "Ps", a byte that differs by library, then five more; nothing reads them */
#elif SDK_RELEASE >= 410
	.word	0x1a007350, 0x1041aa0a	/* "Ps", a byte that differs by library, then five more; nothing reads them */
#else
	.word	0x0a007350, 0x0036384b	/* "Ps", a byte that differs by library, then five more; nothing reads them */
#endif
	.globl	_96_remove
_96_remove:
	KERNEL_JUMP(0xa0, 114)
	nop
	nop
