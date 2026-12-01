extern char g_gtmain_menu_transition_timer[];

int race_menu_exit_update(void)
{
    int v1;

    v1 = *(unsigned char *)g_gtmain_menu_transition_timer - 0x1;
    *(char *)g_gtmain_menu_transition_timer = v1;
    return 0 - (unsigned char)(v1 << 0x18 < 1) & 7;
}
