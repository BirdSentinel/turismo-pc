#ifdef VERSION_US
extern int g_gtmenu_us_power_before_part;

int get_power_before_part(void)
{
    return *(unsigned short *)&g_gtmenu_us_power_before_part;
}
#endif
