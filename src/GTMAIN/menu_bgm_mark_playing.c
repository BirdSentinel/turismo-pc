extern char g_gtmain_menu_xa_bgm_active[];

void menu_bgm_mark_playing(void)
{
    *(char *)&g_gtmain_menu_xa_bgm_active = 1;
}
