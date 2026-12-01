#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char g_jp_str_80092B28[];
#endif
void draw_text_slide_in();
void format_credit_amount();
int fixed_number_text_width();
int font_set_face();
int font_string_width();

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_loc_string_block[];
#endif

/* Draws a money amount and its g_jp_str_80092B28unit, centred on x + 160. */
void draw_credit_amount(int ctx, int x, int y, int color, int brightness, int amount, int width, int dy, int frames)
{
    char digits[32];
    int digits_w;
    const char *unit;
    int unit_w;
    int half;
    int left;
    int line_y;
    int right;

    font_set_face(3);
    format_credit_amount(amount, digits);
    digits_w = fixed_number_text_width(3, digits);
#if defined(VERSION_US) || defined(VERSION_EU)
    unit = g_gtmain_loc_string_block + 0xa36;
#else
    unit = g_jp_str_80092B28;
#endif
    unit_w = font_string_width(3, unit) + 8;
    half = (width + unit_w) >> 1;
    left = half + 160;
    line_y = y + dy;
    draw_text_slide_in(ctx, x + left - digits_w, line_y, digits, -1, brightness, frames);
    right = half - 160;
    draw_text_slide_in(ctx, x - right, line_y, unit, color, brightness, frames);
}
