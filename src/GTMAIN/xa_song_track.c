/* The CD and XA driver data block, the XA song-name table and the lookup of a song's track. */
asm("\t.data\n"
#if defined(VERSION_US) || defined(VERSION_EU)
    "\t.globl\tg_gtmain_gamefont_loaded_page\ng_gtmain_gamefont_loaded_page:\n"
    "\t.word\t0x000000ff\n"
#endif
    "\t.globl\tk_gtmain_view_identity_matrix\nk_gtmain_view_identity_matrix:\n"
    "\t.globl\tidentity_matrix\nidentity_matrix:\n"
    "\t.word\t0x00001000, 0x00000000, 0x00001000, 0x00000000, 0x00001000\n"
    "\t.globl\tg_gtmain_xa_base_lba\ng_gtmain_xa_base_lba:\n"
    "\t.globl\tg_gtmain_xa_base_lba_us\ng_gtmain_xa_base_lba_us:\n"
    "\t.word\t0x00000000\n"
    "\t.globl\tg_gtmain_xa_track_start_lba\ng_gtmain_xa_track_start_lba:\n"
    "\t.globl\tg_gtmain_xa_track_start_lba_us\ng_gtmain_xa_track_start_lba_us:\n"
    "\t.globl\tg_gtmain_xa_track_start_lba_eu\ng_gtmain_xa_track_start_lba_eu:\n"
    "\t.word\t0x00000000\n"
    "\t.globl\tg_gtmain_xa_track_byte_size\ng_gtmain_xa_track_byte_size:\n"
    "\t.word\t0x00000000\n"
    "\t.globl\tg_gtmain_xa_sector_callback\ng_gtmain_xa_sector_callback:\n"
    "\t.word\t0x00000000\n"
    "\t.globl\txa_repeat\nxa_repeat:\n"
#if defined(VERSION_US) || defined(VERSION_EU)
    "\t.globl\tg_gtmain_font_glyph_width\ng_gtmain_font_glyph_width:\n"
#endif
    "\t.word\t0x00000000\n"
    "\t.globl\tg_gtmain_xa_filter_file\ng_gtmain_xa_filter_file:\n"
    "\t.byte\t1\n"
    "\t.globl\tg_gtmain_xa_filter_channel\ng_gtmain_xa_filter_channel:\n"
    "\t.byte\t0, 0, 0\n"
    "\t.globl\tg_gtmain_spu_cd_volume\ng_gtmain_spu_cd_volume:\n"
    "\t.globl\tg_gtmain_spu_cd_volume_us\ng_gtmain_spu_cd_volume_us:\n"
    "\t.half\t0x7fff\n"
    "\t.globl\tcd_last_intr\ncd_last_intr:\n"
    "\t.byte\t0\n"
    "\t.globl\tg_gtmain_xa_pending_request\ng_gtmain_xa_pending_request:\n"
    "\t.byte\t0\n"
    "\t.globl\tg_gtmain_xa_track_finished_flag\ng_gtmain_xa_track_finished_flag:\n"
    "\t.byte\t0\n"
    "\t.globl\tg_gtmain_cd_status_code\ng_gtmain_cd_status_code:\n"
    "\t.globl\tg_gtmain_cd_status_code_us\ng_gtmain_cd_status_code_us:\n"
    "\t.byte\t4\n"
    "\t.globl\tg_gtmain_cd_active_cmd_state\ng_gtmain_cd_active_cmd_state:\n"
    "\t.byte\t0\n"
    "\t.globl\tg_gtmain_cd_toc_init_state\ng_gtmain_cd_toc_init_state:\n"
    "\t.byte\t1\n"
    "\t.globl\tg_gtmain_cd_disc_type\ng_gtmain_cd_disc_type:\n"
    "\t.word\t0\n"
    "\t.globl\tcd_mode\ncd_mode:\n"
    "\t.word\t0\n"
    "\t.text\n");
#if defined(VERSION_US)
char *xa_song_names[26] = {
    "gar", "ash", "gar", "high", "aut", "oxy",
    "oxy", "skel", "aut", "ind", "sq", "sr",
    "eq", "er", "ret", "wr", "los", "ran",
    "gc", "gold", "silv", "bro", "info", "ma",
    "qm", "good",
};
#elif defined(VERSION_EU)
char *xa_song_names[26] = {
    "gar", "ash", "swt", "coab", "sha", "tan",
    "oxy", "skel", "aut", "ind", "sq", "sr",
    "eq", "er", "ret", "wr", "los", "ran",
    "gc", "gold", "silv", "bro", "info", "ma",
    "qm", "good",
};
#else
char *xa_song_names[26] = {
    "freedom", "nobody", "green", "gt_1", "gt_2", "motc_4",
    "jazz", "ltw", "mtl_1", "gt_3", "st_se", "st2_se",
    "finsh2", "finsh3", "retire", "win_se", "fail", "ranking",
    "w_cha_se", "gold", "silver", "bronze", "license", "m_menu",
    "q_menu", "goodies",
};
#endif

short k_gtmain_z_flip_matrix[10] = { 4096, 0, 0, 0, 4096, 0, 0, 0, -4096, 0 };
#if defined(VERSION_US) || defined(VERSION_EU)
int g_sfx_master_volume = 0x4000;
#endif

int xa_find_track(char *name);
int xa_song_track(int song)
{
    return xa_find_track(xa_song_names[song]);
}
