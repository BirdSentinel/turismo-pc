	.set	noreorder
	.set	noat
	.text
	.globl	voice_set_priority
voice_set_priority:
	lb	$2, 0($4)
	lui	$7, %hi(g_gtmain_spu_driver_state)
	bltz	$2, .L_func_8007eaa8_ret
	addiu	$7, $7, %lo(g_gtmain_spu_driver_state)
	sll	$1, $2, 2
	addu	$1, $1, $2
	addiu	$3, $7, 8
	sll	$2, $1, 3
	addu	$2, $2, $3
	addiu	$8, $0, 1
	lbu	$3, 4($2)
	sb	$8, 4($2)
	lw	$8, 20($2)
	nop
	bne	$8, $4, .L_func_8007eaa8_unlock
	nop
	sb	$5, 3($2)
.L_func_8007eaa8_unlock:
	jr	$31
	sb	$3, 4($2)
.L_func_8007eaa8_ret:
	jr	$31
	nop
	nop
	nop
	nop
