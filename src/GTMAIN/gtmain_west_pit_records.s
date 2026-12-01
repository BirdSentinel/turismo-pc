; Western pit-menu descriptor records that follow g_pitmenu_lang_uv (JP holds them in gtmain_jp_strings.s).
	opt	c+
#if defined(VERSION_US) || defined(VERSION_EU)
	section	.data
	xref	race_menu_root_update
	xref	race_menu_root_init
	xref	race_menu_root_exit
	xref	race_menu_exit_update
	xref	race_menu_exit_init
	xref	menu_screen_noop
#ifdef VERSION_EU
	xref	race_menu_root_draw_eu
	xref	race_menu_exit_draw_eu
#else
	xref	race_menu_root_draw_us
	xref	race_menu_exit_draw_us
#endif
	dw	0
	xdef	g_gtmain_menu_root_screen_desc
g_gtmain_menu_root_screen_desc:
#ifdef VERSION_EU
	dw	$200,0,race_menu_root_update,race_menu_root_draw_eu,race_menu_root_init,race_menu_root_exit,0
#else
	dw	$200,0,race_menu_root_update,race_menu_root_draw_us,race_menu_root_init,race_menu_root_exit,0
#endif
	xdef	g_gtmain_menu_exit_screen_desc
g_gtmain_menu_exit_screen_desc:
#ifdef VERSION_EU
	dw	$200,0,race_menu_exit_update,race_menu_exit_draw_eu,race_menu_exit_init,menu_screen_noop,0
#else
	dw	$200,0,race_menu_exit_update,race_menu_exit_draw_us,race_menu_exit_init,menu_screen_noop,0
#endif
#endif
