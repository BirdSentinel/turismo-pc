extern int g_gtmenu_tune_stats_after;

int get_power_after_part(void)
{
    return *(unsigned short *)&g_gtmenu_tune_stats_after;
}
