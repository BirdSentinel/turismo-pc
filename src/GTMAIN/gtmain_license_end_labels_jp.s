; JP license pause actions.
	opt	c+
	section	.rdata
	xdef	k_gtmain_pause_game_end_label
	xdef	k_gtmain_pause_continue_label
k_gtmain_pause_game_end_label:
	db	"<GAME END",0,0,0
k_gtmain_pause_continue_label:
	db	" CONTINUE",0,0,0
