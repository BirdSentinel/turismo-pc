; GTOS (Japan) title screen MDEC frame pointer tables and button rectangles (96 B).
	opt	c+
	xref	k_gtos_title_bg_tile_00_jp
	xref	k_gtos_title_bg_tile_01_jp
	xref	k_gtos_title_bg_tile_02_jp
	xref	k_gtos_title_bg_tile_03_jp
	xref	k_gtos_title_bg_tile_04_jp
	xref	k_gtos_title_bg_tile_05_jp
	xref	k_gtos_title_bg_tile_06_jp
	xref	k_gtos_title_bg_tile_07_jp
	xref	k_gtos_title_bg_tile_08_jp
	xref	k_gtos_title_bg_tile_09_jp
	xref	k_gtos_title_bg_tile_10_jp
	xref	k_gtos_title_bg_tile_11_jp
	xref	k_gtos_title_btn_tile_00_jp
	xref	k_gtos_title_btn_tile_01_jp
	xref	k_gtos_title_btn_tile_02_jp
	xref	k_gtos_title_btn_tile_03_jp
	xdef	k_gtos_title_bg_frame_ptrs_jp
	xdef	k_gtos_title_btn_frame_ptrs_jp
	xdef	g_gtos_title_btn_vram_rects_jp
	xdef	g_gtos_title_btn_vram_rects_y_jp
	section	.data
k_gtos_title_bg_frame_ptrs_jp:
	dw	k_gtos_title_bg_tile_00_jp
	dw	k_gtos_title_bg_tile_01_jp
	dw	k_gtos_title_bg_tile_02_jp
	dw	k_gtos_title_bg_tile_03_jp
	dw	k_gtos_title_bg_tile_04_jp
	dw	k_gtos_title_bg_tile_05_jp
	dw	k_gtos_title_bg_tile_06_jp
	dw	k_gtos_title_bg_tile_07_jp
	dw	k_gtos_title_bg_tile_08_jp
	dw	k_gtos_title_bg_tile_09_jp
	dw	k_gtos_title_bg_tile_10_jp
	dw	k_gtos_title_bg_tile_11_jp
k_gtos_title_btn_frame_ptrs_jp:
	dw	k_gtos_title_btn_tile_00_jp
	dw	k_gtos_title_btn_tile_01_jp
	dw	k_gtos_title_btn_tile_02_jp
	dw	k_gtos_title_btn_tile_03_jp
g_gtos_title_btn_vram_rects_jp:
	dh	$00b4
g_gtos_title_btn_vram_rects_y_jp:
	dh	$0152,$0150,$0028,$0204,$0152,$0150,$0028
	dh	$00b4,$017a,$0150,$0028,$0204,$017a,$0150,$0028
