/* Glyph cache: uploads its pixels to VRAM and empties it (entry tree, node pool and cursor). */
int DrawSync();
int LoadImage();

int glyph_cache_flush_gtos(int cache)
{
    int pool;

    DrawSync(0);
    LoadImage(cache + 0x10, *(int *)cache);
    pool = *(int *)(cache + 4);
    *(int *)(cache + 8) = 0;
    *(int *)(cache + 0x1c) = 0;
    *(int *)(cache + 0xc) = pool;
    return pool;
}
