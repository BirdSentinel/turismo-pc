; GTOS (Japan) arcade UI/course tables and track-length strings.
	opt	c+
	xref	k_gtos_str_2p_battle_jp
	xref	k_gtmain_mc_save_game_label
	xref	k_gtmain_mc_load_game_label
	xref	g_gtos_arcade_mode_banner_sprs
	xref	g_jp_800769C8
	xref	g_jp_800769D4
	xref	g_jp_800777FC
	xref	g_jp_80077868
	xref	g_jp_80077878
	xref	g_jp_800778A8
	xref	g_jp_800778B4
	xref	g_jp_800778CC
	xref	g_jp_800778E4
	xref	g_jp_80077924
	xref	g_jp_80077934
	xref	g_jp_80077940
	xdef	g_jp_80049248
	xdef	g_jp_80049250
	xdef	g_jp_80049258
	xdef	g_jp_80049260
	xdef	g_jp_80049268
	xdef	g_jp_80049270
	xdef	g_jp_80049278
	xdef	g_jp_80049280
	xdef	g_jp_80049288
	xdef	g_gtos_carcade_stream_busy_eu
	xdef	g_gtos_carcade_stream_busy
	xdef	k_gtos_arcade_car_slot_map
	xdef	k_gtos_carcade_maker_base_entries
	xdef	g_gtos_arcade_maker_logo_sprites
	xdef	g_jp_80075840
	xdef	g_jp_80075850
	xdef	g_jp_80075860
	xdef	g_jp_80075870
	xdef	g_jp_80075880
	xdef	g_jp_80075890
	xdef	g_jp_800758A0
	xdef	g_jp_800758B0
	xdef	g_jp_800758E0
	xdef	g_jp_80075900
	xdef	g_jp_80075910
	xdef	g_jp_80075920
	xdef	g_jp_80075930
	xdef	g_jp_80075940
	xdef	g_jp_80075950
	xdef	g_jp_80075960
	xdef	g_jp_80075970
	xdef	g_gtos_arcade_car_badge_sprites
	xdef	g_gtos_arcade_drivetrain_sprites
	xdef	k_gtos_arcade_maker_car_counts
	xdef	k_gtos_arcade_car_badge_base
	xdef	g_gtos_arcade_car_spec_table
	xdef	g_gtos_arcade_car_spec_stats_base
	xdef	g_jp_80075B8C
	xdef	g_gtos_quick_arcade_menu_draw
	xdef	g_gtos_quick_arcade_menu
	xdef	g_jp_80075BCC
	xdef	g_gtos_maker_scroll_menu_jp
	xdef	g_jp_80075C2C
	xdef	g_gtos_arcade_difficulty_menu
	xdef	g_gtos_course_movie_ids_normal_jp
	xdef	g_gtos_course_title_ptrs_normal
	xdef	g_jp_80075C7C
	xdef	g_gtos_course_unlock_flags_jp
	xdef	g_gtos_course_list_normal_jp
	xdef	g_gtos_course_movie_ids_hifi_jp
	xdef	g_gtos_course_title_ptrs_hifi
	xdef	g_jp_80075CFC
	xdef	g_gtos_course_list_hifi_jp
	xdef	g_jp_80075D30
	xdef	g_gtos_2p_maker_menu_p1
	xdef	g_gtos_2p_maker_menu_p2
	xdef	g_gtos_course_movie_vram_xy_jp
	section	.rdata
g_jp_80049248:
	db	$34,$2e,$39,$36,$30,$6b,$6d,$00
g_jp_80049250:
	db	$33,$2e,$37,$37,$36,$6b,$6d,$00
g_jp_80049258:
	db	$33,$2e,$35,$38,$30,$6b,$6d,$00
g_jp_80049260:
	db	$32,$2e,$39,$35,$30,$6b,$6d,$00
g_jp_80049268:
	db	$32,$2e,$34,$36,$36,$6b,$6d,$00
g_jp_80049270:
	db	$33,$2e,$30,$32,$35,$6b,$6d,$00
g_jp_80049278:
	db	$33,$2e,$39,$37,$39,$6b,$6d,$00
g_jp_80049280:
	db	$33,$2e,$31,$30,$30,$6b,$6d,$00
g_jp_80049288:
	db	$34,$2e,$38,$39,$34,$6b,$6d,$00
	section	.data
g_gtos_carcade_stream_busy_eu:
g_gtos_carcade_stream_busy:
	db	$00,$00,$00,$00
k_gtos_arcade_car_slot_map:
	db	$00,$03,$01,$02,$02,$00,$01,$03,$02,$03,$00,$01,$02,$03,$01,$00
	db	$00,$01,$03,$02,$01,$02,$00,$03,$00,$01,$00,$00,$00,$01,$02,$00
	db	$00,$01,$02,$00,$00,$01,$02,$00
k_gtos_carcade_maker_base_entries:
	db	$38,$40,$30,$18,$00,$28,$20,$08,$10,$48,$00,$00,$16,$00,$00,$00
	db	$00,$00,$f8,$7f,$ff,$00,$ff,$00,$ff,$00,$ff,$00,$18,$00,$00,$00
	db	$00,$00,$f8,$7f,$ff,$00,$ff,$00,$ff,$00,$ff,$00
g_gtos_arcade_maker_logo_sprites:
	db	$1f,$00,$00,$00,$00,$00,$3c,$7c,$a8,$00,$18,$00,$a8,$00,$18,$00
g_jp_80075840:
	db	$1f,$00,$00,$00,$00,$18,$3d,$7c,$88,$00,$18,$00,$88,$00,$18,$00
g_jp_80075850:
	db	$1f,$00,$00,$00,$88,$18,$3e,$7c,$78,$00,$18,$00,$78,$00,$18,$00
g_jp_80075860:
	db	$1f,$00,$00,$00,$00,$30,$3f,$7c,$a0,$00,$18,$00,$a0,$00,$18,$00
g_jp_80075870:
	db	$1f,$00,$00,$00,$00,$48,$7c,$7c,$70,$00,$18,$00,$70,$00,$18,$00
g_jp_80075880:
	db	$1f,$00,$00,$00,$00,$60,$7d,$7c,$a0,$00,$18,$00,$a0,$00,$18,$00
g_jp_80075890:
	db	$1f,$00,$00,$00,$00,$78,$7e,$7c,$e8,$00,$18,$00,$e8,$00,$18,$00
g_jp_800758A0:
	db	$1f,$00,$00,$00,$00,$90,$7f,$7c,$d8,$00,$18,$00,$d8,$00,$18,$00
g_jp_800758B0:
	db	$1f,$00,$00,$00,$70,$48,$bc,$7c,$90,$00,$18,$00,$90,$00,$18,$00
	db	$1f,$00,$00,$00,$a0,$30,$bd,$7c,$5c,$00,$18,$00,$5c,$00,$18,$00
	db	$1f,$00,$00,$00,$a0,$60,$be,$7c,$60,$00,$18,$00,$60,$00,$18,$00
g_jp_800758E0:
	db	$1f,$00,$00,$00,$00,$a8,$bf,$7c,$60,$00,$18,$00,$60,$00,$18,$00
	db	$1f,$00,$00,$00,$60,$a8,$fc,$7c,$90,$00,$18,$00,$90,$00,$18,$00
g_jp_80075900:
	db	$1f,$00,$00,$00,$a8,$00,$fd,$7c,$10,$00,$10,$00,$10,$00,$10,$00
g_jp_80075910:
	db	$1f,$00,$00,$00,$b8,$00,$fe,$7c,$10,$00,$10,$00,$10,$00,$10,$00
g_jp_80075920:
	db	$1f,$00,$00,$00,$c8,$00,$ff,$7c,$10,$00,$10,$00,$10,$00,$10,$00
g_jp_80075930:
	db	$1f,$00,$00,$00,$d8,$00,$3c,$7d,$10,$00,$10,$00,$10,$00,$10,$00
g_jp_80075940:
	db	$1f,$00,$00,$00,$e8,$00,$3d,$7d,$10,$00,$10,$00,$10,$00,$10,$00
g_jp_80075950:
	db	$1f,$00,$00,$00,$e8,$78,$3e,$7d,$10,$00,$10,$00,$10,$00,$10,$00
g_jp_80075960:
	db	$1f,$00,$00,$00,$e8,$88,$3f,$7d,$10,$00,$10,$00,$10,$00,$10,$00
g_jp_80075970:
	db	$1f,$00,$00,$00,$d8,$90,$7c,$7d,$10,$00,$10,$00,$10,$00,$10,$00
g_gtos_arcade_car_badge_sprites:
	db	$1f,$00,$00,$00,$00,$c0,$7d,$7d,$58,$00,$10,$00,$58,$00,$10,$00
	db	$1f,$00,$00,$00,$58,$c0,$7e,$7d,$28,$00,$18,$00,$28,$00,$18,$00
	db	$1f,$00,$00,$00,$80,$c0,$7f,$7d,$28,$00,$18,$00,$28,$00,$18,$00
g_gtos_arcade_drivetrain_sprites:
	db	$1f,$00,$00,$00,$a8,$c0,$bc,$7d,$30,$00,$10,$00,$30,$00,$10,$00
	db	$1f,$00,$00,$00,$00,$d0,$bd,$7d,$30,$00,$10,$00,$30,$00,$10,$00
	db	$1f,$00,$00,$00,$a8,$d0,$be,$7d,$30,$00,$10,$00,$30,$00,$10,$00
	db	$1f,$00,$00,$00,$30,$d8,$bf,$7d,$30,$00,$10,$00,$30,$00,$10,$00
k_gtos_arcade_maker_car_counts:
	db	$04,$04,$04,$04
k_gtos_arcade_car_badge_base:
	db	$04,$04,$02,$03,$03,$03,$00,$00
g_gtos_arcade_car_spec_table:
	db	$00,$32,$9b,$ff
g_gtos_arcade_car_spec_stats_base:
	db	$ff,$00,$12,$00,$18,$01,$00,$32,$9b,$9b,$cd,$00,$10,$00,$18,$01
	db	$00,$32,$9b,$ff,$ff,$00,$13,$00,$18,$01,$00,$32,$9b,$9b,$ff,$00
	db	$11,$00,$18,$01,$01,$12,$cd,$cd,$ff,$00,$16,$00,$18,$01,$01,$30
	db	$9b,$cd,$cd,$00,$14,$00,$ff,$00,$01,$20,$cd,$cd,$ff,$00,$15,$00
	db	$f5,$00,$01,$90,$69,$37,$9b,$00,$17,$00,$82,$00,$02,$30,$cd,$ff
	db	$ff,$00,$0f,$00,$18,$01,$02,$50,$9b,$9b,$9b,$00,$0e,$00,$cd,$00
	db	$02,$50,$9b,$9b,$9b,$00,$0c,$00,$cd,$00,$02,$80,$69,$37,$9b,$00
	db	$0d,$00,$96,$00,$03,$20,$cd,$ff,$ff,$00,$06,$00,$18,$01,$03,$40
	db	$9b,$9b,$9b,$00,$07,$00,$c8,$00,$03,$40,$9b,$69,$ff,$00,$05,$00
	db	$c8,$00,$03,$80,$69,$69,$9b,$00,$04,$00,$aa,$00,$04,$12,$cd,$ff
	db	$ff,$00,$00,$00,$09,$01,$04,$50,$69,$9b,$cd,$00,$01,$00,$d7,$00
	db	$04,$90,$37,$37,$cd,$00,$03,$00,$82,$00,$04,$80,$69,$69,$ff,$00
	db	$02,$00,$aa,$00,$05,$32,$cd,$ff,$cd,$00,$09,$00,$18,$01,$05,$30
	db	$9b,$ff,$ff,$00,$0a,$00,$18,$01,$05,$40,$9b,$9b,$ff,$00,$08,$00
	db	$c8,$00,$05,$80,$69,$69,$cd,$00,$0b,$00,$af,$00,$06,$10,$cd,$ff
	db	$69,$00,$18,$00,$54,$01,$06,$10,$cd,$ff,$69,$00,$19,$00,$54,$01
	db	$06,$10,$ff,$ff,$ff,$00,$18,$00,$18,$01,$06,$10,$ff,$ff,$ff,$00
	db	$18,$00,$18,$01,$07,$10,$cd,$cd,$69,$00,$1f,$00,$21,$01,$07,$10
	db	$ff,$ff,$9b,$00,$1e,$00,$4f,$01,$07,$10,$ff,$ff,$9b,$00,$1d,$00
	db	$4f,$01,$07,$10,$ff,$ff,$ff,$00,$1d,$00,$18,$01,$09,$10,$ff,$ff
	db	$cd,$00,$1c,$00,$df,$00,$09,$10,$ff,$ff,$cd,$00,$1b,$00,$c8,$01
	db	$09,$10,$ff,$ff,$cd,$00,$1a,$00,$90,$01,$09,$10,$ff,$ff,$ff,$00
	db	$1b,$00,$c7,$01,$0b,$10,$ff,$ff,$9b,$00,$20,$00,$63,$01,$0b,$10
	db	$ff,$ff,$cd,$00,$21,$00,$59,$01,$0b,$10,$ff,$ff,$cd,$00,$22,$00
	db	$54,$01,$0b,$10,$ff,$ff,$ff,$00,$22,$00,$18,$01
g_jp_80075B8C:
	db	$00,$00,$00,$00
	dw	g_jp_800769C8
	db	$00,$00,$00,$00
	dw	g_jp_800769D4
	db	$00,$00,$00,$00
	dw	k_gtos_str_2p_battle_jp
	db	$00,$00,$00,$00
	dw	g_jp_800777FC
	db	$00,$00,$00,$00
	dw	k_gtmain_mc_load_game_label
	db	$00,$00,$00,$00
	dw	k_gtmain_mc_save_game_label
g_gtos_quick_arcade_menu_draw:
g_gtos_quick_arcade_menu:
	db	$06,$00,$06,$04
	dw	g_jp_80075B8C
	db	$00,$16,$04,$01,$00,$00,$00,$00
g_jp_80075BCC:
	db	$02,$00,$00,$00
	dw	g_gtos_arcade_maker_logo_sprites
	db	$02,$00,$00,$00
	dw	g_jp_80075840
	db	$02,$00,$00,$00
	dw	g_jp_80075850
	db	$02,$00,$00,$00
	dw	g_jp_80075860
	db	$02,$00,$00,$00
	dw	g_jp_80075870
	db	$02,$00,$00,$00
	dw	g_jp_80075880
	db	$02,$00,$00,$00
	dw	g_jp_80075890
	db	$02,$00,$00,$00
	dw	g_jp_800758A0
	db	$02,$00,$00,$00
	dw	g_jp_800758B0
	db	$02,$00,$00,$00
	dw	g_jp_800758E0
g_gtos_maker_scroll_menu_jp:
	db	$0a,$00,$06,$7f
	dw	g_jp_80075BCC
	db	$00,$16,$02,$00,$00,$00,$00,$00
g_jp_80075C2C:
	db	$02,$00,$00,$00
	dw	g_gtos_arcade_mode_banner_sprs
	db	$02,$00,$00,$00
	dw	g_gtos_arcade_mode_banner_sprs+16
	db	$02,$00,$00,$00
	dw	g_gtos_arcade_mode_banner_sprs+32
g_gtos_arcade_difficulty_menu:
	db	$03,$00,$03,$08
	dw	g_jp_80075C2C
	db	$00,$19,$08,$00,$00,$00,$00,$00
g_gtos_course_movie_ids_normal_jp:
	db	$00,$01,$02,$03,$04,$05,$06,$07
g_gtos_course_title_ptrs_normal:
	dw	g_jp_80049280
	dw	g_jp_80049278
	dw	g_jp_80049270
	dw	g_jp_80049268
	dw	g_jp_80049260
	dw	g_jp_80049258
	dw	g_jp_80049250
	dw	g_jp_80049248
g_jp_80075C7C:
	db	$02,$00,$00,$00
	dw	g_jp_80075900
	dw	g_jp_80077924
	db	$02,$00,$00,$00
	dw	g_jp_80075910
	dw	g_jp_80077940
	db	$02,$00,$00,$00
	dw	g_jp_80075920
	dw	g_jp_80077878
	db	$02,$00,$00,$00
	dw	g_jp_80075930
	dw	g_jp_800778E4
g_gtos_course_unlock_flags_jp:
	db	$02,$00,$00,$00
	dw	g_jp_80075940
	dw	g_jp_800778A8
	db	$02,$00,$00,$00
	dw	g_jp_80075950
	dw	g_jp_80077934
	db	$02,$00,$00,$00
	dw	g_jp_80075960
	dw	g_jp_800778CC
	db	$02,$00,$00,$00
	dw	g_jp_80075970
	dw	g_jp_80077868
g_gtos_course_list_normal_jp:
	db	$08,$00,$00,$01,$10,$00,$00,$00
	dw	g_jp_80075C7C
	db	$00,$00,$00,$00
g_gtos_course_movie_ids_hifi_jp:
	db	$03,$06,$08,$00
g_gtos_course_title_ptrs_hifi:
	dw	g_jp_80049268
	dw	g_jp_80049250
	dw	g_jp_80049288
g_jp_80075CFC:
	db	$02,$00,$00,$00
	dw	g_jp_80075900
	dw	g_jp_800778E4
	db	$02,$00,$00,$00
	dw	g_jp_80075910
	dw	g_jp_800778CC
	db	$02,$00,$00,$00
	dw	g_jp_80075920
	dw	g_jp_800778B4
g_gtos_course_list_hifi_jp:
	db	$03,$00,$00,$01,$10,$00,$00,$00
	dw	g_jp_80075CFC
	db	$00,$00,$00,$00
g_jp_80075D30:
	db	$03,$60,$00,$00
	dw	g_gtos_arcade_maker_logo_sprites
	db	$03,$60,$00,$00
	dw	g_jp_80075840
	db	$03,$60,$00,$00
	dw	g_jp_80075850
	db	$03,$60,$00,$00
	dw	g_jp_80075860
	db	$03,$60,$00,$00
	dw	g_jp_80075870
	db	$03,$60,$00,$00
	dw	g_jp_80075880
	db	$03,$60,$00,$00
	dw	g_jp_80075890
	db	$03,$60,$00,$00
	dw	g_jp_800758A0
	db	$03,$60,$00,$00
	dw	g_jp_800758B0
	db	$03,$60,$00,$00
	dw	g_jp_800758E0
g_gtos_2p_maker_menu_p1:
	db	$0a,$00,$03,$7f
	dw	g_jp_80075D30
	db	$00,$12,$01,$00,$00,$00,$00,$00
g_gtos_2p_maker_menu_p2:
	db	$0a,$00,$03,$7f
	dw	g_jp_80075D30
	db	$00,$12,$01,$00,$00,$00,$00,$00
g_gtos_course_movie_vram_xy_jp:
	db	$c0,$01,$00,$00,$c0,$01,$80,$00
