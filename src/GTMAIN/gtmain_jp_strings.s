; Japanese menu captions in link order: custom glyph text, race results, setup and memory card.
	opt	c+
	section	.data
	xdef	g_gtmain_license_award_screen
	xref	license_acquired_update
	xref	license_acquired_draw
	xref	license_acquired_init
	xref	menu_screen_noop
g_gtmain_license_award_screen:
	dw	$200,k_gtmain_str_congratulation,license_acquired_update,license_acquired_draw
	dw	license_acquired_init,menu_screen_noop,18
	xdef	g_gtmain_license_name_entry_screen
g_gtmain_license_name_entry_screen:
	dw	$200
	dw	g_jp_str_80092890
	xref	license_name_entry_update
	dw	license_name_entry_update
	xref	license_name_entry_draw
	dw	license_name_entry_draw
	xref	license_name_entry_init
	dw	license_name_entry_init
	xref	menu_screen_noop
	dw	menu_screen_noop
	dw	$12
	xdef	g_gtmain_license_records_screen
g_gtmain_license_records_screen:
	dw	$200
	dw	k_gtmain_str_records
	xref	license_records_update
	dw	license_records_update
	xref	license_records_draw
	dw	license_records_draw
	xref	license_records_init
	dw	license_records_init
	xref	menu_screen_noop
	dw	menu_screen_noop
	dw	$e
	dw	0

; Tuning descriptions in the menu font encoding.
	xdef	k_gtmain_jp_qualify_entry_title
k_gtmain_jp_qualify_entry_title:
	db	$0d,$3c,$21,$38,$03,$02,$38,$19,$21,0,0,0
	xdef	k_gtmain_jp_race_grid_title
k_gtmain_jp_race_grid_title:
	db	$19,$1b,$03,$20,$0a,$3c,$13,$02,$13,$38,$1e,$22,0,0,0,0
	xdef	k_gtmain_jp_qualify_pit_title
k_gtmain_jp_qualify_pit_title:
	db	$12,$0f,$38,$2a,$08,$0b,$04,$2a,$38,$03,$1a,$1e,$17,$36,$3c,0
	xdef	k_gtmain_jp_race_pit_title
k_gtmain_jp_race_pit_title:
	db	$3a,$03,$19,$04,$2a,$38,$03,$1a,$1e,$17,$36,$3c,0,0,0,0
	xdef	k_gtmain_jp_machine_setting_title
k_gtmain_jp_machine_setting_title:
	db	$1a,$1e,$20,$0a,$3c,$13,0,0
	xdef	k_gtmain_jp_tune_setup_title
k_gtmain_jp_tune_setup_title:
	db	$27,$03,$1f,$4b,$49,0,0,0
	xdef	k_gtmain_jp_change_parts_title
k_gtmain_jp_change_parts_title:
	db	$27,$03,$1f,$46,$3f,0,0,0
	xdef	k_gtmain_jp_tune_spring_rate_title
k_gtmain_jp_tune_spring_rate_title:
	db	$15,$19,$2d,$3c,$17,$36,$3c,$04,$26,$25,$3a,$03,$21,0,0,0
	xdef	k_gtmain_jp_tune_ride_height_title
k_gtmain_jp_tune_ride_height_title:
	db	$15,$19,$2d,$3c,$17,$36,$3c,$04,$48,$47,$4b,$49,0,0,0,0
	xdef	k_gtmain_jp_tune_damper_title
k_gtmain_jp_tune_damper_title:
	db	$15,$19,$2d,$3c,$17,$36,$3c,$04,$1c,$3c,$27,$03,0,0,0,0
	xdef	k_gtmain_jp_tune_camber_title
k_gtmain_jp_tune_camber_title:
	db	$15,$19,$2d,$3c,$17,$36,$3c,$04,$10,$33,$3c,$26,$03,0,0,0
	xdef	g_tune_desc_80076480
g_tune_desc_80076480:
	xdef	g_tune_txt_80076480
g_tune_txt_80076480:
	db	$15,$19,$2d,$3c,$17,$36,$3c,$04,$19,$1b,$28,$37,$0b,$16,$03,0
	xdef	g_tune_desc_80076490
g_tune_desc_80076490:
	xdef	g_tune_txt_80076490
g_tune_txt_80076490:
	db	$15,$19,$2d,$3c,$17,$36,$3c,$04,$2b,$3a,$03,$10,0,0,0,0
	xdef	k_gtmain_jp_tune_gear_ratio_title
k_gtmain_jp_tune_gear_ratio_title:
	db	$0d,$3c,$18,$3c,$04,$3e,$4a,$11,$09,$4e,0,0
	xdef	g_gtmain_us_memcard_prompt_mismatch
g_gtmain_us_memcard_prompt_mismatch:
	db	$0d,$3c,$18,$3c,$04,$1b,$03,$2f,$2b,$03,$19,$21,$3d,0,0,0
	xdef	k_gtmain_jp_tune_downforce_title
k_gtmain_jp_tune_downforce_title:
	db	$43,$50,$1a,$1e,$20,$0a,$3c,$13,$04,$1c,$0c,$3c,$2a,$0e,$03,$19
	db	0,0,0,0
	xdef	g_tune_desc_800764D0
g_tune_desc_800764D0:
	xdef	g_tune_txt_800764D0
g_tune_txt_800764D0:
	db	$15,$19,$2d,$3c,$17,$36,$3c,$04,$1b,$0b,$34,0
	xdef	g_tune_desc_800764DC
g_tune_desc_800764DC:
	xdef	g_tune_txt_800764DC
g_tune_txt_800764DC:
	db	$15,$19,$2d,$3c,$17,$36,$3c,$04,$2b,$3a,$03,$10,$10,$1e,$21,0
	xdef	g_tune_desc_800764EC
g_tune_desc_800764EC:
	xdef	g_tune_txt_800764EC
g_tune_txt_800764EC:
	db	$15,$19,$2d,$3c,$17,$36,$3c,$04,$15,$19,$10,$1e,$21,0,0,0
	xdef	g_tune_desc_800764FC
g_tune_desc_800764FC:
	xdef	g_tune_txt_800764FC
g_tune_txt_800764FC:
	db	$0d,$3c,$18,$3c,$04,$14,$3c,$29,$35,$03,$1b,$03,0,0,0,0
	xdef	g_tune_desc_8007650C
g_tune_desc_8007650C:
	xdef	g_tune_txt_8007650C
g_tune_txt_8007650C:
	db	$0d,$3c,$18,$3c,$04,$1b,$03,$28,$3c,$10,$1e,$21,0,0,0,0
	xdef	g_tune_desc_8007651C
g_tune_desc_8007651C:
	xdef	g_tune_txt_8007651C
g_tune_txt_8007651C:
	db	$0d,$3c,$18,$3c,$04,$06,$05,$1d,$35,$03,$24,$3c,$13,0,0,0
	xdef	g_tune_desc_8007652C
g_tune_desc_8007652C:
	xdef	g_tune_txt_8007652C
g_tune_txt_8007652C:
	db	$42,$4c,$44,$04,$11,$09,$10,$1e,$21,0,0,0
	xdef	g_tune_desc_80076538
g_tune_desc_80076538:
	xdef	g_tune_txt_80076538
g_tune_txt_80076538:
	db	$42,$4c,$44,$04,$2a,$37,$0b,$2e,$0b,$03,$39,0
	xdef	g_tune_desc_80076544
g_tune_desc_80076544:
	xdef	g_tune_txt_80076544
g_tune_txt_80076544:
	db	$42,$4c,$44,$04,$12,$37,$1e,$1d,0,0,0,0
	xdef	g_tune_desc_80076550
g_tune_desc_80076550:
	xdef	g_tune_txt_80076550
g_tune_txt_80076550:
	db	$42,$4c,$44,$04,$2c,$3b,$2d,$37,$17,$33,$2a,$21,0,0,0,0
	xdef	g_tune_desc_80076560
g_tune_desc_80076560:
	xdef	g_tune_txt_80076560
g_tune_txt_80076560:
	db	$41,$02,$4d,$40,$44,$04,$31,$2a,$37,$03,$02,$0d,$09,$12,$38,$03
	db	$23,0,0,0
	xdef	g_tune_desc_80076574
g_tune_desc_80076574:
	xdef	g_tune_txt_80076574
g_tune_txt_80076574:
	db	$41,$40,$02,$4d,$40,$44,$04,$0b,$3c,$1b,$03,$12,$03,$37,$03,0
	xdef	k_gtmain_mc_delete_setting_title
k_gtmain_mc_delete_setting_title:
	db	$51,$38,$03,$21,$04,$1a,$1e,$20,$0a,$3c,$13,0
	xdef	k_gtmain_mc_save_setting_title
k_gtmain_mc_save_setting_title:
	db	$1a,$03,$2b,$04,$1a,$1e,$20,$0a,$3c,$13,0,0
	xdef	k_gtmain_mc_load_setting_title
k_gtmain_mc_load_setting_title:
	db	$3b,$03,$22,$04,$1a,$1e,$20,$0a,$3c,$13,0,0
	xdef	k_gtmain_jp_help_setting_return
k_gtmain_jp_help_setting_return:
	db	$2d,$32,$34,$1a,$54,$25,$73,$90,0,0,0,0
	xdef	g_tune_desc_800765B4
g_tune_desc_800765B4:
	xdef	g_tune_txt_800765B4
g_tune_txt_800765B4:
	db	$35,$40,$1e,$50,$36,$14,$3d,$0a,$33,0,0,0
	xdef	k_gtmain_jp_help_pit_setting
k_gtmain_jp_help_pit_setting:
	db	$2d,$32,$34,$1a,$54,$25,0,0
	xdef	k_gtmain_jp_help_change_parts
k_gtmain_jp_help_change_parts:
	db	$3d,$0a,$33,$8a,$69,0,0,0
	xdef	k_gtmain_jp_help_setup
k_gtmain_jp_help_setup:
	db	$47,$29,$54,$82,$79,0,0,0
	xdef	k_gtmain_jp_help_test_run
k_gtmain_jp_help_test_run:
	db	$40,$4f,$0a,$7c,$6a,0,0,0
	xdef	k_gtmain_jp_help_start_qualify
k_gtmain_jp_help_start_qualify:
	db	$24,$1f,$4f,$40,$18,$1b,0,0
	xdef	g_jp_str_80092448
g_jp_str_80092448:
	db	$51,$0a,$2b,0
	xdef	k_gtmain_jp_help_save_setting
k_gtmain_jp_help_save_setting:
	db	$2d,$32,$34,$1a,$54,$25,$35,$0a,$2f,$14,$8b,$7e,0,0,0,0
	xdef	k_gtmain_jp_help_load_setting
k_gtmain_jp_help_load_setting:
	db	$2d,$32,$34,$1a,$54,$25,$35,$0a,$2f,$14,$86,$16,$6d,$16,0,0
	xdef	k_gtmain_jp_help_skip_qualify
k_gtmain_jp_help_skip_qualify:
	db	$24,$1f,$4f,$40,$18,$1b,$73,$90,0,0,0,0
	xdef	k_gtmain_jp_help_exit_race
k_gtmain_jp_help_exit_race:
	db	$51,$0a,$2b,$73,$90,0,0,0
	xdef	k_gtmain_jp_help_entry_list
k_gtmain_jp_help_entry_list:
	db	$1d,$54,$36,$4f,$0a,$5a,$87,0
	xdef	k_gtmain_jp_help_check_grid
k_gtmain_jp_help_check_grid:
	db	$2b,$2f,$0a,$34,$1a,$54,$25,$09,$25,$4f,$32,$37,$14,$5a,$87,0
	xdef	k_gtmain_jp_hint_switch_to_parts
k_gtmain_jp_hint_switch_to_parts:
	db	$64,$71,$14,$3d,$0a,$33,$14,$5a,$87,0,0,0
	xdef	k_gtmain_jp_hint_switch_to_setup
k_gtmain_jp_hint_switch_to_setup:
	db	$64,$71,$14,$82,$79,$81,$14,$5a,$87,0,0,0
k_gtmain_jp_hint_parts_swap_unused:
	db	$0c,$0b,$3d,$0a,$33,$14,$8a,$69,0,0,0,0
	xdef	k_gtmain_jp_help_spring_rate
k_gtmain_jp_help_spring_rate:
	db	$64,$71,$14,$3c,$3a,$51,$0a,$36,0,0,0,0
	xdef	k_gtmain_jp_help_ride_height
k_gtmain_jp_help_ride_height:
	db	$64,$71,$14,$72,$6b,0,0,0
	xdef	k_gtmain_jp_help_damper
k_gtmain_jp_help_damper:
	db	$64,$71,$14,$30,$54,$3d,$0a,0
	xdef	k_gtmain_jp_help_stabilizer
k_gtmain_jp_help_stabilizer:
	db	$64,$71,$14,$2b,$2f,$3e,$4e,$1b,$28,$0a,0,0
	xdef	k_gtmain_jp_help_camber
k_gtmain_jp_help_camber:
	db	$64,$71,$14,$22,$4a,$54,$3c,$0a,0,0,0,0
	xdef	k_gtmain_jp_help_brake_balance
k_gtmain_jp_help_brake_balance:
	db	$64,$71,$14,$41,$51,$0a,$22,$3c,$4e,$54,$2b,0
	xdef	k_gtmain_jp_help_turbo_boost
k_gtmain_jp_help_turbo_boost:
	db	$64,$71,$14,$2f,$0a,$45,$41,$0a,$2b,$36,$55,0
	xdef	k_gtmain_jp_help_gear_ratio
k_gtmain_jp_help_gear_ratio:
	db	$64,$71,$14,$59,$7d,$23,$19,$89,0,0,0,0
k_gtmain_jp_help_drivetrain_unused_a:
	db	$64,$71,$14,$40,$18,$1b,$38,$50,$23,$19,0,0
k_gtmain_jp_help_drivetrain_unused_b:
	db	$64,$71,$14,$61,$5c,$83,$68,0
	xdef	k_gtmain_jp_help_downforce
k_gtmain_jp_help_downforce:
	db	$64,$71,$14,$61,$92,$84,$78,0
	xdef	g_tune_desc_800766D0
g_tune_desc_800766D0:
	xdef	g_tune_txt_800766D0
g_tune_txt_800766D0:
	db	$64,$71,$14,$2f,$1b,$4b,0,0
	xdef	g_tune_txt_800766D8
g_tune_txt_800766D8:
	db	$64,$71,$14,$41,$51,$0a,$22,0
	xdef	g_tune_txt_800766E0
g_tune_txt_800766E0:
	db	$64,$71,$14,$41,$51,$0a,$22,0
	xdef	g_tune_desc_800766E8
g_tune_desc_800766E8:
	xdef	g_tune_txt_800766E8
g_tune_txt_800766E8:
	db	$64,$71,$14,$27,$2b,$22,$32,$36,0,0,0,0
	xdef	g_tune_txt_800766F4
g_tune_txt_800766F4:
	db	$64,$71,$14,$2b,$2f,$3e,$4e,$1b,$28,$0a,0,0
	xdef	g_tune_desc_80076700
g_tune_desc_80076700:
	xdef	g_tune_txt_80076700
g_tune_txt_80076700:
	db	$64,$71,$14,$26,$54,$3f,$4c,$0a,$2f,$0a,0,0
	xdef	g_tune_desc_8007670C
g_tune_desc_8007670C:
	xdef	g_tune_txt_8007670C
g_tune_txt_8007670C:
	db	$64,$71,$14,$2f,$0a,$3e,$54,$22,$32,$36,0,0
	xdef	g_tune_desc_80076718
g_tune_desc_80076718:
	xdef	g_tune_txt_80076718
g_tune_txt_80076718:
	db	$64,$71,$14,$07,$05,$31,$4c,$0a,$39,$54,$25,0
	xdef	g_tune_desc_80076724
g_tune_desc_80076724:
	xdef	g_tune_txt_80076724
g_tune_txt_80076724:
	db	$64,$71,$14,$23,$19,$22,$32,$36,0,0,0,0
	xdef	g_tune_desc_80076730
g_tune_desc_80076730:
	xdef	g_tune_txt_80076730
g_tune_txt_80076730:
	db	$64,$71,$14,$40,$4e,$1b,$44,$1b,$0a,$50,0,0
	xdef	g_tune_desc_8007673C
g_tune_desc_8007673C:
	xdef	g_tune_txt_8007673C
g_tune_txt_8007673C:
	db	$64,$71,$14,$24,$4e,$32,$31,0
	xdef	g_tune_desc_80076744
g_tune_desc_80076744:
	xdef	g_tune_txt_80076744
g_tune_txt_80076744:
	db	$64,$71,$14,$42,$52,$43,$4e,$29,$4a,$40,$36,0
	xdef	g_tune_desc_80076750
g_tune_desc_80076750:
	xdef	g_tune_txt_80076750
g_tune_txt_80076750:
	db	$64,$71,$14,$47,$40,$4e,$0a,$13,$1d,$19,$24,$4f,$0a,$38,$0a,0
	xdef	g_tune_desc_80076760
g_tune_desc_80076760:
	xdef	g_tune_txt_80076760
g_tune_txt_80076760:
	db	$64,$71,$14,$1b,$54,$2f,$0a,$24,$0a,$4e,$0a,0
	xdef	k_gtmain_jp_desc_spring_rate
k_gtmain_jp_desc_spring_rate:
	db	$7b,$66,$14,$3c,$3a,$51,$0a,$36,$17,$85,$8f,$0f,$11,$82,$79,$0f
	db	$15,$10,0,0
	xdef	k_gtmain_jp_desc_ride_height
k_gtmain_jp_desc_ride_height:
	db	$7b,$66,$14,$72,$6b,$17,$85,$8f,$0f,$11,$82,$79,$0f,$15,$10,0
	xdef	k_gtmain_jp_desc_damper
k_gtmain_jp_desc_damper:
	db	$29,$4d,$32,$24,$19,$41,$2e,$0a,$3c,$0a,$14,$63,$76,$92,$82,$79
	db	0,0,0,0
	xdef	k_gtmain_jp_desc_camber
k_gtmain_jp_desc_camber:
	db	$3a,$21,$34,$1a,$41,$22,$4a,$54,$3c,$0a,$5b,$14,$82,$79,0,0
	xdef	k_gtmain_jp_desc_stabilizer
k_gtmain_jp_desc_stabilizer:
	db	$7b,$66,$85,$8f,$0f,$11,$52,$0a,$50,$6c,$78,$17,$82,$79,$0f,$15
	db	$10,0,0,0
	xdef	k_gtmain_jp_desc_brake_balance
k_gtmain_jp_desc_brake_balance:
	db	$41,$51,$0a,$22,$14,$7b,$66,$3c,$4e,$54,$2b,$17,$82,$79,$0f,$15
	db	$10,0,0,0
	xdef	k_gtmain_jp_desc_turbo_boost
k_gtmain_jp_desc_turbo_boost:
	db	$70,$80,$41,$0a,$2b,$36,$55,$02,$3d,$53,$0a,$17,$82,$79,$0f,$15
	db	$10,0,0,0
	xdef	k_gtmain_jp_desc_gear_ratio
k_gtmain_jp_desc_gear_ratio:
	db	$23,$19,$51,$29,$1f,$17,$82,$79,$0f,$15,$10,0
k_gtmain_jp_desc_drivetrain_unused:
	db	$40,$18,$1b,$38,$50,$23,$19,$14,$82,$79,0,0
	xdef	k_gtmain_jp_desc_downforce
k_gtmain_jp_desc_downforce:
	db	$7b,$66,$14,$30,$1c,$54,$40,$1e,$0a,$2b,$17,$82,$79,$0f,$15,$10
	db	0,0,0,0
	xdef	g_tune_desc_8007681C
g_tune_desc_8007681C:
	xdef	g_tune_txt_8007681C
g_tune_txt_8007681C:
	db	$2b,$46,$0a,$33,$7c,$6a,$8e,$2f,$1b,$4b,0,0
	xdef	g_tune_desc_80076828
g_tune_desc_80076828:
	xdef	g_tune_txt_80076828
g_tune_txt_80076828:
	db	$51,$0a,$2b,$8e,$2f,$1b,$4b,0
k_gtmain_jp_desc_tire_unused_a:
	db	$2b,$42,$4f,$54,$36,$51,$0a,$2b,$8e,$2e,$40,$36,$2d,$32,$36,0
k_gtmain_jp_desc_tire_unused_b:
	db	$7f,$5e,$51,$0a,$2b,$8e,$3b,$0a,$37,$2d,$32,$36,0,0,0,0
k_gtmain_jp_desc_susp_unused_a:
	db	$19,$54,$30,$0a,$2d,$32,$34,$1a,$54,$25,0,0
k_gtmain_jp_desc_susp_unused_b:
	db	$1f,$0a,$3c,$0a,$2d,$32,$34,$1a,$54,$25,0,0
	xdef	g_tune_desc_80076868
g_tune_desc_80076868:
	xdef	g_tune_txt_80076868
g_tune_txt_80076868:
	db	$20,$0a,$45,$54,$48,$2f,$4f,$32,$24,$3d,$32,$37,0,0,0,0
	xdef	g_tune_desc_80076878
g_tune_desc_80076878:
	xdef	g_tune_txt_80076878
g_tune_txt_80076878:
	db	$7b,$66,$14,$41,$51,$0a,$22,$3c,$4e,$54,$2b,$17,$82,$79,0,0
	xdef	g_tune_desc_80076888
g_tune_desc_80076888:
	xdef	g_tune_txt_80076888
g_tune_txt_80076888:
	db	$2b,$36,$4f,$0a,$36,$2b,$43,$32,$24,0,0,0
	xdef	g_tune_desc_80076894
g_tune_desc_80076894:
	xdef	g_tune_txt_80076894
g_tune_txt_80076894:
	db	$27,$0a,$22,$32,$36,$2b,$43,$32,$24,0,0,0
	xdef	g_tune_txt_800768A0
g_tune_txt_800768A0:
	db	$40,$50,$20,$2b,$2f,$47,$1b,$2c,$09,$27,$0a,$3e,$2b,0,0,0
	xdef	g_tune_desc_800768B0
g_tune_desc_800768B0:
	xdef	g_tune_txt_800768B0
g_tune_txt_800768B0:
	db	$6e,$56,$14,$52,$0a,$50,$17,$77,$65,$0f,$15,$10,0,0,0,0
	xdef	g_tune_desc_800768C0
g_tune_desc_800768C0:
	xdef	g_tune_txt_800768C0
g_tune_txt_800768C0:
	db	$2b,$46,$0a,$33,$26,$54,$3f,$4c,$0a,$2f,$0a,0
	xdef	g_tune_desc_800768CC
g_tune_desc_800768CC:
	xdef	g_tune_txt_800768CC
g_tune_txt_800768CC:
	db	$4e,$1b,$36,$31,$4c,$0a,$54,0
	xdef	g_tune_desc_800768D4
g_tune_desc_800768D4:
	xdef	g_tune_txt_800768D4
g_tune_txt_800768D4:
	db	$51,$0a,$2b,$8e,$3c,$4e,$54,$2b,$31,$4c,$0a,$54,0,0,0,0
	xdef	g_tune_desc_800768E4
g_tune_desc_800768E4:
	xdef	g_tune_txt_800768E4
g_tune_txt_800768E4:
	db	$03,$01,$04,$03,$03,$8e,$80,$3d,$53,$0a,$31,$4c,$0a,$54,0,0
	xdef	g_tune_desc_800768F4
g_tune_desc_800768F4:
	xdef	g_tune_txt_800768F4
g_tune_txt_800768F4:
	db	$70,$6b,$7d,$8e,$06,$05,$08,$3d,$53,$0a,$31,$4c,$0a,$54,0,0
k_gtmain_jp_desc_part_unused:
	db	$2b,$46,$0a,$33,$7c,$6a,$8e,$4e,$1b,$36,$31,$4c,$0a,$54,0,0
	xdef	g_tune_desc_80076914
g_tune_desc_80076914:
	xdef	g_tune_txt_80076914
g_tune_txt_80076914:
	db	$51,$0a,$2b,$8e,$4e,$1b,$36,$31,$4c,$0a,$54,0
	xdef	g_tune_desc_80076920
g_tune_desc_80076920:
	xdef	g_tune_txt_80076920
g_tune_txt_80076920:
	db	$51,$0a,$2b,$8e,$3b,$0a,$37,$31,$4c,$0a,$54,0
	xdef	g_tune_desc_8007692C
g_tune_desc_8007692C:
	xdef	g_tune_txt_8007692C
g_tune_txt_8007692C:
	db	$24,$52,$2b,$51,$29,$1f,0,0
	xdef	g_tune_desc_80076934
g_tune_desc_80076934:
	xdef	g_tune_txt_80076934
g_tune_txt_80076934:
	db	$2b,$0a,$3d,$0a,$24,$52,$2b,$51,$29,$1f,0,0
	xdef	g_tune_txt_80076940
g_tune_txt_80076940:
	db	$40,$50,$20,$2b,$2f,$47,$1b,$2c,$09,$27,$0a,$3e,$2b,0,0,0
	xdef	g_tune_desc_80076950
g_tune_desc_80076950:
	xdef	g_tune_txt_80076950
g_tune_txt_80076950:
	db	$1d,$54,$2a,$54,$51,$2b,$46,$54,$2b,$67,$75,0
	xdef	g_tune_desc_8007695C
g_tune_desc_8007695C:
	xdef	g_tune_txt_8007695C
g_tune_txt_8007695C:
	db	"`W$N21",0,0
	xdef	g_tune_desc_80076964
g_tune_desc_80076964:
	xdef	g_tune_txt_80076964
g_tune_txt_80076964:
	db	$33,$1b,$54,$42,$51,$0a,$36,$60,$57,$24,$4e,$32,$31,0,0,0
	xdef	g_tune_desc_80076974
g_tune_desc_80076974:
	xdef	g_tune_txt_80076974
g_tune_txt_80076974:
	db	$36,$4f,$42,$50,$42,$51,$0a,$36,$60,$57,$24,$4e,$32,$31,0,0
	xdef	g_tune_desc_80076984
g_tune_desc_80076984:
	xdef	g_tune_txt_80076984
g_tune_txt_80076984:
	db	$20,$0a,$45,$54,$7a,$14,$42,$52,$43,$4e,$29,$4a,$40,$36,0,0
	xdef	g_tune_desc_80076994
g_tune_desc_80076994:
	xdef	g_tune_txt_80076994
g_tune_txt_80076994:
	db	$2b,$46,$0a,$33,$47,$40,$4e,$0a,0,0,0,0
	xdef	g_tune_desc_800769A0
g_tune_desc_800769A0:
	xdef	g_tune_txt_800769A0
g_tune_txt_800769A0:
	db	$5f,$5d,$8e,$47,$40,$4e,$0a,0
	xdef	g_tune_desc_800769A8
g_tune_desc_800769A8:
	xdef	g_tune_txt_800769A8
g_tune_txt_800769A8:
	db	$51,$0a,$2b,$8e,$2b,$36,$51,$0a,$36,$47,$40,$4e,$0a,0,0,0
	xdef	g_tune_desc_800769B8
g_tune_desc_800769B8:
	xdef	g_tune_txt_800769B8
g_tune_txt_800769B8:
	db	$80,$8d,$91,$1b,$54,$2f,$0a,$24,$0a,$4e,$0a,0
	xdef	k_gtmain_ui_end_label
k_gtmain_ui_end_label:
	db	"END",0

; Race types and results.
	xdef	k_gtmain_str_single_race
k_gtmain_str_single_race:
	db	"Single Race",0
	xdef	k_gtmain_str_time_attack
k_gtmain_str_time_attack:
	db	"Time Attack",0
	xdef	k_gtmain_str_2p_versus
k_gtmain_str_2p_versus:
	db	"2 Player Battle",0
	xdef	k_gtmain_str_time_trial
k_gtmain_str_time_trial:
	db	"Time Trial",0,0
	xdef	k_gtmain_str_arcade_hifi
k_gtmain_str_arcade_hifi:
	db	"Arcade HiFi",0
	xdef	k_gtmain_str_gt_hifi
k_gtmain_str_gt_hifi:
	db	"GT HiFi",0
	xdef	g_jp_str_80092870
	xdef	k_gtmain_str_result
k_gtmain_str_result:
g_jp_str_80092870:
	db	"Result",0,0
	xdef	g_jp_str_80092878
g_jp_str_80092878:
	db	"You Get The New Record!",0
	xdef	g_jp_str_80092890
g_jp_str_80092890:
	db	"Enter Your Name.",0,0,0,0
	xdef	g_gtmain_str_total_time
g_gtmain_str_total_time:
	xdef	g_jp_str_800928A4
g_jp_str_800928A4:
	db	"Total Time",0,0
	xdef	g_jp_str_800928B0
g_jp_str_800928B0:
	db	"Lap Time",0,0,0,0
	xdef	k_gtmain_str_lap
k_gtmain_str_lap:
	db	"Lap",0
k_gtmain_str_cancel:
	db	"Cancel",0,0
k_gtmain_str_save_new_record:
	db	"Save  New Record?",0,0,0
	xdef	k_gtmain_str_new_record
k_gtmain_str_new_record:
	db	"New Record!",0
	xdef	g_jp_str_800928E8
g_jp_str_800928E8:
	db	"Player 1 WIN!",0,0,0
	xdef	g_jp_str_800928F8
g_jp_str_800928F8:
	db	"Player 2 WIN!",0,0,0
	xdef	g_jp_str_80092908
g_jp_str_80092908:
	db	"Draw",0,0,0,0
	xdef	g_jp_str_80092910
g_jp_str_80092910:
	db	"Get The Bonus Item!",0
	xdef	g_jp_str_80092924
g_jp_str_80092924:
	db	"Check Your Goodies.",0
	xdef	g_jp_str_80092938
	xdef	k_gtmain_str_start
k_gtmain_str_start:
g_jp_str_80092938:
	db	"Start",0,0,0
	xdef	k_gtmain_str_try_again
k_gtmain_str_try_again:
	db	"Try Again",0,0,0
k_gtmain_str_change_machine:
	db	"Change Machine",0,0
k_gtmain_str_change_course:
	db	"Change Course",0,0,0
	xdef	k_gtmain_str_records
k_gtmain_str_records:
	db	"Records",0
	xdef	k_gtmain_str_records_ellipsis
k_gtmain_str_records_ellipsis:
	db	"Records ...",0
	xdef	k_gtmain_str_menu_replay
k_gtmain_str_menu_replay:
	db	"Replay",0,0
	xdef	k_gtmain_str_save_replay
k_gtmain_str_save_replay:
	db	"Save Replay ...",0
	xdef	k_gtmain_str_load_ghost_replay
k_gtmain_str_load_ghost_replay:
	db	"Load Ghost Replay ...",0,0,0
	xdef	g_rpl_lbl_4
	xdef	k_gtmain_str_menu_exit
k_gtmain_str_menu_exit:
g_rpl_lbl_4:
	db	"Exit",0,0,0,0
	xdef	k_gtmain_str_check_grid
k_gtmain_str_check_grid:
	db	"Check Grid ...",0,0
k_gtmain_str_grid:
	db	"Grid",0,0,0,0
k_gtmain_str_machine:
	db	"Machine",0
	xdef	g_gtmain_str_no_entry
g_gtmain_str_no_entry:
	db	"- No Entry -",0,0,0,0
	xdef	k_gtmain_str_menu_continue
k_gtmain_str_menu_continue:
	db	"Continue",0,0,0,0
	xdef	g_jp_str_800929F4
g_jp_str_800929F4:
	db	"GET THE GOLD PRIZE!",0
	xdef	g_jp_str_80092A08
g_jp_str_80092A08:
	db	"GET THE SILVER PRIZE!",0,0,0
	xdef	g_jp_str_80092A20
g_jp_str_80092A20:
	db	"GET THE BRONZE PRIZE!",0,0,0
	xdef	g_jp_str_80092A38
g_jp_str_80092A38:
	db	"FAILED",0,0
	xdef	g_jp_str_80092A40
g_jp_str_80092A40:
	db	"Press Any Button",0,0,0,0
	xdef	k_gtmain_str_congratulation
k_gtmain_str_congratulation:
	db	"Congratulation!",0
	xdef	k_gtmain_str_get_b_license
k_gtmain_str_get_b_license:
	db	"Get The B License!",0,0
	xdef	k_gtmain_str_get_a_license
k_gtmain_str_get_a_license:
	db	"Get The A License!",0,0
	xdef	k_gtmain_str_get_ia_license
k_gtmain_str_get_ia_license:
	db	"Get The IA License!",0
	xdef	g_jp_str_80092AA0
g_jp_str_80092AA0:
	db	"Try Session   ",0,0
	xdef	g_jp_str_80092AB0
g_jp_str_80092AB0:
	db	"%d",0,0
	xdef	k_gtmain_fmt_session_num
k_gtmain_fmt_session_num:
	xdef	g_jp_str_80092AB4
g_jp_str_80092AB4:
	db	"Session %d",0,0
	xdef	g_jp_str_80092AC0
g_jp_str_80092AC0:
	db	"Get The New Machine!",0,0,0,0
	xdef	g_jp_str_80092AD8
g_jp_str_80092AD8:
	db	"Check Your Garage.",0,0
	xdef	k_gtmain_str_bonus_credit
k_gtmain_str_bonus_credit:
	db	"Bonus Credit",0,0,0,0
	xdef	g_jp_str_80092AFC
g_jp_str_80092AFC:
	db	"Total Credit",0,0,0,0
	xdef	g_jp_str_80092B0C
g_jp_str_80092B0C:
	db	"Pole Position",0,0,0
k_gtmain_str_you_win:
	db	"You Win!!",0,0,0
	xdef	g_jp_str_80092B28
g_jp_str_80092B28:
	db	"Cr",0,0
	xdef	g_gtmain_championship_bonus_str
g_gtmain_championship_bonus_str:
	db	"Championship Bonus",0,0
	xdef	g_jp_str_80092B40
g_jp_str_80092B40:
	db	"0-400m Challenge",0,0,0,0
	xdef	g_jp_str_80092B54
g_jp_str_80092B54:
	db	"0-1000m Challenge",0,0,0
	xdef	g_gtmain_max_speed_challenge_str
g_gtmain_max_speed_challenge_str:
	db	"Max Speed Challenge",0
	xdef	g_jp_str_80092B7C
g_jp_str_80092B7C:
	db	"0-400m Records",0,0
	xdef	g_jp_str_80092B8C
g_jp_str_80092B8C:
	db	"0-1000m Records",0
	xdef	k_gtmain_str_max_speed_records
k_gtmain_str_max_speed_records:
	db	"Max Speed Records",0,0,0
	xdef	g_jp_str_80092BB0
g_jp_str_80092BB0:
	db	"Time",0,0,0,0
	xdef	g_jp_str_80092BB8
g_jp_str_80092BB8:
	db	"Ranking",0
	xdef	g_jp_str_80092BC0
g_jp_str_80092BC0:
	db	"Max Speed",0,0,0
	xdef	g_jp_str_80092BCC
g_jp_str_80092BCC:
	db	"Out Of Ranking",0,0
	xdef	g_jp_str_80092BDC
g_jp_str_80092BDC:
	db	"%dth",0,0,0,0
	xdef	g_gtmain_fmt_speed_kmh
g_gtmain_fmt_speed_kmh:
	xdef	g_jp_str_80092BE4
g_jp_str_80092BE4:
	db	"%dKm/h",0,0
	xdef	k_gtmain_str_championship
k_gtmain_str_championship:
	db	"Championship",0,0,0,0
	xdef	k_gtmain_str_next_session
k_gtmain_str_next_session:
	db	"Next Session",0,0,0,0
	xdef	k_gtmain_str_transmission
k_gtmain_str_transmission:
	db	"Transmission",0,0,0,0
	xdef	k_gtmain_str_gearbox_at
k_gtmain_str_gearbox_at:
	db	"AT",0,0
	xdef	k_gtmain_str_gearbox_mt
k_gtmain_str_gearbox_mt:
	db	"MT",0,0
	xdef	k_gtmain_str_change_parts_hdr
k_gtmain_str_change_parts_hdr:
	db	"CHANGE PARTS",0,0,0,0
	xdef	k_gtmain_str_setup_hdr
k_gtmain_str_setup_hdr:
	db	"SET UP",0,0
	xdef	k_gtmain_str_confirm_start_qualify
k_gtmain_str_confirm_start_qualify:
	db	"Start Qualify ?",0
	xdef	k_gtmain_str_confirm_start_race
k_gtmain_str_confirm_start_race:
	db	"Start Race ?",0,0,0,0
	xdef	k_gtmain_str_yes
k_gtmain_str_yes:
	db	"Yes",0
	xdef	k_gtmain_str_no
k_gtmain_str_no:
	db	"No",0,0
	xdef	k_gtmain_str_confirm_skip_qualify
k_gtmain_str_confirm_skip_qualify:
	db	"Skip Qualify ?",0,0
	xdef	k_gtmain_str_confirm_exit_champ
k_gtmain_str_confirm_exit_champ:
	db	"Exit Championship ?",0
	xdef	k_gtmain_str_drivetrain_fr
k_gtmain_str_drivetrain_fr:
	db	"FR",0,0
	xdef	k_gtmain_str_drivetrain_ff
k_gtmain_str_drivetrain_ff:
	db	"FF",0,0
	xdef	k_gtmain_str_drivetrain_4wd
k_gtmain_str_drivetrain_4wd:
	db	"4WD",0
	xdef	k_gtmain_str_drivetrain_mr
k_gtmain_str_drivetrain_mr:
	db	"MR",0,0
	xdef	k_gtmain_str_drivetrain_rr
k_gtmain_str_drivetrain_rr:
	db	"RR",0,0
	xdef	g_gtmain_unit_power_ps
g_gtmain_unit_power_ps:
	xdef	g_jp_str_80092C9C
g_jp_str_80092C9C:
	db	"PS",0,0
	xdef	g_jp_str_80092CA0
g_jp_str_80092CA0:
	db	"Kg",0,0
	xdef	g_jp_str_80092CA4
g_jp_str_80092CA4:
	db	"%dpts",0,0,0
	xdef	g_gtmain_unit_rpm_upper
g_gtmain_unit_rpm_upper:
	xdef	g_jp_str_80092CAC
g_jp_str_80092CAC:
	db	"RPM",0
	xdef	k_gtmain_unit_kmh
k_gtmain_unit_kmh:
	db	"Km/h",0,0,0,0
	xdef	k_gtmain_fmt_rpm_lower
k_gtmain_fmt_rpm_lower:
	db	"%drpm",0,0,0
	xdef	k_gtmain_unit_x1000_rpm
k_gtmain_unit_x1000_rpm:
	db	"*1000rpm",0,0,0,0
	xdef	k_gtmain_unit_torque_kgm
k_gtmain_unit_torque_kgm:
	db	"kgm",0
	xdef	g_gtmain_unit_torque_kgm_slash
g_gtmain_unit_torque_kgm_slash:
	db	"kgm/",0,0,0,0
	xdef	k_gtmain_unit_power_ps_slash
k_gtmain_unit_power_ps_slash:
	db	"PS/",0
	xdef	g_gtmain_str_max_power
g_gtmain_str_max_power:
	db	"Max Power",0,0,0
	xdef	k_gtmain_str_max_torque
k_gtmain_str_max_torque:
	db	"Max Torque",0,0
	xdef	k_gtmain_btn_label_r1
k_gtmain_btn_label_r1:
	db	"R1",0,0
	xdef	g_gtmain_btn_label_l1
g_gtmain_btn_label_l1:
	db	"L1",0,0
	xdef	g_gtmain_btn_label_r
g_gtmain_btn_label_r:
	db	"R",0,0,0
	xdef	k_gtmain_btn_label_l
k_gtmain_btn_label_l:
	db	"L",0,0,0
	xdef	k_gtmain_mc_files_free_fmt
k_gtmain_mc_files_free_fmt:
	db	"%d/%d files free.",0,0,0
	xdef	k_gtmain_str_machine_setting
k_gtmain_str_machine_setting:
	db	"Machine Setting ...",0
	xdef	k_gtmain_str_pit_test_run
k_gtmain_str_pit_test_run:
	db	"Test Run",0,0,0,0
	xdef	k_gtmain_str_pit_start_qualify
k_gtmain_str_pit_start_qualify:
	db	"Start Qualify",0,0,0
	xdef	k_gtmain_pit_str_start_race
k_gtmain_pit_str_start_race:
	db	"Start Race",0,0
k_gtmain_pit_str_race_end:
	db	"Race End",0,0,0,0
	xdef	k_gtmain_pit_str_entry_list
k_gtmain_pit_str_entry_list:
	db	"Entry List ...",0,0
	xdef	k_gtmain_pit_str_check_grid
k_gtmain_pit_str_check_grid:
	db	"Check Grid ...",0,0
	xdef	k_gtmain_pit_str_set_up
k_gtmain_pit_str_set_up:
	db	"Set Up ...",0,0
	xdef	k_gtmain_pit_str_change_parts
k_gtmain_pit_str_change_parts:
	db	"Change Parts ...",0,0,0,0
	xdef	k_gtmain_pit_str_save_setting
k_gtmain_pit_str_save_setting:
	db	"Save Setting ...",0,0,0,0
	xdef	k_gtmain_pit_str_load_setting
k_gtmain_pit_str_load_setting:
	db	"Load Setting ...",0,0,0,0
	xdef	g_jp_str_80092DC8
g_jp_str_80092DC8:
	db	"Return",0,0

; Tuning controls and part labels.
	xdef	g_tune_desc_80076F70
g_tune_desc_80076F70:
	xdef	g_tune_txt_80076F70
g_tune_txt_80076F70:
	db	"SUSPENSION",0,0
	xdef	g_tune_desc_80076F7C
g_tune_desc_80076F7C:
	xdef	g_tune_txt_80076F7C
g_tune_txt_80076F7C:
	db	"ENGINE",0,0
	xdef	k_gtmain_tune_str_aerodynamics
k_gtmain_tune_str_aerodynamics:
	db	"AERO DYNAMICS",0,0,0
	xdef	g_tune_desc_80076F94
g_tune_desc_80076F94:
	xdef	g_tune_txt_80076F94
g_tune_txt_80076F94:
	db	"DRIVE TRAIN",0
	xdef	g_tune_desc_80076FA0
g_tune_desc_80076FA0:
	xdef	g_tune_txt_80076FA0
g_tune_txt_80076FA0:
	db	"ASPIRATION",0,0
	xdef	k_gtmain_empty_text_label
k_gtmain_empty_text_label:
	xdef	k_gtmain_empty_label_str
k_gtmain_empty_label_str:
	xdef	g_tune_empty
g_tune_empty:
	db	0,0,0,0
	xdef	k_gtmain_tune_str_front
k_gtmain_tune_str_front:
	db	"Front",0,0,0
	xdef	k_gtmain_tune_str_rear
k_gtmain_tune_str_rear:
	db	"Rear",0,0,0,0
k_gtmain_tune_str_balance:
	db	"Balance",0
	xdef	k_gtmain_tune_str_spring_rate
k_gtmain_tune_str_spring_rate:
	db	"Spring Rate",0
	xdef	k_gtmain_tune_str_ride_height
k_gtmain_tune_str_ride_height:
	db	"Ride Height",0
	xdef	k_gtmain_tune_str_damper
k_gtmain_tune_str_damper:
	db	"Damper",0,0
	xdef	k_gtmain_tune_str_stabilizer
k_gtmain_tune_str_stabilizer:
	db	"Stabilizer",0,0
	xdef	k_gtmain_tune_str_camber
k_gtmain_tune_str_camber:
	db	"Camber",0,0
	xdef	k_gtmain_tune_str_brake
k_gtmain_tune_str_brake:
	db	"Brake",0,0,0
	xdef	k_gtmain_tune_str_turbo_boost
k_gtmain_tune_str_turbo_boost:
	db	"Turbo Boost",0
	xdef	k_gtmain_tune_str_gear_ratio
k_gtmain_tune_str_gear_ratio:
	db	"Gear Ratio",0,0
	xdef	k_gtmain_tune_str_down_force
k_gtmain_tune_str_down_force:
	db	"Down Force",0,0
k_gtmain_tune_str_drag_coeff:
	db	"cd",0,0
	xdef	g_tune_lbl_8007702C
g_tune_lbl_8007702C:
	db	"Tire Set",0,0,0,0
k_gtmain_tune_str_wheel:
	db	"Wheel",0,0,0
	xdef	g_tune_lbl_80077040
g_tune_lbl_80077040:
	db	"Brake Kit",0,0,0
	xdef	g_tune_lbl_8007704C
g_tune_lbl_8007704C:
	db	"Brake Controller",0,0,0,0
	xdef	g_tune_lbl_80077060
g_tune_lbl_80077060:
	db	"Suspension Kit",0,0
	xdef	g_tune_lbl_80077070
g_tune_lbl_80077070:
	db	"Computer",0,0,0,0
	xdef	g_tune_lbl_8007707C
g_tune_lbl_8007707C:
	db	"Turbine Kit",0
	xdef	g_tune_lbl_80077088
g_tune_lbl_80077088:
	db	"NA Tuning",0,0,0
k_gtmain_tune_str_aero_parts:
	db	"Aero Parts",0,0
	xdef	g_tune_lbl_800770A0
g_tune_lbl_800770A0:
	db	"Gear Kit",0,0,0,0
	xdef	g_tune_lbl_800770AC
g_tune_lbl_800770AC:
	db	"Flywheel",0,0,0,0
	xdef	g_tune_lbl_800770B8
g_tune_lbl_800770B8:
	db	"Clutch",0,0
	xdef	g_tune_lbl_800770C0
g_tune_lbl_800770C0:
	db	"Propeller Shaft",0
	xdef	g_tune_lbl_800770D0
g_tune_lbl_800770D0:
	db	"Muffler, Air-Filter",0
	xdef	g_tune_lbl_800770E4
g_tune_lbl_800770E4:
	db	"Intercooler",0
	xdef	g_jp_str_80092F50
g_jp_str_80092F50:
	db	"1st",0
	xdef	g_jp_str_80092F54
g_jp_str_80092F54:
	db	"2nd",0
	xdef	g_jp_str_80092F58
g_jp_str_80092F58:
	db	"3rd",0
	xdef	g_jp_str_80092F5C
g_jp_str_80092F5C:
	db	"4th",0
	xdef	g_jp_str_80092F60
g_jp_str_80092F60:
	db	"5th",0
	xdef	g_jp_str_80092F64
g_jp_str_80092F64:
	db	"6th",0
	xdef	g_jp_str_80092F68
g_jp_str_80092F68:
	db	"7th",0
	xdef	g_jp_str_80092F6C
g_jp_str_80092F6C:
	db	"Final",0,0,0
	xdef	g_jp_str_80092E6A
g_jp_str_80092E6A:
	db	"Boost",0,0,0
	xdef	g_tune_lbl_8007711C
g_tune_lbl_8007711C:
	db	"Front Stabilizer",0,0,0,0
	xdef	g_tune_lbl_80077130
g_tune_lbl_80077130:
	db	"Rear Stabilizer",0
	xdef	k_gtmain_tire_str_normal
k_gtmain_tire_str_normal:
	xdef	g_tune_lbl_80077140
g_tune_lbl_80077140:
	db	"Normal",0,0
	xdef	k_gtmain_tire_fmt_front
k_gtmain_tire_fmt_front:
	db	"F:%s",0,0,0,0
	xdef	k_gtmain_tire_fmt_rear
k_gtmain_tire_fmt_rear:
	db	"R:%s",0,0,0,0
	xdef	g_tune_lbl_80077158
g_tune_lbl_80077158:
	db	"Semi-R : H H",0,0,0,0
	xdef	g_tune_lbl_80077168
g_tune_lbl_80077168:
	db	"Semi-R : S H",0,0,0,0
	xdef	g_tune_lbl_80077178
g_tune_lbl_80077178:
	db	"Semi-R : H S",0,0,0,0
	xdef	g_tune_lbl_80077188
g_tune_lbl_80077188:
	db	"Semi-R : S S",0,0,0,0
	xdef	g_tune_lbl_80077198
g_tune_lbl_80077198:
	db	"Racing : H H",0,0,0,0
	xdef	g_tune_lbl_800771A8
g_tune_lbl_800771A8:
	db	"Racing : S H",0,0,0,0
	xdef	g_tune_lbl_800771B8
g_tune_lbl_800771B8:
	db	"Racing : H S",0,0,0,0
	xdef	g_tune_lbl_800771C8
g_tune_lbl_800771C8:
	db	"Racing : S S",0,0,0,0
	xdef	g_tune_lbl_800771D8
g_tune_lbl_800771D8:
	db	"Racing",0,0
	xdef	g_tune_lbl_800771E0
g_tune_lbl_800771E0:
	db	"Sports",0,0
	xdef	g_tune_lbl_800771E8
g_tune_lbl_800771E8:
	db	"Semi Racing",0
	xdef	g_tune_lbl_800771F4
g_tune_lbl_800771F4:
	db	"Racing Support",0,0
	xdef	k_gtmain_tire_str_soft
k_gtmain_tire_str_soft:
	xdef	g_tune_lbl_80077204
g_tune_lbl_80077204:
	db	"Soft",0,0,0,0
	xdef	g_tune_lbl_8007720C
g_tune_lbl_8007720C:
	db	"Midium",0,0
	xdef	k_gtmain_tire_str_hard
k_gtmain_tire_str_hard:
	xdef	g_tune_lbl_80077214
g_tune_lbl_80077214:
	db	"Hard",0,0,0,0
	xdef	g_tune_lbl_8007721C
g_tune_lbl_8007721C:
	db	"Tuned Rom",0,0,0
	xdef	g_tune_lbl_80077228
g_tune_lbl_80077228:
	db	"Spec 1",0,0
	xdef	g_tune_lbl_80077230
g_tune_lbl_80077230:
	db	"Spec 2",0,0
	xdef	g_tune_lbl_80077238
g_tune_lbl_80077238:
	db	"Spec 3",0,0
	xdef	g_tune_lbl_80077240
g_tune_lbl_80077240:
	db	"Spec 4",0,0
	xdef	g_tune_lbl_80077248
g_tune_lbl_80077248:
	db	"Stage 1",0
	xdef	g_tune_lbl_80077250
g_tune_lbl_80077250:
	db	"Stage 2",0
	xdef	g_tune_lbl_80077258
g_tune_lbl_80077258:
	db	"Stage 3",0
	xdef	g_tune_lbl_80077260
g_tune_lbl_80077260:
	db	"Close",0,0,0
	xdef	g_tune_lbl_80077268
g_tune_lbl_80077268:
	db	"Super Close",0
	xdef	g_tune_lbl_80077274
g_tune_lbl_80077274:
	db	"Single",0,0
	xdef	g_tune_lbl_8007727C
g_tune_lbl_8007727C:
	db	"Twin",0,0,0,0
	xdef	g_tune_lbl_80077284
g_tune_lbl_80077284:
	db	"Triple",0,0
	xdef	g_tune_lbl_8007728C
g_tune_lbl_8007728C:
	db	"Carbon",0,0

; Memory-card menus and status messages.
	xdef	k_gtmain_mc_save_game_label
k_gtmain_mc_save_game_label:
	db	"Save Game",0,0,0
	xdef	k_gtmain_mc_load_game_label
k_gtmain_mc_load_game_label:
	db	"Load Game",0,0,0
	xdef	k_gtmain_eu_mc_new_file_label
k_gtmain_eu_mc_new_file_label:
	xdef	k_gtmain_replay_list_str_new_file
k_gtmain_replay_list_str_new_file:
	db	"- New File -",0,0,0,0
	xdef	k_gtmain_eu_mc_exit_label
k_gtmain_eu_mc_exit_label:
	xdef	k_gtmain_replay_list_str_exit
k_gtmain_replay_list_str_exit:
	db	"- Exit -",0,0,0,0
	xdef	k_gtmain_replay_list_str_ok
k_gtmain_replay_list_str_ok:
	db	"- Ok -",0,0
	xdef	k_gtmain_replay_str_time_attack
k_gtmain_replay_str_time_attack:
	db	"TIME ATTACK",0
	xdef	k_gtmain_replay_str_0_400m
k_gtmain_replay_str_0_400m:
	db	"0-400",0,0,0
	xdef	k_gtmain_replay_str_0_1000m
k_gtmain_replay_str_0_1000m:
	db	"0-1000",0,0
	xdef	k_gtmain_replay_str_max_speed
k_gtmain_replay_str_max_speed:
	db	"MAX SPEED",0,0,0
k_gtmain_replay_str_championship:
	db	"CHAMPIONSHIP",0,0,0,0
	xdef	k_gtmain_replay_str_test_course
k_gtmain_replay_str_test_course:
	xdef	g_jp_str_80093168
g_jp_str_80093168:
	db	"TEST COURSE",0
	xdef	k_gtmain_replay_str_license
k_gtmain_replay_str_license:
	db	"LICENSE",0
	xdef	k_gtmain_replay_fmt_license_b
k_gtmain_replay_fmt_license_b:
	db	"LICENSE B-%d",0,0,0,0
	xdef	k_gtmain_replay_fmt_license_a
k_gtmain_replay_fmt_license_a:
	db	"LICENSE A-%d",0,0,0,0
	xdef	k_gtmain_replay_fmt_license_ia
k_gtmain_replay_fmt_license_ia:
	db	"LICENSE IA-%d",0,0,0
	xdef	k_gtmain_mc_other_car_file_txt
k_gtmain_mc_other_car_file_txt:
	db	$c2,$be,$a4,$ce,$a5,$de,$a5,$b7,$a5,$f3,$cd,$d1,$a4,$ce,$a5,$d5
	db	$a5,$a1,$a5,$a4,$a5,$eb,$a4,$c7,$a4,$b9,$a1,$a3,0,0,0,0
	xdef	k_gtmain_mc_missing_parts_txt
k_gtmain_mc_missing_parts_txt:
	db	$a5,$d1,$a1,$bc,$a5,$c4,$a4,$ac,$c2,$ad,$a4,$ea,$a4,$de,$a4,$bb
	db	$a4,$f3,$a1,$a3,0,0,0,0
	xdef	k_gtmain_mc_can_load_txt
k_gtmain_mc_can_load_txt:
	db	$a5,$ed,$a1,$bc,$a5,$c9,$a4,$c7,$a4,$ad,$a4,$de,$a4,$b9,$a1,$a3
	db	0,0,0,0
	xdef	k_gtmain_eu_mc_overwrite_txt
k_gtmain_eu_mc_overwrite_txt:
	xdef	g_mc_act_0
g_mc_act_0:
	db	$be,$e5,$bd,$f1,$a4,$ad,$a4,$b7,$a4,$de,$a4,$b9,$a1,$a3,0,0
	xdef	k_gtmain_eu_mc_cancel_txt
k_gtmain_eu_mc_cancel_txt:
	xdef	g_mc_act_7
g_mc_act_7:
	db	$c3,$e6,$bb,$df,$a4,$b7,$a4,$de,$a4,$b9,$a1,$a3,0,0,0,0
	xdef	k_gtmain_eu_mc_new_file_txt
k_gtmain_eu_mc_new_file_txt:
	xdef	g_mc_act_6
g_mc_act_6:
	db	$bf,$b7,$b5,$ac,$a5,$d5,$a5,$a1,$a5,$a4,$a5,$eb,$a4,$c7,$a4,$b9
	db	$a1,$a3,0,0
	xdef	g_mc_act_8
g_mc_act_8:
	db	$bc,$c2,$b9,$d4,$a4,$b7,$a4,$de,$a4,$b9,$a1,$a3,0,0,0,0
	xdef	k_gtmain_mc_delete_txt
k_gtmain_mc_delete_txt:
	xdef	g_mc_act_1
g_mc_act_1:
	db	$ba,$ef,$bd,$fc,$a4,$b7,$a4,$de,$a4,$b9,$a1,$a3,0,0,0,0
	xdef	g_mc_act_2
g_mc_act_2:
	db	$cc,$be,$c1,$b0,$a4,$f2,$ca,$d1,$b9,$b9,$a4,$b7,$a4,$de,$a4,$b9
	db	$a1,$a3,0,0
	xdef	g_mc_act_4
g_mc_act_4:
	db	$b6,$f5,$a4,$ad,$a5,$bb,$a5,$af,$a5,$bf,$a4,$ac,$c2,$ad,$a4,$ea
	db	$a4,$de,$a4,$bb,$a4,$f3,$a1,$a3,0,0,0,0
	xdef	g_mc_act_3
g_mc_act_3:
	db	$ba,$c6,$c0,$b8,$a4,$b7,$a4,$de,$a4,$b9,$a1,$a3,0,0,0,0
	xdef	g_mc_act_5
g_mc_act_5:
	db	$a5,$b3,$a1,$bc,$a5,$b9,$a1,$a2,$a4,$de,$a4,$bf,$a4,$cf,$a5,$b2
	db	$a1,$bc,$a5,$e0,$a5,$e2,$a1,$bc,$a5,$c9,$a4,$ac,$b0,$e3,$a4,$a4
	db	$a4,$de,$a4,$b9,$a1,$a3,0,0
	xdef	k_gtmain_replay_prompt_create_data
k_gtmain_replay_prompt_create_data:
	db	$a5,$ea,$a5,$d7,$a5,$ec,$a5,$a4,$a5,$c7,$a1,$bc,$a5,$bf,$a4,$f2
	db	$ba,$ee,$c0,$ae,$a4,$b7,$a4,$de,$a4,$b9,$a1,$a3,0,0,0,0
	xdef	k_gtmain_replay_prompt_select_blocks
k_gtmain_replay_prompt_select_blocks:
	db	$b3,$ce,$ca,$dd,$a4,$b9,$a4,$eb,$a5,$d6,$a5,$ed,$a5,$c3,$a5,$af
	db	$bf,$f4,$a4,$f2,$b7,$e8,$c4,$ea,$a4,$b7,$a4,$c6,$b2,$bc,$a4,$b5
	db	$a4,$a4,$a1,$a3,0,0,0,0
	xdef	k_gtos_replay_delete_prompt
k_gtos_replay_delete_prompt:
	xdef	g_jp_str_800932FC
g_jp_str_800932FC:
	db	$50,$72,$65,$73,$73,$20,$4c,$31,$2b,$52,$31,$20,$74,$6f,$20,$44
	db	$65,$6c,$65,$74,$65,$20,$4d,$6f,$64,$65,$2e,$0a,0,0,0,0
	xdef	k_gtos_replay_delete_prompt_negcon
k_gtos_replay_delete_prompt_negcon:
	xdef	g_jp_str_8009331C
g_jp_str_8009331C:
	db	$50,$72,$65,$73,$73,$20,$4c,$2b,$52,$20,$74,$6f,$20,$44,$65,$6c
	db	$65,$74,$65,$20,$4d,$6f,$64,$65,$2e,$0a,0,0
	xdef	g_jp_str_80093338
g_jp_str_80093338:
	db	"need %d sector.",0
	xdef	g_jp_str_80093348
g_jp_str_80093348:
	db	"%d files  %d/%d sector free.",0,0,0,0
	xdef	k_gtmain_replay_str_sector_unit
k_gtmain_replay_str_sector_unit:
	db	"sector",0,0
	xdef	k_gtmain_mc_slot_number_fmt
k_gtmain_mc_slot_number_fmt:
	db	"No.%d",0,0,0
k_gtmain_replay_str_spot_race:
	db	"SPOT RACE",0,0,0

; Race cup name lookup and its two menu descriptors.
	xref	g_gtos_cup_s_0
	xref	g_gtos_cup_s_1
	xref	g_gtos_cup_s_2
	xref	g_gtos_cup_s_3
	xref	g_gtos_cup_s_4
	xref	g_gtos_cup_s_5
	xref	g_gtos_cup_s_6
	xref	g_gtos_cup_s_7
	xref	g_gtos_cup_s_8
	xref	g_gtos_cup_s_9
	xref	g_gtos_cup_s_11
	xref	g_gtos_cup_s_12
	xref	g_gtos_cup_s_13
	xref	g_gtos_cup_s_14
	xref	g_gtos_cup_s_15
	xref	g_gtos_cup_s_16
	xref	g_gtos_cup_s_17
	xref	g_gtos_cup_s_18
	xdef	k_gtmain_cup_event_name_table
k_gtmain_cup_event_name_table:
	dw	g_gtos_cup_s_0
	dw	g_gtos_cup_s_1
	dw	g_gtos_cup_s_2
	dw	g_gtos_cup_s_3
	dw	g_gtos_cup_s_4
	dw	g_gtos_cup_s_5
	dw	g_gtos_cup_s_6
	dw	g_gtos_cup_s_7
	dw	g_gtos_cup_s_8
	dw	g_gtos_cup_s_9
	dw	k_gtmain_replay_str_spot_race
	dw	k_gtmain_replay_str_spot_race
	dw	k_gtmain_replay_str_spot_race
	dw	k_gtmain_replay_str_spot_race
	dw	k_gtmain_replay_str_spot_race
	dw	g_gtos_cup_s_11
	dw	g_gtos_cup_s_12
	dw	g_gtos_cup_s_13
	dw	g_gtos_cup_s_14
	dw	g_gtos_cup_s_15
	dw	g_gtos_cup_s_16
	dw	g_gtos_cup_s_17
	dw	g_gtos_cup_s_18
	dw	g_gtos_cup_s_18
	dw	g_gtos_cup_s_18
	dw	g_gtos_cup_s_18
	xdef	g_gtmain_menu_root_screen_desc
g_gtmain_menu_root_screen_desc:
	dw	$200
	dw	0
	xref	race_menu_root_update
	dw	race_menu_root_update
	xref	race_menu_root_draw
	dw	race_menu_root_draw
	xref	race_menu_root_init
	dw	race_menu_root_init
	xref	race_menu_root_exit
	dw	race_menu_root_exit
	dw	0
	xdef	g_gtmain_menu_exit_screen_desc
g_gtmain_menu_exit_screen_desc:
	dw	$200
	dw	0
	xref	race_menu_exit_update
	dw	race_menu_exit_update
	xref	race_menu_exit_draw
	dw	race_menu_exit_draw
	xref	race_menu_exit_init
	dw	race_menu_exit_init
	xref	menu_screen_noop
	dw	menu_screen_noop
	dw	0
