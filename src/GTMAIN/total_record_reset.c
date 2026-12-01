extern int replay_mode;
extern int g_gtmain_best_total_record_ms;
extern int g_gtmain_new_total_record_flag;
extern char g_gtmain_car_staging_buf_1[];
char *format_race_time();

void reset_total_record(void)
{
    if (replay_mode != 1) {
        *(char *)&g_gtmain_new_total_record_flag = 0;
    }
    format_race_time(&g_gtmain_car_staging_buf_1[0x1e010], g_gtmain_best_total_record_ms);
}
