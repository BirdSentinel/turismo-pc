	.set	noreorder
	.set	noat
	.text
	.globl	gtmenu_voice_key_off
gtmenu_voice_key_off:
	lb	$2, 0($4)
	lui	$3, %hi(g_gtmenu_spu_voices)
	bltz	$2, .L_func_8002f558_ret
	addiu	$3, $3, %lo(g_gtmenu_spu_voices)
	sll	$1, $2, 2
	addu	$1, $1, $2
	sll	$2, $1, 3
	addu	$2, $2, $3
	addiu	$8, $0, 1
	lbu	$3, 4($2)
	sb	$8, 4($2)
	lw	$8, 20($2)
	ori	$9, $0, 0x100
	bne	$8, $4, .L_func_8002f558_unlock
	nop
	sh	$9, 6($2)
.L_func_8002f558_unlock:
	jr	$31
	sb	$3, 4($2)
.L_func_8002f558_ret:
	jr	$31
	nop
