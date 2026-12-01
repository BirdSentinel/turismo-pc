/* Moves the font's cursor to x, y and restarts the pen at the cursor. */
extern short g_gtmain_font_cursor_xy;
extern short g_gtmain_font_cursor_y;
extern short g_gtmain_font_pen_x;

void font_set_pos(int x, int y)
{
    g_gtmain_font_cursor_xy = x;
    g_gtmain_font_cursor_y = y;
    g_gtmain_font_pen_x = 0;
}
