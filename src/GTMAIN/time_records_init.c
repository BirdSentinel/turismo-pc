/* Init of the Records screen showing course times: the course grid over the Time Trial or GT HiFi records. */
#include "quick_menu.h"

struct RecordsTabBarItem {
    unsigned char f0;
    unsigned char pad[11];
};
struct TimeRecordsWork {
    int lead_reserved;
    void *records;
    unsigned char pad[520 - 8];
    struct RecordsTabBarItem items[21];
};
struct TimeRecordsGridMenu {
    unsigned char count;
    unsigned char f1;
    unsigned char pad[6];
    struct RecordsTabBarItem *items;
    unsigned char f0c;
    unsigned char f0d;
};
extern struct TimeRecordsWork g_gtmain_menu_work_area;
extern struct TimeRecordsGridMenu g_gtmain_records_course_grid_state;
extern unsigned char g_gtmain_course_time_records_primary[];
extern unsigned char g_gtmain_course_time_records_secondary[];
void tab_bar_reset();

int time_records_init(void)
{
    int count = 21;
    int i;
    struct QuickMenuState *state = &g_gtmain_quick_menu_state;
    struct TimeRecordsWork *work = &g_gtmain_menu_work_area;
    struct TimeRecordsGridMenu *menu = &g_gtmain_records_course_grid_state;
    work->records = g_gtmain_course_time_records_primary;
    if (state->kind == 9) {
#if defined(VERSION_US) || defined(VERSION_EU)
        count = 3;
#else
        count = 6;
#endif
        work->records = g_gtmain_course_time_records_secondary;
    }
    for (i = 0; i < count; i++) {
        work->items[i].f0 = 3;
    }
    tab_bar_reset(menu);
    menu->items = work->items;
    menu->count = count;
    menu->f1 = state->course;
    menu->f0d = state->course;
    return 0;
}
