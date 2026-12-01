extern short g_gtmain_finish_phase;
extern short g_gtmain_finish_phase_timer;
extern int frame_rate;

int start_max_speed_finish_gtmain(void)
{
    int count;

    count = frame_rate * 3;
    g_gtmain_finish_phase = 7;
    g_gtmain_finish_phase_timer = count;
    return count;
}
