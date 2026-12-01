/* Clearing the new-fastest-lap mark and setting the fastest lap's text. */
extern int replay_mode;
extern int g_gtmain_best_lap_record_ms;
extern int g_gtmain_new_best_lap_flag;
extern char g_gtmain_car_staging_buf_1[];
int format_race_time();

void reset_fastest_lap(void)
{
    if (replay_mode != 1) {
        *(char *)&g_gtmain_new_best_lap_flag = 0;
    }
    format_race_time(&g_gtmain_car_staging_buf_1[0x1e020], g_gtmain_best_lap_record_ms);
}
