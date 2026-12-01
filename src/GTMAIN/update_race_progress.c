#include "course_data.h"
#include "race_gap.h"

extern short g_gtmain_active_car_count;
extern signed char g_gtmain_cars_by_rank[];
extern int g_gtmain_gap_sector_times[][6];
extern int g_gtmain_gap_sector_write_cnt[];
extern int g_gtmain_gap_sector_read_idx[];
extern int g_gtmain_gap_sector_car_ids[][6];
void car_update_progress();
void race_on_lead_car_noop();
void race_on_last_car_noop();
void race_on_trailing_car_noop();
void race_on_gap_ahead_noop();
void race_on_gap_behind_noop();

void update_race_progress(int car_slots)
{
    int i;
    int j;
    int obj;
    int pos;

    for (i = 0; i < g_gtmain_active_car_count; i++) {
        car_update_progress(car_slots + g_gtmain_cars_by_rank[i] * 3380 + 40, g_gtmain_cars_by_rank[i]);
    }
    for (i = 0; i < g_gtmain_course_data_ptr->gap_point_count + 1; i++) {
        if (g_gtmain_gap_sector_read_idx[i] != g_gtmain_gap_sector_write_cnt[i]) {
            for (j = g_gtmain_gap_sector_read_idx[i]; j < g_gtmain_gap_sector_write_cnt[i]; j++) {
                obj = g_gtmain_gap_sector_car_ids[i][j];
#if defined(VERSION_US) || defined(VERSION_EU)
                if (j != 0) {
                    pos = g_gtmain_gap_sector_times[i][j];
                    race_set_gap(obj, pos - g_gtmain_gap_sector_times[i][0]);
                }
#else
                if (j == 0) {
                    race_on_lead_car_noop(obj);
                    race_on_trailing_car_noop(obj);
                } else {
                    pos = g_gtmain_gap_sector_times[i][j];
                    race_set_gap(obj, pos - g_gtmain_gap_sector_times[i][0]);
                    race_on_gap_ahead_noop(obj, pos - g_gtmain_gap_sector_times[i][j - 1]);
                    if (j == g_gtmain_active_car_count - 1) {
                        race_on_last_car_noop(obj);
                    } else {
                        race_on_trailing_car_noop(obj);
                    }
                    race_on_gap_behind_noop(g_gtmain_gap_sector_car_ids[i][j - 1], g_gtmain_gap_sector_times[i][j - 1] - pos);
                }
#endif
            }
            g_gtmain_gap_sector_read_idx[i] = g_gtmain_gap_sector_write_cnt[i];
        }
    }
}
