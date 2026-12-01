extern int g_gtmain_us_finish_phase;
extern int g_gtmain_us_finish_phase_timer;
extern int frame_rate;

void time_attack_finish(void)
{
    int fps;

    fps = frame_rate;
    *(short *)&g_gtmain_us_finish_phase = 6;
    *(short *)&g_gtmain_us_finish_phase_timer = fps << 3;
}
