	.set	noreorder
	.set	noat
	.text
	.globl	sound_stop_all_if_init_gtend
sound_stop_all_if_init_gtend:
	lui	$14, %hi(g_gtend_spu_driver_ready)
	lw	$14, %lo(g_gtend_spu_driver_ready)($14)
	addiu	$29, $29, -24
	beq	$14, $0, .L_func_80016dbc_ret
	sw	$31, 20($29)
	jal	sound_stop_all_voices_gtend
	nop
.L_func_80016dbc_ret:
	lw	$31, 20($29)
	addiu	$29, $29, 24
	jr	$31
	nop
	.globl	sound_stop_all_voices_gtend
sound_stop_all_voices_gtend:
	lui	$10, %hi(g_gtend_spu_driver_ready)
	addiu	$10, $10, %lo(g_gtend_spu_driver_ready)
	addiu	$29, $29, -32
	lw	$9, 0($10)
	lui	$2, %hi(g_gtend_spu_voices)
	sw	$31, 20($29)
	sw	$0, 0($10)
	addiu	$2, $2, %lo(g_gtend_spu_voices)
	or	$3, $0, $0
	addiu	$8, $0, 24
	addiu	$7, $0, -1
	addiu	$6, $0, 1
	addiu	$5, $0, 2
.L_func_80016de8_loop:
	lw	$4, 20($2)
	sb	$5, 5($2)
	sw	$0, 8($2)
	sb	$6, 7($2)
	sb	$0, 6($2)
	sb	$0, 4($2)
	beq	$4, $0, .L_func_80016de8_next
	sb	$0, 0($2)
	sb	$7, 0($4)
	sw	$0, 20($2)
.L_func_80016de8_next:
	addiu	$3, $3, 1
	bne	$3, $8, .L_func_80016de8_loop
	addiu	$2, $2, 40
	jal	sound_driver_update_gtend
	sw	$9, 28($29)
	lw	$9, 28($29)
	lw	$31, 20($29)
	lui	$10, %hi(g_gtend_spu_driver_ready)
	addiu	$10, $10, %lo(g_gtend_spu_driver_ready)
	addiu	$29, $29, 32
	jr	$31
	sw	$9, 0($10)
	nop
	nop
