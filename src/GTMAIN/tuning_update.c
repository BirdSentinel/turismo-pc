extern unsigned short g_gtmain_tuning_transition_timer[];

int tuning_update(void)
{
    int timer;

    timer = g_gtmain_tuning_transition_timer[0] - 1;
    g_gtmain_tuning_transition_timer[0] = timer;
    return -((short)timer <= 0) & 7;
}
