	.set	noreorder
	.set	noat
	.text
	.globl	gtmain_voice_start
gtmain_voice_start:
	lui	$6, %hi(g_gtmain_spu_driver_state)
	addiu	$6, $6, %lo(g_gtmain_spu_driver_state)
	addiu	$8, $6, 8
	sll	$1, $4, 2
	addu	$1, $1, $4
	sll	$4, $1, 3
	addu	$4, $4, $8
	addiu	$8, $0, 2
	sb	$8, 4($4)
	lhu	$8, 12($5)
	lhu	$9, 6($6)
	sb	$0, 1($4)
	multu	$8, $9
	sw	$0, 24($4)
	sw	$0, 32($4)
	lw	$8, 0($5)
	lw	$9, 4($5)
	lw	$10, 8($5)
	mflo	$11
	lb	$12, 15($5)
	sw	$8, 8($4)
	sw	$9, 12($4)
	sw	$10, 16($4)
	sw	$11, 28($4)
	andi	$8, $12, 1
	sb	$8, 36($4)
	addiu	$8, $0, 1
	sb	$8, 2($6)
	lui	$8, 0x1
	ori	$8, $8, 0x700
	jr	$31
	sw	$8, 4($4)
