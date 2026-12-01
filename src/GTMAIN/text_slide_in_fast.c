int menu_palette_color_gtmain();
int font_set_tint();
int font_print_string();
int draw_spaced_text();

/*
 * Draws text in a palette colour, brightening and sliding 144 px left into place
 * over its first 6 frames.
 */
void draw_text_slide_in_fast(int ctx, int x, int y, char *text, int brightness, int frames, int color)
{
    int remaining;
    int slid_x;
    int rgb;

    remaining = frames;
    if (remaining > 6) {
        remaining = 6;
    }
    remaining = 6 - remaining;
    slid_x = x + remaining * 24;
    rgb = menu_palette_color_gtmain(color, (brightness - brightness * remaining / 6) >> 1);
    font_set_tint(rgb);
#if defined(VERSION_US) || defined(VERSION_EU)
    draw_spaced_text(ctx, slid_x, y, text, 0);
#else
    font_print_string(ctx, slid_x, y, text);
#endif
}
