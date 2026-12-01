extern short g_gtmain_finish_phase;
extern short g_gtmain_finish_phase_timer;
extern int frame_rate;

void time_attack_finish(void)
{
    int fps;

    fps = frame_rate;
    g_gtmain_finish_phase = 6;
    g_gtmain_finish_phase_timer = (fps << 3) - fps;
}
