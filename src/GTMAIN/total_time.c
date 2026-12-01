/* Raw and formatted total race time. */
#include "total_time.h"

extern int replay_mode;
extern char g_gtmain_car_staging_buf_1[];
char *format_race_time(char *, unsigned int);

void reset_total_time(void)
{
    if (replay_mode == 0) {
        set_total_time(-1);
    } else {
        format_race_time(&g_gtmain_car_staging_buf_1[0x1e000], total_time_ms);
    }
}

void set_total_time(int time_ms)
{
    if (replay_mode == 0) {
        total_time_ms = time_ms;
        format_race_time(&g_gtmain_car_staging_buf_1[0x1e000], time_ms);
    }
}
