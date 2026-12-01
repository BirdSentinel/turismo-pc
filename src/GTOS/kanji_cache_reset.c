short kanji_cache_rect[6] = { 0x180, 0x80, 0x40, 0x80, 0, 0 };
extern char g_gtmain_shared_kanji_cache[0x830];
asm("\t.bss\n\t.globl\tg_gtmain_shared_kanji_cache\ng_gtmain_shared_kanji_cache:\n\t.space\t0x830\n");
void glyph_cache_init_gtos();
void glyph_cache_set_rect_gtos(void *, short *);

extern char g_gtos_menu_overlay_active;
int glyph_cache_flush_gtos(int);

void kanji_cache_flush(void)
{
    if (g_gtos_menu_overlay_active) {
        glyph_cache_flush_gtos((int)g_gtmain_shared_kanji_cache);
    }
}

void kanji_cache_init(void)
{
    char *cache;

    cache = g_gtmain_shared_kanji_cache;
    glyph_cache_init_gtos(cache);
    *(char **)(g_gtmain_shared_kanji_cache + 12) = g_gtmain_shared_kanji_cache + 48;
    *(char **)(g_gtmain_shared_kanji_cache + 4) = g_gtmain_shared_kanji_cache + 48;
    *(char **)cache = g_gtmain_shared_kanji_cache + 2096;
    *(short *)(g_gtmain_shared_kanji_cache + 24) = 0x114;
    *(short *)(g_gtmain_shared_kanji_cache + 26) = 0x220;
    glyph_cache_set_rect_gtos(cache, kanji_cache_rect);
    *(int *)(g_gtmain_shared_kanji_cache + 36) = 0x02c0c0c0;
}
