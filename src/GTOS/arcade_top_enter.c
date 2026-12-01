extern char g_gtos_quick_arcade_menu_draw[];
void arcade_xa_start();
void scroll_menu_reset_gtos();

int arcade_top_enter(void)
{
    arcade_xa_start();
    scroll_menu_reset_gtos((int)g_gtos_quick_arcade_menu_draw);
    return 0;
}
