; _patch_pad: keeps ChangeClearPAD's B0 entry + $884 and + $894, which EnablePAD and DisablePAD jump to,
; and writes zero to the eleven words from its entry + $594.
	opt	c+
#include <hilo.h>
#include <kernel_call.h>

	xref	EnterCriticalSection
	xref	FlushCache
	xdef	_patch_pad
	xdef	EnablePAD
#if SDK_RELEASE >= 410
	xdef	DisablePAD
#else
	xdef	DesablePAD
#endif

	section	.text

EnablePAD:
	lw	t1,enable_pad
	nop
	jr	t1
	nop
#if SDK_RELEASE >= 410
DisablePAD:
#else
DesablePAD:
#endif
	lw	t1,disable_pad
	nop
	jr	t1
	nop
_patch_pad:
	sw	ra,saved_ra
	jal	EnterCriticalSection
	nop
#if SDK_RELEASE >= 410
	addiu	t1,zero,87
	addiu	t2,zero,$b0
	jalr	t2
	nop
	lw	v0,B0TBL_CHANGECLEARPAD(v0)
	addiu	t1,zero,11
	addi	v1,v0,$884
	opt	m-
	lui	at,HI(enable_pad)
	sw	v1,LO(enable_pad)(at)
	addi	v1,v0,$894
	lui	at,HI(disable_pad)
	sw	v1,LO(disable_pad)(at)
	opt	m+
.clear:
	sw	zero,$594(v0)
	addiu	v0,v0,4
	addiu	t1,t1,-1
	bne	t1,zero,.clear
	nop
#else
	KCALL	$b0,GetB0Table
	lw	v0,B0TBL_CHANGECLEARPAD(v0)
	opt	m-
	lui	at,HI(enable_pad)
	addi	v1,v0,$884
	sw	v1,LO(enable_pad)(at)
	lui	at,HI(disable_pad)
	addi	v1,v0,$894
	addiu	t1,zero,11
	sw	v1,LO(disable_pad)(at)
	opt	m+
.clear:
	addiu	t1,t1,-1
	sw	zero,$594(v0)
	bne	t1,zero,.clear
	addiu	v0,v0,4
#endif
	jal	FlushCache
	nop
	lw	ra,saved_ra
	nop
	jr	ra
	nop
#if SDK_RELEASE >= 410
	nop
	nop
#endif

bss	group	bss
#if SDK_RELEASE >= 410
	section	.bss,bss
#else
	section	.sbss,bss
#endif
saved_ra:
	dsw	1
unused:			; 4 bytes: nothing reads them
	dsw	1
enable_pad:
	dsw	1
disable_pad:
	dsw	1
