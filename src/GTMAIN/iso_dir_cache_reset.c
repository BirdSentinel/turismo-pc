extern int g_gtmain_iso_cached_dir_lba;
extern int g_gtmain_iso_walk_state;
extern int g_gtmain_iso_path_buf;

void iso_dir_cache_reset(void)
{
    *(char *)&g_gtmain_iso_walk_state = 0;
    g_gtmain_iso_cached_dir_lba = -1;
    *(char *)&g_gtmain_iso_path_buf = 0;
}
