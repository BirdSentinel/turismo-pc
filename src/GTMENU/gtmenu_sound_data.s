; GTMENU sound driver initialized state (48 B, identical JP/US/EU).
	opt	c+
	xdef	g_gtmenu_spu_driver_ready
	xdef	g_gtmenu_spu_tick_counter
	xdef	g_gtmenu_seq_driver_ready
	section	.data
g_gtmenu_spu_driver_ready:
	dw	$00000000,$00000000,$00000000,$00000000
g_gtmenu_spu_tick_counter:
	dw	$00000000,$00000000,$00000000,$00000000
g_gtmenu_seq_driver_ready:
	dw	$00000000,$00000000,$00000000,$00000000
