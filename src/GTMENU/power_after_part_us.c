#ifdef VERSION_US
extern int g_gtmenu_us_power_after_part;

int get_power_after_part(void)
{
    return *(unsigned short *)&g_gtmenu_us_power_after_part;
}
#endif
