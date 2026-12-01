extern short g_gtmain_finish_phase;
extern short g_gtmain_finish_phase_timer;
extern unsigned char g_gtmain_session_exit_code;

void special_event_finish_update(void)
{
    int step = g_gtmain_finish_phase;
    if (step >= 8) {
        return;
    }
    if (step < 6) {
        return;
    }
    {
        short count = g_gtmain_finish_phase_timer - 1;
        g_gtmain_finish_phase_timer = count;
        if (count == -1) {
            g_gtmain_session_exit_code = 3;
        }
    }
}
