/* Tune details screen: draws the six entry rows, in grid order once the grid is set. */
#include "race_entry.h"
extern int g_gtmain_pit_menu_status;
void tune_details_row_draw();

int tune_details_draw(int ot, int x, int y, int state, int shade)
{
    int row_y;
    int row;
    int entry;
    struct RaceEntry *entries;

    entries = g_gtmain_race_entries;
    row = 0;
    row_y = 0x30;
    do {
        entry = row;
        if (*(char *)&g_gtmain_pit_menu_status != 0) {
            entry = 0;
            for (; entry < 6; ++entry) {
                if ((unsigned char)entries[entry].grid_slot == row)
                    break;
            }
        }
        tune_details_row_draw(ot, x + 0x20, y + row_y, shade >> 1, entry, row);
        ++row;
        row_y += 0x1a;
    } while (row < 6);
    return 0;
}
