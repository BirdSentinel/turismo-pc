extern char g_gtmain_menu_xa_bgm_active[];
void xa_stop(int);

void menu_bgm_stop(void)
{
    *(char *)&g_gtmain_menu_xa_bgm_active = 0;
    xa_stop(1);
}
