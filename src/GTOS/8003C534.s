	.set	noreorder
	.set	noat
	.text
	.globl	gtos_voice_release
gtos_voice_release:
	lb	$2, 0($4)
	lui	$3, %hi(g_gtos_spu_voices)
	bltz	$2, .L_func_8003c534_ret
	addiu	$3, $3, %lo(g_gtos_spu_voices)
	sll	$1, $2, 2
	addu	$1, $1, $2
	sll	$2, $1, 3
	addu	$2, $2, $3
	addiu	$8, $0, 1
	lbu	$3, 4($2)
	sb	$8, 4($2)
	lw	$8, 20($2)
	nop
	bne	$8, $4, .L_func_8003c534_unlock
	nor	$8, $0, $0
	sb	$8, 0($4)
	sw	$0, 20($2)
.L_func_8003c534_unlock:
	jr	$31
	sb	$3, 4($2)
.L_func_8003c534_ret:
	jr	$31
	nop
	nop
	nop
	nop
