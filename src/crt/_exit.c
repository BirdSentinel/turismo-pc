/* BIOS A0:06 _exit stub used by the Polyphony mini-CRT. */

asm("	.comm	__DTOR_LIST__, 4\n"
    "	.text\n"
    "	.set	noreorder\n"
    "	.globl	_crt_exit\n"
    "_crt_exit:\n"
    "	addiu	$9, $0, 6\n"
    "	addiu	$2, $0, 0xa0\n"
    "	jr	$2\n"
    "	nop\n"
    "	.set	reorder\n");
