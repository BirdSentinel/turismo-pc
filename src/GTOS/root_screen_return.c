extern int g_gtos_root_transition_timer;
extern int g_gtos_root_returning_flag;

int root_screen_return(void)
{
    *(char *)&g_gtos_root_returning_flag = 1;
    *(char *)&g_gtos_root_transition_timer = 0x18;
    return 0;
}
