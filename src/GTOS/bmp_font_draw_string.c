/* String drawing in the shell's bitmap font. */
extern char g_gtos_font_state[];
int font_state_draw_string();

int bmp_font_draw_string(int ot, int x, int y, int str)
{
    return font_state_draw_string(g_gtos_font_state, ot, x, y, str);
}
