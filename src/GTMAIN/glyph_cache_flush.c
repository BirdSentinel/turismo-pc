/* Uploads a glyph cache's pixels to its VRAM area and empties the cache. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

struct GlyphEntry;

struct GlyphCache {
    u_long *pixels;
    struct GlyphEntry *entries;
    struct GlyphEntry *root;
    struct GlyphEntry *next;        /* the next free entry */
    RECT area;
    int vram_texture;
    int cell;                       /* x and y, as shorts, of the next free cell */
};

void glyph_cache_flush(struct GlyphCache *cache)
{
    struct GlyphEntry *entries;

    DrawSync(0);
    LoadImage(&cache->area, cache->pixels);
    entries = cache->entries;
    cache->root = 0;
    cache->cell = 0;
    cache->next = entries;
}
asm("\t.globl\tglyph_cache_flush_gtos\nglyph_cache_flush_gtos = glyph_cache_flush\n");
