typedef struct {
    short scroll_off;
    signed char idx[24];
    signed char alpha[24];
    short x[24];
    short y[24];
} MenuLayout;

extern char g_gtos_quick_arcade_menu_draw[];
extern unsigned char k_gtos_arcade_mode_palette_ids[7];
void draw_menu_background();
void draw_color_swatch(int, int, int, int, int);
void scroll_menu_draw(int, void *, int, int, int, int, int, int);

int arcade_top_draw(int ot, int x, int y, int state, int brightness)
{
    MenuLayout layout;
    int i;
    unsigned char *color;

    scroll_menu_draw(ot + 4, g_gtos_quick_arcade_menu_draw, x + 160, y + 56, state, brightness, 1, (int)&layout);
    color = k_gtos_arcade_mode_palette_ids;
    for (i = 0; ; i++) {
        int c;
        if (layout.idx[i] < 0)
            break;
        c = *color;
        draw_color_swatch(ot, x + 48, layout.y[i] + 5, c, brightness);
        color++;
    }
    brightness >>= 1;
    draw_menu_background(ot + 8, x, y, brightness, brightness, brightness);
    return 0;
}
