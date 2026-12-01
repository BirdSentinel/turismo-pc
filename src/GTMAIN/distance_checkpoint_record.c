#include "car_physics.h"
#include "lap_times.h"

extern short g_gtmain_lap_banner_style_idx;
extern short lap_time_display_frames;
extern char g_gtmain_lap_time_text_buf[];
extern char g_gtmain_car_slots[];
extern char g_gtmain_dist_checkpoint_times[];
extern int frame_rate;
extern unsigned char g_gtmain_active_event_kind;
extern int g_gtmain_active_stage_phase;
void start_speed_test_goal(void);
void update_total_record(int time);
void car_mark_finished();
char *format_race_time(char *text, unsigned int value);

void record_distance_checkpoint(int player, int index, int value)
{
    int showTime;
    CarSlot *entry;
    int mode;
    int update;
    int scale;

    if (player == 0) {
        *(int *)(g_gtmain_dist_checkpoint_times + index * 4) = value;
        if (g_gtmain_active_event_kind == 5) {
            showTime = 0;
            entry = (CarSlot *)g_gtmain_car_slots;
            mode = *(unsigned char *)&g_gtmain_active_stage_phase;
            update = 0;
            switch (index) {
            case 4:
                if (mode == 1)
                    update = 1;
                /* fall through */
            case 3:
                if (mode == 0)
                    update = 1;
                /* fall through */
            case 2:
                showTime = 1;
                break;
            }
            if (update) {
                entry->finish_time = value;
                add_lap_time(value);
                update_total_record(value);
                start_speed_test_goal();
                car_mark_finished(&entry->phys);
            } else if (showTime) {
                format_race_time(g_gtmain_lap_time_text_buf, value);
                scale = frame_rate;
                g_gtmain_lap_banner_style_idx = 0;
                lap_time_display_frames = scale * 3;
            }
        }
    }
}
