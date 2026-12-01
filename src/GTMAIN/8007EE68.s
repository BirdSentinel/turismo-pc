	.set	noreorder
	.set	noat
	.text
	.globl	gtmain_voice_alloc
gtmain_voice_alloc:
	lui	$7, %hi(g_gtmain_spu_driver_state)
	addiu	$7, $7, %lo(g_gtmain_spu_driver_state)
	lb	$2, 0($7)
	addiu	$6, $0, 23
	sll	$1, $2, 2
	addu	$1, $1, $2
	sll	$3, $1, 3
	addu	$3, $3, $7
	addiu	$3, $3, 8
	or	$5, $6, $0
.L_func_8007ee68_free_loop:
	bne	$2, $6, .L_func_8007ee68_free_chk
	addiu	$3, $3, 40
	addiu	$3, $7, 8
	nor	$2, $0, $0
.L_func_8007ee68_free_chk:
	lbu	$8, 4($3)
	lbu	$9, 0($3)
	bne	$8, $0, .L_func_8007ee68_free_next
	addiu	$2, $2, 1
	bne	$9, $0, .L_func_8007ee68_free_next
	ori	$8, $0, 1
	sb	$8, 4($3)
	lbu	$9, 0($3)
	nop
	bne	$9, $0, .L_func_8007ee68_free_unlock
	nop
.L_func_8007ee68_take_free:
	sb	$4, 3($3)
	jr	$31
	sb	$2, 0($7)
.L_func_8007ee68_free_unlock:
	sb	$0, 4($3)
.L_func_8007ee68_free_next:
	bne	$5, $0, .L_func_8007ee68_free_loop
	addiu	$5, $5, -1
	xor	$14, $14, $14
	addiu	$5, $0, 23
.L_func_8007ee68_steal_loop:
	bne	$2, $6, .L_func_8007ee68_steal_chk
	addiu	$3, $3, 40
	addiu	$3, $7, 8
	nor	$2, $0, $0
.L_func_8007ee68_steal_chk:
	lbu	$8, 4($3)
	addiu	$2, $2, 1
	bne	$8, $0, .L_func_8007ee68_steal_next
	ori	$9, $0, 1
	sb	$9, 4($3)
	lw	$8, 0($3)
	ori	$10, $0, 1
	andi	$9, $8, 0xff
	beq	$9, $0, .L_func_8007ee68_take_free
	srl	$11, $8, 16
	bne	$9, $10, .L_func_8007ee68_steal_unlock
	srl	$10, $8, 24
	sltu	$1, $10, $4
	bne	$1, $0, .L_func_8007ee68_steal_unlock
	andi	$11, $11, 0xff
	bne	$11, $0, .L_func_8007ee68_steal_cmp
	lw	$12, 24($3)
	lbu	$11, 6($3)
.L_func_8007ee68_steal_cmp:
	beq	$14, $0, .L_func_8007ee68_steal_best
	nop
	bne	$10, $25, .L_func_8007ee68_steal_replace
	slt	$8, $11, $24
	bne	$8, $0, .L_func_8007ee68_steal_replace
	sltu	$8, $15, $12
	bne	$8, $0, .L_func_8007ee68_steal_replace
	nop
.L_func_8007ee68_steal_replace:
	sb	$0, 4($14)
.L_func_8007ee68_steal_best:
	or	$13, $2, $0
	or	$14, $3, $0
	or	$15, $12, $0
	or	$24, $11, $0
	beq	$0, $0, .L_func_8007ee68_steal_next
	or	$25, $10, $0
.L_func_8007ee68_steal_unlock:
	sb	$0, 4($3)
.L_func_8007ee68_steal_next:
	bne	$5, $0, .L_func_8007ee68_steal_loop
	addiu	$5, $5, -1
	bne	$14, $0, .L_func_8007ee68_commit_steal
	or	$2, $13, $0
	jr	$31
	nor	$2, $0, $0
.L_func_8007ee68_commit_steal:
	lw	$8, 20($14)
	nor	$9, $0, $0
	beq	$8, $0, .L_func_8007ee68_commit_done
	lui	$10, 0x100
	sw	$0, 20($14)
	sb	$9, 0($8)
.L_func_8007ee68_commit_done:
	ori	$10, $10, 1
	sw	$10, 4($14)
	jr	$31
	sb	$2, 0($7)
	nop
