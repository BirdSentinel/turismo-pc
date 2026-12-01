/* Maker select screen, Japan: draw handler for the maker menu. */
#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char g_gtos_maker_scroll_menu_jp[];
void scroll_menu_draw();

int maker_select_draw(int ot, int x, int y, int state, int brightness)
{
    scroll_menu_draw(ot, g_gtos_maker_scroll_menu_jp, x + 160, y + 60, state, brightness, 0, 0);
    return 0;
}
#endif
