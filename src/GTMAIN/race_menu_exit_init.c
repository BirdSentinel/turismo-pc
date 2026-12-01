extern char g_gtmain_menu_transition_timer[];

int race_menu_exit_init(void)
{
    *(char *)&g_gtmain_menu_transition_timer = 0x18;
    return 0;
}
