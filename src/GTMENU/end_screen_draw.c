extern int g_gtmenu_end_screen_ot_cur;
void draw_end_screen_strips();

void end_screen_draw(void)
{
    draw_end_screen_strips(g_gtmenu_end_screen_ot_cur, 0, 0x3fe80000, 0xa);
}
