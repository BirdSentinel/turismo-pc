	.set	noreorder
	.set	noat
	.text
	.globl	gtos_voice_set_volume
gtos_voice_set_volume:
	lb	$2, 0($4)
	lui	$3, %hi(g_gtos_spu_voices)
	bltz	$2, .L_func_8003c5f4_ret
	addiu	$3, $3, %lo(g_gtos_spu_voices)
	sll	$1, $2, 2
	addu	$1, $1, $2
	sll	$2, $1, 3
	addu	$2, $2, $3
	addiu	$8, $0, 1
	lbu	$3, 4($2)
	sb	$8, 4($2)
	lw	$8, 20($2)
	addiu	$9, $0, 2
	bne	$8, $4, .L_func_8003c5f4_unlock
	lw	$5, 0($5)
	sb	$9, 4($2)
	lbu	$9, 5($2)
	sw	$5, 8($2)
	ori	$9, $9, 2
	sb	$9, 5($2)
.L_func_8003c5f4_unlock:
	jr	$31
	sb	$3, 4($2)
.L_func_8003c5f4_ret:
	jr	$31
	nop
