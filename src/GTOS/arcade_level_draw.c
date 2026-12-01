/* Arcade difficulty screen: draw handler for the difficulty menu over a dimmed background. */
extern char g_gtos_arcade_difficulty_menu[];
void draw_menu_background();
void scroll_menu_draw();

int arcade_level_draw(int ot, int x, int y, int state, int brightness)
{
    int layout[38];

    scroll_menu_draw(ot + 4, g_gtos_arcade_difficulty_menu, x + 160, y + 88, state, brightness, 1, layout);
    brightness >>= 1;
    draw_menu_background(ot + 8, x, y, brightness, brightness, brightness);
    return 0;
}
