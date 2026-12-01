#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char g_jp_str_80092A40[];
#endif
extern char k_gtmain_license_result_medal_palettes[];
extern char g_gtmain_car_staging_buf_1[];
extern char g_gtmain_quick_menu_state[];
#if defined(VERSION_US)
extern char g_gtmain_str_press_any_button[];
#elif defined(VERSION_EU)
extern char g_gtmain_eu_str_press_any_button[];
#endif
int menu_pulse_color();
void draw_license_header();
void draw_sliding_title();
void spin_object_draw(int arg0, int x, int y, int arg3, int arg4, int arg5, int arg6, unsigned short arg7, int arg8, unsigned short arg9, int arg10, int arg11, int arg12);
int font_set_face();
void font_set_mode();
int font_set_tint();
int font_string_width();
int font_print_string();

/* The license result screen's draw: its header, then the sliding test title, the
   press-any-button prompt and the spinning car. */
int license_result_draw(int ot, int x, int y, int state, int fade)
{
    int v1;
    int v2;
    unsigned short v3;
    int v4;
    int width;
    unsigned char v6;
    int v8;
    int color;
    int text;
    int v11;
    int v12;
    int v13;

    int center = 160;

    v1 = ot;
    v2 = fade;
    draw_license_header(ot, x, y, v2);
    v4 = (int)g_gtmain_quick_menu_state;
    v3 = *(unsigned short *)(g_gtmain_quick_menu_state + 38);
    if ((unsigned char)((unsigned int)v3 < 0x1f) == 0) {
        char *row;
        unsigned char column;

        font_set_face(3);
        font_set_mode(0);
        width = font_string_width(3, *(int *)v4);
        row = k_gtmain_license_result_medal_palettes;
        v6 = *(volatile unsigned char *)(g_gtmain_quick_menu_state + 4);
        column = *(unsigned char *)(g_gtmain_quick_menu_state + 44);
        v8 = (row + 2 * (v6 & 3))[column];
        draw_sliding_title(v1, x - ((width >> 1) - center), y + 0x40, *(volatile int *)v4, v8, v2);
    }
    if ((unsigned char)((unsigned int)*(unsigned short *)(g_gtmain_quick_menu_state + 38) < 0x5a) == 0) {
        font_set_face(2);
        color = menu_pulse_color(v2 >> 1);
        font_set_tint(color);
#if defined(VERSION_US)
        text = (int)g_gtmain_str_press_any_button;
#elif defined(VERSION_EU)
        text = (int)g_gtmain_eu_str_press_any_button;
#else
        text = (int)g_jp_str_80092A40;
#endif
        font_print_string(v1, x - ((font_string_width(2, text) >> 1) - center), y + 0xcc, text);
    }
    v11 = *(char *)(g_gtmain_quick_menu_state + 9);
    if (v11 == 0) {
        v12 = *(char *)(g_gtmain_quick_menu_state + 4);
        if (v12 > 0) {
            v13 = v12 << 6;
            spin_object_draw((int)(g_gtmain_quick_menu_state + 60), v1, x + 0xa0, y + 0x69, 0x8000, (int)g_gtmain_car_staging_buf_1, 8, (v13 + 0x100 << 6 | 0x14) & 0xffff, 8, (v13 + 0x101 << 6 | 0x15) & 0xffff, 0x2e4, 0xc0, 0x60);
        }
    }
    return 0;
}
