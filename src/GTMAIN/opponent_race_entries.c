#include "race_entry.h"

extern unsigned short g_gtmain_ai_car_packed_base[];

void setup_opponent_race_entries(void)
{
    unsigned long records = (unsigned long)g_gtmain_race_entries;
    int i;
    for (i = 1; i < 6; i++) {
        struct RaceEntry *dst = (struct RaceEntry *)(i * sizeof(struct RaceEntry) + records);
        dst->id = g_gtmain_ai_car_packed_base[i] & 0x1ff;
        dst->color = g_gtmain_ai_car_packed_base[i] >> 9;
        dst->grid_slot = i - 1;
    }
}
