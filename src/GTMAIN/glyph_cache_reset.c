/* Clears a glyph cache's header and sets its default colour. */
#include "texture_cache.h"

int crt_memset();

void glyph_cache_reset(struct TextureCache *cache)
{
    crt_memset(cache, 0, 0x30);
    cache->color = 0x808080;
    cache->palette = 0xf;
}
asm("\t.globl\tglyph_cache_init_gtos\nglyph_cache_init_gtos = glyph_cache_reset\n");
