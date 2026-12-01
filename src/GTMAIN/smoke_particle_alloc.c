extern int frame_rate_mode;
extern int g_gtmain_flare_alloc_bitmap[4];
extern char g_gtmain_flare_pool[];

char *alloc_smoke_particle(void)
{
    int base, bit;
    if (frame_rate_mode < 2) {
        return 0;
    }
    for (base = 0; base < 128; base += 32) {
        int mask = g_gtmain_flare_alloc_bitmap[base >> 5];
        for (bit = 0; bit < 32; bit++) {
            if (((mask >> bit) & 1) == 0) {
                g_gtmain_flare_alloc_bitmap[base >> 5] = mask | (1 << bit);
                return g_gtmain_flare_pool + ((base + bit) << 5);
            }
        }
    }
    return 0;
}
