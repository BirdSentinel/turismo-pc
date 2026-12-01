#ifdef VERSION_EU
extern int g_gtmain_race_clock_ticks;
extern int g_gtmain_eu_fps_mode;
extern int g_gtmain_eu_countdown_secs;

void race_clock_tick_eu(void)
{
    int v1;
    int v2;

    v1 = *(short *)&g_gtmain_eu_countdown_secs;
    if (v1 == 0) {
        if (g_gtmain_eu_fps_mode == 1) {
            v2 = g_gtmain_race_clock_ticks + 0x14;
        } else {
            v2 = g_gtmain_race_clock_ticks + 0x28;
        }
        g_gtmain_race_clock_ticks = v2;
    }
}
#endif
