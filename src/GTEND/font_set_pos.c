/* Moves the text origin to (x, y) and the mono cursor back to it. */
extern short g_gtend_font_origin_xy[];
extern short g_gtend_font_cursor_metrics[];

void font_set_pos(int x, int y)
{
    g_gtend_font_origin_xy[0] = x;
    g_gtend_font_origin_xy[1] = y;
    g_gtend_font_cursor_metrics[0] = 0;
}
