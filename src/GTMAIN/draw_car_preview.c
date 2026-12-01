/* Menu preview of a car model from the current car table. */
#include "car_preview.h"

struct RaceEntryRecord {
    int f0;
    unsigned short f4;
    unsigned short f6;
    int f8;
    char pad[64];
};
extern struct RaceEntryRecord g_gtmain_race_entries[6];
void car_display_render(int, int, int, int, void *, int, unsigned short, int, unsigned short, int, int);

void draw_car_preview(int ot, int x, int y, int yaw, int projection, int car, int flags, int palette)
{
    struct RaceEntryRecord *tbl = g_gtmain_race_entries;
    struct RaceEntryRecord *e = &tbl[car];
    car_display_render(ot, x, y, yaw, (void *)e->f8, e->f6, e->f4 + (palette << 8), 6, 32723, projection, flags);
}
