; _patch_card: writes a jump to .Lhook over five words at +$28 of the address the exception handler's
; words at +$70 and +$74 load. _patch_card2: exchanges the four words at ChangeClearPAD's entry + $9c8
; with .Lswap's four, which call .Lswap; a second call exchanges them back.
	opt	c+
#include <hilo.h>
#include <kernel_call.h>

	xref	EnterCriticalSection
	xref	FlushCache
	xdef	_patch_card
	xdef	_patch_card2
#if SDK_RELEASE >= 410
	xdef	_copy_memcard_patch
#else
	xdef	_dsr_start
	xdef	_dsr_end
#endif

	section	.text

#if SDK_RELEASE >= 410
.Lmemcard_patch:
	lhu	t7,10(v1)
	lui	t0,0
	or	t8,t7,v0
	ori	t9,t8,$12
	sh	t9,10(v1)
	addiu	t0,zero,40
.Ldelay40:
	addiu	t0,t0,-1
	bne	t0,zero,.Ldelay40
	nop
	jr	ra
	nop
.Lhook:
	lw	v0,$1074(v1)
	nop
	andi	v0,v0,$80
	beq	v0,zero,.Lhook_done
	nop
.Lhook_wait:
	lw	v0,$1044(v1)
	nop
	andi	v0,v0,$80
	bne	v0,zero,.Lhook_wait
	nop
	lui	v0,1
	lw	v0,-$2004(v0)
	nop
	jr	v0
	nop
.Lhook_done:
	jr	ra
	nop
.Lmemcard_patch_end:

.Lhook_jump:
	lui	v0,$a001
	addiu	v0,v0,-$2054
	jr	v0
	nop
	nop
.Lhook_jump_end:

.Lswap_jump:
	lui	t0,$a001
	addiu	t0,t0,-$2080
	jalr	ra,t0
	nop
	nop
.Lswap_jump_end:

_patch_card:
	sw	ra,saved_ra
	jal	EnterCriticalSection
	nop
	addiu	t1,zero,86
	addiu	t2,zero,$b0
	jalr	ra,t2
	nop
	lw	v0,C0TBL_EXCEPTION(v0)
	nop
	lw	v1,$70(v0)
	nop
	andi	t1,v1,$ffff
	sll	t1,t1,16
	lw	v1,$74(v0)
	nop
	andi	t2,v1,$ffff
	addu	v1,t1,t2
	addiu	v0,v1,$28
	la	t2,.Lhook_jump
	la	t1,.Lhook_jump_end
.Lcopy1:
	lw	v1,0(t2)
	nop
	sw	v1,0(v0)
	addiu	t2,t2,4
	bne	t2,t1,.Lcopy1
	addiu	v0,v0,4
	opt	m-
	lui	at,1
	jal	FlushCache
	sw	v0,-$2004(at)
	opt	m+
	lw	ra,saved_ra
	nop
	jr	ra
	nop

_patch_card2:
	sw	ra,saved_ra
	jal	EnterCriticalSection
	nop
	addiu	t1,zero,87
	addiu	t2,zero,$b0
	jalr	ra,t2
	nop
	lw	v0,B0TBL_CHANGECLEARPAD(v0)
	nop
	lw	v1,$9c8(v0)
	la	t2,.Lswap_jump
	la	t1,.Lswap_jump_end
.Lcopy2:
	lw	t0,0(t2)
	nop
	sw	t0,$9c8(v0)
	addiu	t2,t2,4
	bne	t2,t1,.Lcopy2
	addiu	v0,v0,4
	jal	FlushCache
	nop
	lw	ra,saved_ra
	nop
	jr	ra
	nop

_copy_memcard_patch:
	ori	v0,zero,$df80
	la	t2,.Lmemcard_patch
	la	t1,.Lmemcard_patch_end
.Lcopy3:
	lw	v1,0(t2)
	nop
	sw	v1,0(v0)
	addiu	t2,t2,4
	bne	t2,t1,.Lcopy3
	addiu	v0,v0,4
	jr	ra
	nop
#else
_dsr_start:
	la	v0,_check_dsr
	jr	v0
	nop
	nop
_check_dsr:
_dsr_end:
	lw	v0,$1074(v1)
	nop
	andi	v0,v0,$80
	beq	v0,zero,.Lcheck_done
	nop
.Lcheck_wait:
	lw	v0,$1044(v1)
	nop
	andi	v0,v0,$80
	bne	v0,zero,.Lcheck_wait
	nop
	lw	v0,ret_adr
	nop
	jr	v0
	nop
.Lcheck_done:
	jr	ra
	nop

_patch_card:
	sw	ra,store
	jal	EnterCriticalSection
	nop
	KCALL	$b0,GetC0Table
	lw	v0,C0TBL_EXCEPTION(v0)
	nop
	lw	v1,$70(v0)
	nop
	andi	t1,v1,$ffff
	lw	v1,$74(v0)
	sll	t1,t1,16
	andi	t2,v1,$ffff
	addu	v1,t1,t2
	lui	t2,HI(_dsr_start)
	lui	t1,HI(_dsr_end)
	addiu	v0,v1,$28
	addiu	t2,t2,LO(_dsr_start)
	addiu	t1,t1,LO(_dsr_end)
.Lcopy:
	lw	v1,0(t2)
	addiu	t2,t2,4
	addiu	v0,v0,4
	bne	t2,t1,.Lcopy
	sw	v1,-4(v0)
	opt	m-
	lui	at,HI(ret_adr)
	jal	FlushCache
	sw	v0,LO(ret_adr)(at)
	opt	m+
	lw	ra,store
	nop
	jr	ra
	nop

_patch_wait_start:
	la	t0,_patch_wait_start
	jalr	ra,t0
	nop
	nop
_patch_wait_end:
	nop
	addiu	t0,zero,200
.Lwait_loop:
	addiu	t0,t0,-1
	bne	t0,zero,.Lwait_loop
	nop
	jr	ra
	nop

_patch_card2:
	sw	ra,store
	jal	EnterCriticalSection
	nop
	KCALL	$b0,GetB0Table
	lw	v0,B0TBL_CHANGECLEARPAD(v0)
	lui	t2,HI(_patch_wait_start)
	lui	t1,HI(_patch_wait_end)
	lw	v1,$9c8(v0)
	addiu	t2,t2,LO(_patch_wait_start)
	addiu	t1,t1,LO(_patch_wait_end)
.Lexchange:
	lw	v1,$9c8(v0)
	lw	t0,0(t2)
	addiu	t2,t2,4
	sw	v1,-4(t2)
	addiu	v0,v0,4
	bne	t2,t1,.Lexchange
	sw	t0,$9c8-4(v0)
	jal	FlushCache
	nop
	lw	ra,store
	nop
	jr	ra
	nop

; nothing calls _wait
_wait:
	lui	t6,50
	addiu	t6,t6,-1
.Lwait_spin:
	bne	t6,zero,.Lwait_spin
	addiu	t6,t6,-1
	jr	ra
	nop
	nop
	nop
	nop
#endif

bss	group	bss
	section	.bss,bss
#if SDK_RELEASE >= 410
saved_ra:
	dsw	1
unused:			; 12 bytes: nothing reads them
	dsw	3
#else
store:
	dsw	1
ret_adr:
	dsw	1
unused:			; 8 bytes: nothing reads them
	dsw	2
#endif
