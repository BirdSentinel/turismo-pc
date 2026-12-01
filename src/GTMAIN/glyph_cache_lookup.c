/* Finds a character's 16x16 cell in the glyph cache, a binary tree keyed on the code's bits;
 * a new code takes the next free cell and gets back the pixels to rasterize there. */

typedef struct GlyphNode {
    struct GlyphNode *left;
    struct GlyphNode *right;
    unsigned short u;
    unsigned short v;
    unsigned short code;
    unsigned short pad;
} GlyphNode;

typedef struct MenuGlyphCache {
    int pixels;
    int entry_pool;
    GlyphNode *root;
    GlyphNode *next;
    short uBase;
    unsigned char vBase;
    unsigned char after_vbase_padding;
    int vram_area_size;
    int texture;
    short x;
    short y;
    short width;
    short height;
    int color;
    int clut_palette;
    short stride;
} MenuGlyphCache;

/* Returns 0 when the code is cached or the cache is full. */
int glyph_cache_lookup(MenuGlyphCache *cache, unsigned short code, int *pu, int *pv)
{
    unsigned short branch;
    GlyphNode *parent;
    GlyphNode *node;
    GlyphNode *added;
    unsigned short bit;
    int u_base, x, y, width, height, v_base, next_x, next_y;

    branch = 0;
    parent = 0;
    node = cache->root;
    bit = 1;
    while (node != 0) {
        if (code == node->code) {
            *pu = node->u;
            *pv = node->v;
            return 0;
        }
        parent = node;
        if ((branch = code & bit) == 0) node = node->left; else node = node->right;
        bit <<= 1;
    }
    u_base = cache->uBase;
    next_y = cache->y;
    x = cache->x;
    width = cache->width;
    height = cache->height;
    v_base = cache->vBase;
    v_base &= 0xff;
    y = next_y;
    u_base = (u_base & 0x3f) << 2;
    next_x = x + 16;
    if (next_x > width || y + 16 > height) {
        *pu = u_base;
        *pv = v_base;
        return 0;
    }
    if (next_x >= width) {
        next_x = 0;
        next_y += 16;
    }
    cache->x = next_x;
    cache->y = next_y;
    *pu = x + u_base;
    *pv = y + v_base;
    added = cache->next;
    cache->next = added + 1;
    if (parent == 0) cache->root = added; else if (branch == 0) parent->left = added; else parent->right = added;
    added->u = x + u_base;
    added->left = 0;
    added->right = 0;
    added->code = code;
    added->v = y + v_base;
    return (x >> 1) + cache->pixels + y * cache->stride * 4;
}
