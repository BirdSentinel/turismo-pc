#include "total_time.h"
#include "lap_time_list.h"

extern int g_gtmain_ot_cur_prio2_hud;
extern char g_gtmain_car_slots[];
void draw_meter();
void draw_lap_time_banner();
void draw_race_status_banner();
void draw_race_title_countdown();

void draw_license_test_hud(void)
{
    int v1;
    int v2;

    v1 = g_gtmain_ot_cur_prio2_hud;
    draw_race_title_countdown(v1, 0x44, -1);
#ifdef VERSION_EU
    draw_total_time(v1, 0x10, 0x08);
    draw_lap_time_list(v1, 0x10, 0x1e);
#else
    draw_total_time(v1, 0x10, 0x10);
    draw_lap_time_list(v1, 0x10, 0x26);
#endif
    draw_lap_time_banner();
    v2 = (int)g_gtmain_car_slots;
#ifdef VERSION_EU
    draw_meter(v1, 0xee, 0x9e, v2);
#else
    draw_meter(v1, 0xee, 0x96, v2);
#endif
    draw_race_status_banner(v1, 0x44, v2);
}
