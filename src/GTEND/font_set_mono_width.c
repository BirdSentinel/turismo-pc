extern short g_gtend_font_cursor_metrics[];

static void font_set_mono_width(int width)
{
    g_gtend_font_cursor_metrics[1] = width;
}
