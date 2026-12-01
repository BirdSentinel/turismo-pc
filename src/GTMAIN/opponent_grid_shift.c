struct RaceEntryRecord {
    unsigned short f0;
    unsigned char f2;
    unsigned char f3;
    unsigned char pad[72];
};
extern struct RaceEntryRecord g_gtmain_race_entries[6];

void shift_opponent_grid_slots(int a0)
{
    struct RaceEntryRecord *base = g_gtmain_race_entries;
    int i;
    for (i = 1; i < 6; i++) {
        if (base[i].f3 >= a0) {
            base[i].f3++;
        }
    }
}
