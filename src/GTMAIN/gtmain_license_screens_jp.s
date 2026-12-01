; License input state and session-selection screen.
	opt	c+
	section	.data
	xdef	g_gtmain_license_name_kbd_state
	xdef	g_gtmain_license_session_screen
#if defined(VERSION_US) || defined(VERSION_EU)
	xref	g_gtmain_license_title_buf
#else
	xref	g_gtmain_jp_license_title_buf
#endif
	xref	license_menu_update
	xref	license_menu_draw
	xref	license_menu_init
	xref	menu_screen_noop
g_gtmain_license_name_kbd_state:
	dw	0,0,$ffff,0
g_gtmain_license_session_screen:
#if defined(VERSION_US) || defined(VERSION_EU)
	dw	0,g_gtmain_license_title_buf,license_menu_update,license_menu_draw
#else
	dw	0,g_gtmain_jp_license_title_buf,license_menu_update,license_menu_draw
#endif
	dw	license_menu_init,menu_screen_noop,18
