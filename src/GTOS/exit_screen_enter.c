extern int g_gtos_root_transition_timer;

int exit_screen_enter(void)
{
    *(char *)&g_gtos_root_transition_timer = 0x18;
    return 0;
}
