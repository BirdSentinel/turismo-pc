extern unsigned char g_gtmain_session_exit_code;
extern short g_gtmain_finish_phase;
extern short g_gtmain_finish_phase_timer;

void time_attack_finish_update(void)
{
    int state;
    int count;

    state = g_gtmain_finish_phase;
    count = g_gtmain_finish_phase_timer;
    if (state == 6) {
        count--;
        if (count == 0) {
            g_gtmain_session_exit_code = 2;
        }
    }
    g_gtmain_finish_phase_timer = count;
}
