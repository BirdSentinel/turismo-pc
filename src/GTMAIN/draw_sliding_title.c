extern short g_gtmain_title_anim_countdown;
int menu_palette_color_gtmain();
int font_set_tint();
int font_print_string();

void draw_sliding_title(int ot, int x, int y, int text, int palette_idx, int brightness)
{
    int v1;
    int v2;
    int v3;
    int v4;
    int v5;
    int v6;

    v2 = g_gtmain_title_anim_countdown;
    v1 = brightness;
    v3 = v1 * v2;
    if (v3 < 0) {
        v3 += 7;
    }
    v4 = palette_idx;
    v5 = x + ((v2 << 3) + v2 << 1);
    v6 = menu_palette_color_gtmain(v4, v1 - (v3 >> 3) >> 1);
    font_set_tint(v6);
    font_print_string(ot, v5, y, text);
}
