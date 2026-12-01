extern char g_gtmain_menu_transition_timer[];
extern int g_gtmain_menu_transition_phase;

int race_menu_root_init(void)
{
    *(char *)&g_gtmain_menu_transition_timer = 0x18;
    *(char *)&g_gtmain_menu_transition_phase = 0;
    return 0;
}
