/* Draws a string in the bitmap font. */
extern char g_gtmain_font_state[];
int font_render_string();

int font_print_string(int ot, int x, int y, int text)
{
    return font_render_string((int)g_gtmain_font_state, ot, x, y, text);
}
asm("\t.globl\tbmp_font_draw_string\nbmp_font_draw_string = font_print_string\n");
