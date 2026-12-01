; _patch_gte: patches the kernel's exception handler for GTE instruction handling.
	opt	c+
#include <hilo.h>
#include <kernel_call.h>

	xref	EnterCriticalSection
	xref	FlushCache
	xref	ExitCriticalSection
	xdef	_patch_gte

	section	.text

_patch_gte:
	sw	ra,save_ra
	jal	EnterCriticalSection
	nop
#if SDK_RELEASE >= 410
	addiu	t1,zero,86
	addiu	t2,zero,$b0
	jalr	t2
	nop
	lw	v0,C0TBL_EXCEPTION(v0)
	nop
	addiu	v0,v0,40
	addu	t7,v0,zero
	lui	t2,HI(.Lexpect_start)
	addiu	t2,t2,LO(.Lexpect_start)
	lui	t1,HI(.Lexpect_end)
	addiu	t1,t1,LO(.Lexpect_end)
.Lcheck_loop:
	lw	v1,0(t2)
	lw	t3,0(v0)
	addiu	t2,t2,4
	bne	v1,t3,.Ldone
	addiu	v0,v0,4
	bne	t2,t1,.Lcheck_loop
	nop
	addu	v0,t7,zero
	lui	t2,HI(.Lpatch_start)
	addiu	t2,t2,LO(.Lpatch_start)
	lui	t1,HI(.Lpatch_end)
	addiu	t1,t1,LO(.Lpatch_end)
.Lcopy_loop:
	lw	v1,0(t2)
	nop
	sw	v1,0(v0)
	addiu	t2,t2,4
	bne	t2,t1,.Lcopy_loop
	addiu	v0,v0,4
.Ldone:
	jal	FlushCache
	nop
	jal	ExitCriticalSection
	nop
	lw	ra,save_ra
	nop
	jr	ra
	nop

.Lexpect_start:
	sw	at,4(k0)
	sw	v0,8(k0)
	sw	v1,12(k0)
	sw	ra,124(k0)
	dw	$40037000
	nop
.Lexpect_end:
.Lpatch_start:
	sw	at,4(k0)
	sw	v0,8(k0)
	dw	$40026800
	sw	v1,12(k0)
	dw	$40037000
	sw	ra,124(k0)
.Lpatch_end:
	nop
#else
	KCALL	$b0,GetC0Table
	lui	t2,HI(.Lpatch_start)
	lui	t1,HI(.Lpatch_end)
	lw	v0,C0TBL_EXCEPTION(v0)
	addiu	t2,t2,LO(.Lpatch_start)
	addiu	t1,t1,LO(.Lpatch_end)
.Lcopy_loop:
	lw	v1,0(t2)
	addiu	t2,t2,4
	addiu	v0,v0,4
	bne	t2,t1,.Lcopy_loop
	sw	v1,-4(v0)
	jal	FlushCache
	nop
	jal	ExitCriticalSection
	nop
	lw	ra,save_ra
	nop
	jr	ra
	nop

.Lpatch_start:
	nop
	nop
	addiu	k0,zero,$100
	lw	k0,8(k0)
	nop
	lw	k0,0(k0)
	nop
	addi	k0,k0,8
	sw	at,4(k0)
	sw	v0,8(k0)
	sw	v1,12(k0)
	sw	ra,124(k0)
	mfc0	v0,cause
	nop
.Lpatch_end:
#endif

bss	group	bss
	section	.bss,bss
save_ra:
	dsw	1
unused:			; 12 bytes: nothing reads them
	dsw	3
