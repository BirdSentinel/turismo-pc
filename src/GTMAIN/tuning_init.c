extern unsigned short g_gtmain_tuning_transition_timer[];
extern unsigned char g_gtmain_tuning_active_flag;

int tuning_init(void)
{
    g_gtmain_tuning_active_flag = 1;
    g_gtmain_tuning_transition_timer[0] = 24;
    return 0;
}
