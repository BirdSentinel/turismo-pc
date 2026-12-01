; GTOS (Japan) font graphics blob and display flags after font 3 (14,088 B).
	opt	c+
	xdef	k_gtos_credits_font_gfx_blob
	xdef	g_gtos_cd_sector_callback_2
	xdef	g_gtos_xa_loop_enabled
	xdef	g_gtos_xa_filter_file
	xdef	g_gtos_xa_filter_channel
	section	.data
k_gtos_credits_font_gfx_blob:
	include	"content/gtend_credits_gfx_jp.inc"
	include	"content/gtend_credits_gfx_jp_tail.inc"
g_gtos_cd_sector_callback_2:
	dw	$00000000
g_gtos_xa_loop_enabled:
	dw	$00000000
g_gtos_xa_filter_file:
	db	$01
g_gtos_xa_filter_channel:
	db	$00,$00,$00
