; GTEND initialized data block 1.
	opt	c+
	xdef	g_gtend_ending_done
	xdef	k_gtend_clear_screen_rect
	section	.data
g_gtend_ending_done:
	dw	$00000000
k_gtend_clear_screen_rect:
	dw	$00000000,$01e00280
