extern int g_gtmain_license_ui_phase;
extern char g_gtmain_license_ui_choice;
extern int g_gtmain_license_ui_choice_count;
extern int replay_mode;
extern short g_gtmain_finish_phase;
extern int g_gtmain_active_event_kind;

void begin_license_briefing(void)
{
    if (*(unsigned char *)&g_gtmain_active_event_kind == 4 && replay_mode != 1) {
        *(short *)&g_gtmain_finish_phase = 1;
        *(char *)&g_gtmain_license_ui_phase = 7;
        *(char *)&g_gtmain_license_ui_choice = 0;
        *(char *)&g_gtmain_license_ui_choice_count = 2;
    }
}
