	.set	noreorder
	.set	noat
	.text
	.globl	voice_release
voice_release:
	lb	$2, 0($4)
	lui	$3, %hi(g_gtmain_spu_voice_pool)
	bltz	$2, .L_func_8007e8a8_ret
	addiu	$3, $3, %lo(g_gtmain_spu_voice_pool)
	sll	$1, $2, 2
	addu	$1, $1, $2
	sll	$2, $1, 3
	addu	$2, $2, $3
	addiu	$8, $0, 1
	lbu	$3, 4($2)
	sb	$8, 4($2)
	lw	$8, 20($2)
	nop
	bne	$8, $4, .L_func_8007e8a8_unlock
	nor	$8, $0, $0
	sb	$8, 0($4)
	sw	$0, 20($2)
.L_func_8007e8a8_unlock:
	jr	$31
	sb	$3, 4($2)
.L_func_8007e8a8_ret:
	jr	$31
	nop
	nop
	nop
	nop
