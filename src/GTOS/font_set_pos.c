/* Bitmap font: sets where mono text starts and returns its cursor there. */
extern unsigned int g_gtos_font_origin_x;
extern short g_gtos_font_origin_y;
extern short g_gtos_font_cursor_x;

void font_set_pos(int x, int y)
{
    *(short *)&g_gtos_font_origin_x = x;
    g_gtos_font_origin_y = y;
    g_gtos_font_cursor_x = 0;
}
