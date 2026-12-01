#if defined(VERSION_US) || defined(VERSION_EU)
extern int g_gtmenu_pad1_input_enabled;

int get_racing_mod_color(void)
{
    int v1;

    v1 = *(char *)&g_gtmenu_pad1_input_enabled;
    return v1;
}
#else
extern int g_gtmenu_part_preview_livery_idx;

int get_racing_mod_color(void)
{
    int v1;

    v1 = *(char *)&g_gtmenu_part_preview_livery_idx;
    return v1;
}
#endif
