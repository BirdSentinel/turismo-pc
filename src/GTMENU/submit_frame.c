int get_kanji_vram_cache();
void glyph_cache_flush();
void gtmenu_submit_frame(int cache_ctx)
{
    int v1;

    v1 = get_kanji_vram_cache(cache_ctx);
    glyph_cache_flush(v1);
}
