#ifndef GTMAIN_RACE_ENTRY_H
#define GTMAIN_RACE_ENTRY_H

/* The race's 76-byte per-car entries, one per car on the grid. */
struct RaceEntry {
    short id;
    unsigned char color;
    signed char grid_slot;
    unsigned char pad[72];
};

extern struct RaceEntry g_gtmain_race_entries[];

#endif
