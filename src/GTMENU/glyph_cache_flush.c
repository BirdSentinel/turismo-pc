/* Upload the glyph cache's pixels to its VRAM rectangle and empty the cache. */
void DrawSync();
void LoadImage();

void glyph_cache_flush(int cache)
{
    int pool;

    DrawSync(0);
    LoadImage(cache + 0x10, *(int *)cache);
    pool = *(int *)(cache + 4);
    *(int *)(cache + 8) = 0;
    *(int *)(cache + 0x1c) = 0;
    *(int *)(cache + 0xc) = pool;
}
