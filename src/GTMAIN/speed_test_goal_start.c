extern short g_gtmain_finish_phase;
extern short g_gtmain_finish_phase_timer;
extern int frame_rate;

void start_speed_test_goal(void)
{
    g_gtmain_finish_phase = 6;
    g_gtmain_finish_phase_timer = frame_rate * 3;
}
