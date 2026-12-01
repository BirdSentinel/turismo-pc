extern char g_gtmain_flare_alloc_bitmap[];
extern char g_gtmain_flare_pool[];

void update_smoke_particles(void)
{
    typedef struct {
        char pad[16];
        int value;
        int before_phase_padding;
        unsigned short phase;
        unsigned short step;
        unsigned short decrement;
        unsigned short remaining;
    } Entry;

    Entry *entry;
    int i, j, bits;
    int amount;
    unsigned short phase, step, decrement, remaining;

    entry = ((Entry *)g_gtmain_flare_pool);
    i = 0;
    do {
        bits = ((int *)g_gtmain_flare_alloc_bitmap)[i >> 5];
        j = 0;
        do {
            if ((bits >> j & 1) != 0) {
                amount = entry->value;
                phase = entry->phase;
                step = entry->step;
                decrement = entry->decrement;
                entry->value = amount + 0x444;
                remaining = entry->remaining;
                entry->phase = phase + step;
                entry->remaining = remaining - decrement;
                if ((short)(remaining - decrement) < 0) {
                    bits &= ~(1 << j);
                }
            }
            ++j;
            ++entry;
        } while (j < 32);
        ((int *)g_gtmain_flare_alloc_bitmap)[i >> 5] = bits;
        i += 32;
    } while (i < 128);
}
