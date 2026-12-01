
extern char *g_gtos_course_title_ptrs_normal[];
extern char *g_gtos_course_title_ptrs_hifi[];
extern unsigned char g_gtos_course_select_theme_color;
extern char k_gtos_jp_record_total_label[];
#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char k_gtos_jp_record_fastest_lap_label[];
#endif
extern signed char g_gtos_menu_cmd_mode;
extern char g_gtmain_arcade_records_bss[];
extern char g_gtos_arcade_tt_records[];
extern char g_gtos_arcade_hifi_records[];

int menu_palette_color();
int pack_gray_rgb();
void course_draw_record_row();
int draw_text_kerned();
void * add_draw_mode();
void * add_sprt();
void bmp_font_select();
void font_set_code();
void bmp_font_set_color();
int font_string_width_gtos();
int bmp_font_draw_string();

void course_draw_card(int ot, int x, int y, int fade, int idx, int drawFlag, int yOff, int parity)
{
    char *base;
    char *total_record;
    char *rec;
    int color;
    char *title;

    switch (g_gtos_menu_cmd_mode) {
    case 6:
        base = g_gtos_arcade_hifi_records + idx * 180;
        total_record = base + 20;
        rec = base;
        break;
    case 1:
        base = g_gtos_arcade_tt_records + idx * 180;
        total_record = base + 20;
        rec = base;
        break;
    default:
        base = g_gtmain_arcade_records_bss + idx * 40;
        total_record = base + 20;
        rec = base;
        break;
    }

    color = menu_palette_color(g_gtos_course_select_theme_color, fade);
    bmp_font_set_color(menu_palette_color(7, fade));
    bmp_font_select(1);
    font_set_code(0);

    if (g_gtos_menu_cmd_mode != 2) {
        int lx = x - 144;
        int y1 = y + 176;
        int y2 = y + 200;
#if defined(VERSION_US) || defined(VERSION_EU)
        char *lbl = k_gtos_jp_record_total_label;
        draw_text_kerned(ot, lx, y1, lbl, 0);
        draw_text_kerned(ot, lx, y2, lbl + 14, 0);
#else
        draw_text_kerned(ot, lx, y1, k_gtos_jp_record_total_label, 0);
        draw_text_kerned(ot, lx, y2, k_gtos_jp_record_fastest_lap_label, 0);
#endif
        course_draw_record_row(ot, x, y1, fade, total_record, color);
        course_draw_record_row(ot, x, y2, fade, rec, color);
    }

    bmp_font_select(2);
    bmp_font_set_color(pack_gray_rgb(fade));
    if (g_gtos_menu_cmd_mode == 6) {
        title = g_gtos_course_title_ptrs_hifi[idx];
    } else {
        title = g_gtos_course_title_ptrs_normal[idx];
    }
    bmp_font_draw_string(ot, x - (font_string_width_gtos(2, title) >> 1), y + 68, title);

    if (drawFlag != 0) {
        int b = fade & 0xff;
        int col = b | (b << 8) | (b << 16) | 0x01000000;
        int dy = yOff + 88;
        int xy = ((x - 16) & 0xffff) | ((y + dy) << 16);
        int sum = parity + idx;
        int p;
        __asm__("andi %0, %1, 1" : "=&r"(p) : "r"(sum));
        add_sprt(
            ot + 8,
            xy,
            ((p * 5) << 12) | ((((p * 16 + 896) >> 4) | 0x7dc0) << 16),
            0x005000a0,
            col);
        add_draw_mode(ot + 8, 570);
    }
}
