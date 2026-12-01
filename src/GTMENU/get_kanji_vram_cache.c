extern char g_gtmenu_glyph_cache_state[];

int get_kanji_vram_cache(void)
{
    return (int)g_gtmenu_glyph_cache_state;
}
