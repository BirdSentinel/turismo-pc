; GTOS (Japan) options menu tables and lap count strings.
	opt	c+
	xref	menu_screen_noop
	xref	root_screen_update
	xref	exit_screen_update
	xref	root_screen_draw
	xref	root_screen_enter
	xref	root_screen_return
	xref	exit_screen_draw
	xref	exit_screen_enter
	xref	g_jp_80077A28
	xref	g_jp_80077A34
	xref	g_jp_80077A3C
	xref	g_jp_80077A50
	xref	g_jp_80077A58
	xref	g_jp_80077A74
	xref	g_jp_80077B00
	xref	g_jp_80077B08
	xref	g_jp_80077B10
	xref	g_jp_80077B18
	xref	g_jp_80077B1C
	xref	g_jp_80077B20
	xref	g_jp_80077B24
	xdef	g_jp_80049504
	xdef	g_jp_8004950C
	xdef	g_jp_80049514
	xdef	g_jp_8004951C
	xdef	g_jp_80049524
	xdef	g_jp_8004952C
	xdef	g_jp_80049534
	xdef	g_jp_8004953C
	xdef	g_jp_80049544
	xdef	g_jp_8004954C
	xdef	g_gtos_car_banner_sprites
	xdef	g_gtos_root_screen
	xdef	g_gtos_exit_screen
	xdef	car_display_pitch
	xdef	car_display_wheel_bank
	xdef	car_display_bg_rect
	xdef	g_gtos_opt_on_off_labels
	xdef	g_gtos_opt_tire_damage_labels
	xdef	g_gtos_opt_handicap_labels
	xdef	g_gtos_opt_2p_laps_labels
	xdef	g_gtos_opt_cfg1_value_limits
	xdef	g_gtos_opt_cfg1_items
	section	.rdata
g_jp_80049504:
	db	$46,$52,$45,$45,$00,$00,$00,$00
g_jp_8004950C:
	db	$33,$30,$20,$4c,$41,$50,$53,$00
g_jp_80049514:
	db	$32,$30,$20,$4c,$41,$50,$53,$00
g_jp_8004951C:
	db	$31,$35,$20,$4c,$41,$50,$53,$00
g_jp_80049524:
	db	$31,$30,$20,$4c,$41,$50,$53,$00
g_jp_8004952C:
	db	$37,$20,$4c,$41,$50,$53,$00,$00
g_jp_80049534:
	db	$35,$20,$4c,$41,$50,$53,$00,$00
g_jp_8004953C:
	db	$33,$20,$4c,$41,$50,$53,$00,$00
g_jp_80049544:
	db	$32,$20,$4c,$41,$50,$53,$00,$00
g_jp_8004954C:
	db	$31,$20,$4c,$41,$50,$00,$00,$00
	section	.data
g_gtos_car_banner_sprites:
	db	$1e,$00,$00,$00,$00,$00,$f8,$7f,$00,$01,$30,$00,$00,$01,$30,$00
	db	$1e,$00,$00,$00,$00,$30,$f9,$7f,$00,$01,$30,$00,$00,$01,$30,$00
	db	$1e,$00,$00,$00,$00,$60,$fa,$7f,$00,$01,$30,$00,$00,$01,$30,$00
	db	$1e,$00,$00,$00,$00,$90,$fb,$7f,$00,$01,$30,$00,$00,$01,$30,$00
g_gtos_root_screen:
	db	$00,$02,$00,$00,$00,$00,$00,$00
	dw	root_screen_update
	dw	root_screen_draw
	dw	root_screen_enter
	dw	root_screen_return
	db	$00,$00,$00,$00
g_gtos_exit_screen:
	db	$00,$02,$00,$00,$00,$00,$00,$00
	dw	exit_screen_update
	dw	exit_screen_draw
	dw	exit_screen_enter
	dw	menu_screen_noop
	db	$00,$00,$00,$00
car_display_pitch:
	db	$a0,$ff
car_display_wheel_bank:
	db	$00,$00
car_display_bg_rect:
	db	$00,$00,$00,$00,$40,$01,$f0,$00
g_gtos_opt_on_off_labels:
	dw	g_jp_80077B1C
	dw	g_jp_80077B18
g_gtos_opt_tire_damage_labels:
	dw	g_jp_80077B00
	dw	g_jp_80077B08
	dw	g_jp_80077B10
g_gtos_opt_handicap_labels:
	dw	g_jp_80077B00
	dw	g_jp_80077B20
	dw	g_jp_80077B24
g_gtos_opt_2p_laps_labels:
	dw	g_jp_8004954C
	dw	g_jp_80049544
	dw	g_jp_8004953C
	dw	g_jp_80049534
	dw	g_jp_8004952C
	dw	g_jp_80049524
	dw	g_jp_8004951C
	dw	g_jp_80049514
	dw	g_jp_8004950C
	dw	g_jp_80049504
g_gtos_opt_cfg1_value_limits:
	db	$0a,$03,$03,$02,$02,$02,$00,$00
g_gtos_opt_cfg1_items:
	db	$01,$00,$00,$00
	dw	g_jp_80077A34
	db	$01,$00,$00,$00
	dw	g_jp_80077A28
	db	$01,$00,$00,$00
	dw	g_jp_80077A3C
	db	$05,$00,$00,$00
	dw	g_jp_80077A50
	db	$01,$00,$00,$00
	dw	g_jp_80077A58
	db	$05,$00,$00,$00
	dw	g_jp_80077A74
