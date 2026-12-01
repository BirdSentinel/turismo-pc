typedef struct GlyphEntry {
    struct GlyphEntry *left, *right;
    unsigned short u, v, code;
    short pad;
} GlyphEntry;

typedef struct GlyphCache {
    unsigned char *pixels;
    int entry_pool;
    GlyphEntry *root, *next;
    short uBase;
    unsigned char vBase;
    char after_vbase_padding[9];
    short x, y, width, height;
    short color_palette_reserved[4];
    short stride;
} GlyphCache;

unsigned char *glyph_cache_lookup_gtos(GlyphCache *cache, unsigned short code, int *u, int *v)
{
    GlyphEntry *entry, *parent, *newEntry;
    unsigned int mask;
    unsigned short side;
    int uBase, y, x, height, vBase;
    register int width __asm__("$14");
    int nextX, nextY;

    side = 0;
    parent = 0;
    entry = cache->root;
    mask = 1;
    while (entry != 0) {
        if (code == entry->code) {
            *u = entry->u;
            *v = entry->v;
            return 0;
        }
        parent = entry;
        if ((side = code & mask) == 0)
            entry = entry->left;
        else
            entry = entry->right;
        mask <<= 1;
    }

    uBase = cache->uBase;
    nextY = cache->y;
    x = cache->x;
    width = cache->width;
    height = cache->height;
    vBase = cache->vBase;
    uBase &= 63;
    uBase <<= 2;
    y = nextY;
    nextX = x + 16;
    if (nextX > width || y + 16 > height) {
        *u = uBase;
        *v = vBase;
        return 0;
    }

    { register int fits __asm__("$2"); fits = nextX < width; if (!fits) {
        nextX = 0;
        nextY += 16;
    } }
    cache->x = nextX;
    cache->y = nextY;
    *u = x + uBase;
    *v = y + vBase;
    newEntry = cache->next;
    cache->next = newEntry + 1;
    if (parent == 0)
        cache->root = newEntry;
    else if (side == 0)
        parent->left = newEntry;
    else
        parent->right = newEntry;
    newEntry->u = x + uBase;
    newEntry->left = 0;
    newEntry->right = 0;
    newEntry->code = code;
    newEntry->v = y + vBase;
    return cache->pixels + (x >> 1) + (y * cache->stride << 2);
}
