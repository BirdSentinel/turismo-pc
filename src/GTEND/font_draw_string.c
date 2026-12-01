/* Credits font: draw string s at x, y into ordering table ot. */
extern char g_gtend_font[];
void font_render_string();

void font_draw_string(void *ot, int x, int y, char *s)
{
    font_render_string(g_gtend_font, ot, x, y, s);
}
