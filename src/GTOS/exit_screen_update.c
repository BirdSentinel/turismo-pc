extern char g_gtos_exit_fade_timer_eu[];

int exit_screen_update(void)
{
    if (--g_gtos_exit_fade_timer_eu[0] <= 0) {
        return 7;
    }
    return 0;
}
