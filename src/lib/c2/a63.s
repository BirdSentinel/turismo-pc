#include <asm.h>
#include <kernel_call.h>

	.set	noreorder
	.text
#if SDK_RELEASE >= 420
	.word	0x21017350, 0x004237ad	/* "Ps", a byte that differs by library, then five more; nothing reads them */
#elif SDK_RELEASE >= 370
	.word	0x0c017350, 0x003796da	/* "Ps", a byte that differs by library, then five more; nothing reads them */
#else
	.word	0x0a017350, 0x1036d11a	/* "Ps", a byte that differs by library, then five more; nothing reads them */
#endif
	.globl	puts
puts:
	KERNEL_JUMP(0xb0, 63)
	nop
	nop
