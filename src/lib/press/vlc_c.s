; LIBPRESS VLC_C
	opt	c+,at-,m+

	xdef	DecDCTvlcSize2
	xdef	DecDCTvlc2

	section	.text

DecDCTvlcSize2:
	la	t0,.data_1
	addi	at,a0,-1
	blez	at,.dec_dc_tvlc_size2_return
	lw	v0,0(t0)
	sll	at,a0,1
	jr	ra
	sw	at,0(t0)
.dec_dc_tvlc_size2_return:
	li	at,$00ffffff
	jr	ra
	sw	at,0(t0)

DecDCTvlc2:
	la	t0,.data_1
	addi	a2,a2,2048
	lui	at,$1
	add	a3,a2,at
	bne	a0,zero,.dec_dc_tvlc2_else
	lw	t1,0(t0)
	la	t0,.data_2
	lw	a0,0(t0)
	lw	a1,4(t0)
	lw	v0,8(t0)
	lw	v1,12(t0)
	lw	t4,16(t0)
	lw	t5,20(t0)
	lw	t7,24(t0)
	lw	t8,28(t0)
	lw	t9,32(t0)
	add	t1,t1,t1
	beq	zero,zero,.dec_dc_tvlc2_loop_2
	add	t6,a1,t1
.dec_dc_tvlc2_else:
	add	t5,zero,zero
	add	t7,zero,zero
	add	t8,zero,zero
	add	t9,zero,zero
	add	t1,t1,t1
	add	t6,a1,t1
	lw	t1,0(a0)
	lhu	t4,4(a0)
	lhu	t2,6(a0)
	lhu	v0,8(a0)
	lhu	v1,10(a0)
	addi	t2,t2,-3
	bltz	t2,.dec_dc_tvlc2_skip
	sll	t4,t4,10
	addi	t5,zero,1
.dec_dc_tvlc2_skip:
	addi	a0,a0,12
	sll	v0,v0,16
	or	v0,v0,v1
	or	v1,zero,zero
	sw	t1,0(a1)
	andi	t1,t1,$ffff
	sll	t1,t1,2
	addiu	t1,t1,4
	add	t1,t1,a1
	la	t0,.data_3
	sw	t1,0(t0)
	addi	a1,a1,2
.dec_dc_tvlc2_loop:
	beq	t5,zero,.dec_dc_tvlc2_else_4
	srl	t0,v0,22
	xori	at,t0,$3ff
	beq	at,zero,.dec_dc_tvlc2_loop_exit
	addi	a1,a1,2
	addi	at,t5,-3
	bltz	at,.dec_dc_tvlc2_skip_2
	addi	at,a2,-1024
	addi	at,at,-1024
.dec_dc_tvlc2_skip_2:
	srl	t0,v0,24
	sll	t0,t0,2
	add	t0,t0,at
	lhu	t1,0(t0)
	lhu	t2,2(t0)
	and	t0,zero,zero
	beq	t2,zero,.dec_dc_tvlc2_skip_4
	sllv	v0,v0,t1
	addi	at,zero,32
	sub	at,at,t2
	srlv	t0,v0,at
	bltz	v0,.dec_dc_tvlc2_skip_3
	sllv	v0,v0,t2
	addi	t3,zero,-1
	srlv	t3,t3,at
	sub	t0,t0,t3
.dec_dc_tvlc2_skip_3:
	add	v1,v1,t2
.dec_dc_tvlc2_skip_4:
	add	v1,v1,t1
	andi	at,v1,$10
	beq	at,zero,.dec_dc_tvlc2_skip_5
	andi	v1,v1,$f
	lhu	t1,0(a0)
	addi	a0,a0,2
	sllv	t1,t1,v1
	or	v0,v0,t1
.dec_dc_tvlc2_skip_5:
	addi	at,t5,-2
	bgtz	at,.dec_dc_tvlc2_else_3
	add	t1,t9,t0
	beq	at,zero,.dec_dc_tvlc2_else_2
	add	t1,t8,t0
	add	t1,t7,t0
	beq	zero,zero,.dec_dc_tvlc2_join
	add	t7,t7,t0
.dec_dc_tvlc2_else_2:
	beq	zero,zero,.dec_dc_tvlc2_join
	add	t8,t8,t0
.dec_dc_tvlc2_else_3:
	add	t9,t9,t0
.dec_dc_tvlc2_join:
	sll	t1,t1,2
	andi	t1,t1,$3ff
	or	t1,t4,t1
	addi	t5,t5,1
	addi	at,t5,-7
	bne	at,zero,.dec_dc_tvlc2_join_2
	sh	t1,0(a1)
	beq	zero,zero,.dec_dc_tvlc2_join_2
	addi	t5,t5,-6
.dec_dc_tvlc2_else_4:
	xori	at,t0,$1ff
	beq	at,zero,.dec_dc_tvlc2_loop_exit
	addi	a1,a1,2
	sll	v0,v0,10
	addi	v1,v1,10
	andi	at,v1,$10
	beq	at,zero,.dec_dc_tvlc2_skip_6
	andi	v1,v1,$f
	lhu	t1,0(a0)
	addi	a0,a0,2
	sllv	t1,t1,v1
	or	v0,v0,t1
.dec_dc_tvlc2_skip_6:
	or	t0,t4,t0
	sh	t0,0(a1)
.dec_dc_tvlc2_join_2:
	subu	at,a1,t6
	bgez	at,.dec_dc_tvlc2_loop_exit_3
	addi	a1,a1,2
.dec_dc_tvlc2_loop_2:
	srl	t0,v0,19
	sll	t0,t0,3
	add	t0,t0,a2
	lw	t1,0(t0)
	nop
	bne	t1,zero,.dec_dc_tvlc2_else_5
	andi	at,t1,$ff
	sll	v0,v0,8
	addi	v1,v1,8
	andi	at,v1,$10
	beq	at,zero,.dec_dc_tvlc2_skip_7
	andi	v1,v1,$f
	lhu	t0,0(a0)
	addi	a0,a0,2
	sllv	t0,t0,v1
	or	v0,v0,t0
.dec_dc_tvlc2_skip_7:
	srl	t0,v0,23
	sll	t0,t0,2
	add	t0,t0,a3
	lw	t1,0(t0)
	add	t3,zero,zero
	beq	zero,zero,.dec_dc_tvlc2_skip_8
	andi	at,t1,$ff
.dec_dc_tvlc2_else_5:
	lw	t3,4(t0)
.dec_dc_tvlc2_skip_8:
	sllv	v0,v0,at
	add	v1,v1,at
	andi	at,v1,$10
	beq	at,zero,.dec_dc_tvlc2_skip_9
	andi	v1,v1,$f
	lhu	t0,0(a0)
	addi	a0,a0,2
	sllv	t0,t0,v1
	or	v0,v0,t0
.dec_dc_tvlc2_skip_9:
	srl	t1,t1,16
	xori	at,t1,$7c1f
	beq	at,zero,.dec_dc_tvlc2_next
	xori	at,t1,$fe00
	beq	at,zero,.dec_dc_tvlc2_loop
	sh	t1,0(a1)
	beq	t3,zero,.dec_dc_tvlc2_loop_2
	addi	a1,a1,2
	andi	t2,t3,$ffff
	xori	at,t2,$7c1f
	beq	at,zero,.dec_dc_tvlc2_next
	xori	at,t2,$fe00
	beq	at,zero,.dec_dc_tvlc2_loop
	sh	t2,0(a1)
	srl	t2,t3,16
	beq	t2,zero,.dec_dc_tvlc2_loop_2
	addi	a1,a1,2
	xori	at,t2,$7c1f
	beq	at,zero,.dec_dc_tvlc2_next
	xori	at,t2,$fe00
	beq	at,zero,.dec_dc_tvlc2_loop
	sh	t2,0(a1)
	beq	zero,zero,.dec_dc_tvlc2_loop_2
	addi	a1,a1,2
.dec_dc_tvlc2_next:
	srl	t0,v0,16
	sh	t0,0(a1)
	addi	a1,a1,2
	lhu	t0,0(a0)
	addi	a0,a0,2
	sll	v0,v0,16
	sllv	t0,t0,v1
	beq	zero,zero,.dec_dc_tvlc2_loop_2
	or	v0,v0,t0
.dec_dc_tvlc2_loop_exit:
	la	t0,.data_3
	lw	t1,0(t0)
	ori	t0,zero,$fe00
.dec_dc_tvlc2_loop_3:
	subu	at,a1,t1
	bgez	at,.dec_dc_tvlc2_loop_exit_2
	nop
	sh	t0,0(a1)
	beq	zero,zero,.dec_dc_tvlc2_loop_3
	addi	a1,a1,2
.dec_dc_tvlc2_loop_exit_2:
#if SDK_RELEASE >= 410
	dw	$40096000
	nop
	lui	at,$0002
	or	t1,t1,at
	dw	$40896000
#endif
	jr	ra
	add	v0,zero,zero
.dec_dc_tvlc2_loop_exit_3:
	la	t0,.data_2
	sw	a0,0(t0)
	sw	a1,4(t0)
	sw	v0,8(t0)
	sw	v1,12(t0)
	sw	t4,16(t0)
	sw	t5,20(t0)
	sw	t7,24(t0)
	sw	t8,28(t0)
	sw	t9,32(t0)
	jr	ra
	addi	v0,zero,1
#if SDK_RELEASE < 410
	nop
#endif

	section	.data
.data_1:
	dw	$00ffffff
.data_2:
	dw	$00000000
	dw	$00000000
	dw	$00000000
	dw	$00000000
	dw	$00000000
	dw	$00000000
	dw	$00000000
	dw	$00000000
	dw	$00000000
.data_3:
	dw	$00000000
	dw	$00000000
