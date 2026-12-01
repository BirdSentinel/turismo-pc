extern char *k_gtmain_course_name_table[];
extern char *k_gtmain_hifi_course_name_table[];
extern char g_gtmain_str_total_time_2[];
extern signed char g_gtmain_quick_menu_kind;
char *strip_arcade_course_prefix();
int menu_palette_color_gtmain();
int menu_pulse_channel_gtmain();
void draw_record_time();
int draw_spaced_text();
int font_text_width_spaced_gtos_us();
void font_set_face();
void font_set_mode();
void font_set_tint();
int find_course_by_name();
int course_name_by_index();

void draw_course_times(int layer, int x, int y, int fade, int course, char *records, int selected)
{
    int idx;
    char *name;
    int half;
    char *record;

    idx = course; /* kept: the plain form compiles differently; cause not established */
    name = k_gtmain_course_name_table[idx];
    font_set_mode(2);
    font_set_face(2);
    half = fade >> 1;
    if (g_gtmain_quick_menu_kind == 9) {
        name = k_gtmain_hifi_course_name_table[idx];
    }
    font_set_tint(menu_palette_color_gtmain(3, half));
    if (selected) {
        font_set_tint(menu_palette_color_gtmain(6, menu_pulse_channel_gtmain(0, half)));
    }
    name = strip_arcade_course_prefix(course_name_by_index(find_course_by_name(name)));
    draw_spaced_text(layer, x - (font_text_width_spaced_gtos_us(2, name, 0) >> 1), y + 0x30, name, 0);
    record = records + idx * 56;
    draw_record_time(layer, x, y + 0x68, fade, record + 0x1c, g_gtmain_str_total_time_2, 4);
    draw_record_time(layer, x, y + 0xb0, fade, record, g_gtmain_str_total_time_2 + 13, 0);
}
