extern int g_gtmain_best_total_record_ms;
extern int g_gtmain_new_total_record_flag;
extern char g_gtmain_hud_total_record_str[];
char *format_race_time();

void update_total_record(int time)
{
    int record;

    record = g_gtmain_best_total_record_ms;
    if (record == 0 || (unsigned char)((unsigned int)time < record) != 0) {
        g_gtmain_best_total_record_ms = time;
        format_race_time(g_gtmain_hud_total_record_str, time);
        *(char *)&g_gtmain_new_total_record_flag = 1;
    }
}
