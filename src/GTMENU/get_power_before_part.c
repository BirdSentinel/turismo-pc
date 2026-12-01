#ifndef VERSION_US
extern int g_gtmenu_tune_stats_before;

int get_power_before_part(void)
{
    return *(unsigned short *)&g_gtmenu_tune_stats_before;
}
#endif
