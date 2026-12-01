#include "race_entry.h"

struct PlayerCarRecordView {
    unsigned short f0;
    unsigned char pad[94];
};
extern struct PlayerCarRecordView g_gtmain_player_car_records[];
extern short g_gtmain_player_car_ids[];
extern signed char g_gtmain_player_car_slot_meta[];
void setup_player_race_entry(int a0)
{
    unsigned short f0 = g_gtmain_player_car_records[a0].f0;
    struct RaceEntry *dst = &g_gtmain_race_entries[a0];
    int id = g_gtmain_player_car_ids[a0];
    int b = g_gtmain_player_car_slot_meta[a0 * 3];
    dst->id = id;
    dst->color = f0 >> 12;
    dst->grid_slot = b;
}
