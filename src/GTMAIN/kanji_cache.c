/* The kanji glyph cache: a 0x830-byte cache record whose glyphs reach VRAM
   after each flip while kanji text is enabled. */
extern short kanji_cache_rect[4];
extern char g_gtmain_shared_kanji_cache[0x830];
asm("\t.comm\tg_gtmain_shared_kanji_cache, 0x830\n");
void glyph_cache_init_gtos();
struct Tex;
struct Rect;
void glyph_cache_set_rect_gtos(struct Tex *, struct Rect *);

extern char kanji_enabled;
int glyph_cache_flush_gtos(int);

void kanji_cache_flush(void)
{
    if (kanji_enabled) {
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
    glyph_cache_set_rect_gtos((struct Tex *)cache, (struct Rect *)kanji_cache_rect);
    *(int *)(g_gtmain_shared_kanji_cache + 36) = 0x02c0c0c0;
}
