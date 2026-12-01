/* Glyph cache: clears a cache's header and sets its default colour and palette. */
struct GlyphCache {
    char lead_padding[36];
    unsigned int color;
    int palette;                    /* two 4bpp pixel values, in bits 0-3 and 16-19 */
};

int crt_memset();

void glyph_cache_init_gtos(struct GlyphCache *cache)
{
    crt_memset(cache, 0, 0x30);
    cache->color = 0x808080;
    cache->palette = 0xf;
}
