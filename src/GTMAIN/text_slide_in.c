#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char g_jp_str_80092F50[];
extern char g_jp_str_80092F54[];
extern char g_jp_str_80092F58[];
extern char g_jp_str_80092F5C[];
extern char g_jp_str_80092F60[];
extern char g_jp_str_80092F64[];
extern char g_jp_str_80092F68[];
char *g_gtmain_jp_prize_rank_ptrs[] = {
    g_jp_str_80092F50, g_jp_str_80092F54, g_jp_str_80092F58, g_jp_str_80092F5C,
    g_jp_str_80092F60, g_jp_str_80092F64, g_jp_str_80092F68,
};
#endif

extern char credit_amount_colors[];
extern unsigned char g_gtmain_prize_credit_color_index;
int menu_palette_color_gtmain();
void draw_fixed_number_text();
void font_set_tint();
int font_print_string();

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_ordinal_1st_base[];
char *g_gtmain_west_prize_rank_ptrs[7] = {
    g_gtmain_str_ordinal_1st_base, g_gtmain_str_ordinal_1st_base + 4, g_gtmain_str_ordinal_1st_base + 8, g_gtmain_str_ordinal_1st_base + 12,
    g_gtmain_str_ordinal_1st_base + 16, g_gtmain_str_ordinal_1st_base + 20, g_gtmain_str_ordinal_1st_base + 24,
};
char credit_amount_colors[4] = { 2, 3, 2, 2 };
asm("\t.globl k_gtmain_west_credit_color_ids\nk_gtmain_west_credit_color_ids = credit_amount_colors\n");
#else
char credit_amount_colors[4] = {
    0,
#if defined(VERSION_US) || defined(VERSION_EU)
    1,
#else
    0,
#endif
    2, 3,
};
#endif

/*
 * Draws text in a palette colour, brightening and sliding 144 px left into place
 * over its first 8 frames; a negative colour draws a credit amount's digits.
 */
void draw_text_slide_in(int ctx, int x, int y, char *text, int color, int brightness, int frames)
{
    int remaining;
    int level;
    int slid_x;

    if (frames > 8) {
        frames = 8;
    }
    remaining = 8 - frames;
    level = (brightness - brightness * remaining / 8) >> 1;
    slid_x = x + remaining * 18;
    if (color < 0) {
        font_set_tint(menu_palette_color_gtmain(credit_amount_colors[g_gtmain_prize_credit_color_index], level));
        draw_fixed_number_text(ctx, slid_x, y, text, 3);
    } else {
        font_set_tint(menu_palette_color_gtmain(color, level));
        font_print_string(ctx, slid_x, y, text);
    }
}
