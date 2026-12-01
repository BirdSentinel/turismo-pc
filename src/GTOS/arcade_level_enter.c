extern char g_gtos_arcade_difficulty_menu[];
void scroll_menu_reset_gtos();
void scroll_menu_set_selected();

int arcade_level_enter(void)
{
    int v1;

    v1 = (int)g_gtos_arcade_difficulty_menu;
    scroll_menu_reset_gtos(v1);
    scroll_menu_set_selected(v1, 1);
    return 0;
}
