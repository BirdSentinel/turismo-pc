extern int g_gtmain_session_exit_code;
extern short g_gtmain_finish_phase;

void license_screen_exit(void)
{
    switch (g_gtmain_finish_phase) {
    case 1:
        *(char *)&g_gtmain_session_exit_code = 6;
        break;
    case 2:
        g_gtmain_finish_phase = 1;
        break;
    }
}
