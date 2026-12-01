; GTOS (US and EU) font palette table, display flags, font graphics blob, and pre-8002EDB4 header (23,136 B).
	opt	c+
	xref	g_gtos_cd_cached_dir_path
	xdef	k_kanji_nibble_aa_lut
	xdef	g_gtos_cd_sector_callback_2
	xdef	g_gtos_xa_loop_enabled
	xdef	g_gtos_xa_track_loop_enable
	xdef	g_gtos_xa_filter_file
	xdef	g_gtos_xa_filter_channel
	xdef	k_gtos_credits_font_gfx_blob
	xdef	g_gtos_iso_cached_file_lba
	xdef	g_gtos_iso_path_cursor_ptr
	xdef	g_gtos_iso_dir_meta_ptr
	section	.data
k_kanji_nibble_aa_lut:
	dw	$0c000000,$10400440,$0c410041,$10810481,$0c030003,$10430443,$0c440044,$10840484
g_gtos_cd_sector_callback_2:
	dw	$00000000
g_gtos_xa_loop_enabled:
g_gtos_xa_track_loop_enable:
	dw	$00000000
g_gtos_xa_filter_file:
	db	$01
g_gtos_xa_filter_channel:
	db	$00,$00,$00
k_gtos_credits_font_gfx_blob:
	include	"content/gtend_credits_gfx.inc"
g_gtos_iso_cached_file_lba:
	dw	$ffffffff
g_gtos_iso_path_cursor_ptr:
	dw	g_gtos_cd_cached_dir_path
g_gtos_iso_dir_meta_ptr:
	dw	$00000000
