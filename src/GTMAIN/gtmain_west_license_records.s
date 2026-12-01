; Western license/menu screen records that close 8003921C's data, ahead of g_pitmenu_lang_uv
; (JP holds them in gtmain_jp_strings.s).
	opt	c+
#if defined(VERSION_US) || defined(VERSION_EU)
	section	.data
	xref	g_gtmain_str_congratulations
	xref	g_gtmain_str_enter_your_name
	xref	g_gtmain_str_menu_records
	xref	license_acquired_update
	xref	license_acquired_draw
	xref	license_acquired_init
	xref	license_name_entry_update
	xref	license_name_entry_draw
	xref	license_name_entry_init
	xref	license_records_update
	xref	license_records_draw
	xref	license_records_init
	xref	menu_screen_noop
	xdef	g_gtmain_license_award_screen
g_gtmain_license_award_screen:
	dw	$200,g_gtmain_str_congratulations,license_acquired_update,license_acquired_draw,license_acquired_init,menu_screen_noop,$12
	xdef	g_gtmain_license_name_entry_screen
g_gtmain_license_name_entry_screen:
	dw	$200,g_gtmain_str_enter_your_name,license_name_entry_update,license_name_entry_draw,license_name_entry_init,menu_screen_noop,$12
	xdef	g_gtmain_license_records_screen
g_gtmain_license_records_screen:
	dw	$200,g_gtmain_str_menu_records,license_records_update,license_records_draw,license_records_init,menu_screen_noop,$e
#endif
