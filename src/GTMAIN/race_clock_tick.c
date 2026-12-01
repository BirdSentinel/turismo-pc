#ifndef VERSION_EU
extern int g_gtmain_race_clock_ticks;
extern int frame_rate_mode;
extern short start_countdown_seconds;

void race_clock_tick(void)
{
    int v1;
    int v2;

    v1 = start_countdown_seconds;
    if (v1 == 0) {
        if (frame_rate_mode == 1) {
            v2 = g_gtmain_race_clock_ticks + 0x32;
        } else {
            v2 = g_gtmain_race_clock_ticks + 0x64;
        }
        g_gtmain_race_clock_ticks = v2;
    }
}
#endif

int g_gtmain_race_clock_ticks = 0;
