#ifdef VERSION_EU
extern int g_gtmenu_eu_power_after_part;

int get_power_after_part(void)
{
    return *(unsigned short *)&g_gtmenu_eu_power_after_part;
}
#endif
