/* Keeping the race's fastest lap: its time, its text and the new-record mark. */
extern int g_gtmain_best_lap_record_ms;
extern int g_gtmain_new_best_lap_flag;
extern char g_gtmain_hud_fastest_lap_str[];
int format_race_time();

void update_fastest_lap(int time)
{
    int record;

    record = g_gtmain_best_lap_record_ms;
    if (record == 0 || (unsigned char)((unsigned int)time < record) != 0) {
        g_gtmain_best_lap_record_ms = time;
        format_race_time((int)g_gtmain_hud_fastest_lap_str, time);
        *(char *)&g_gtmain_new_best_lap_flag = 1;
    }
}
