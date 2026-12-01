extern char g_gtmain_menu_transition_timer[];
extern int g_gtmain_menu_transition_phase;

int race_menu_root_exit(void)
{
    *(char *)&g_gtmain_menu_transition_phase = 1;
    *(char *)&g_gtmain_menu_transition_timer = 0x18;
    return 0;
}
