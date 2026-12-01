#ifdef VERSION_US
struct TuneCursorHeader;
extern struct TuneCursorHeader g_gtmain_change_parts_group_cursor;
extern char **k_gtmain_tune_group_help_tables[];
extern char g_gtmain_us_tune_sub_active[];
extern short g_gtmain_us_player_car_id;
extern char g_gtmain_us_str_change_parts_help[];

int menu_palette_color_gtmain(int, int);
int menu_gray_color(int);
int draw_spaced_text(int, int, int, int, int);
void tune_help_text_draw(int, int, int, int, int);
int tune_group_menu(int);
void tune_icon_menu_draw();
void setup_page_draw();
int car_name_by_index(int);
void font_set_face(int);
void font_set_mode(int);
void font_set_tint(unsigned int);

int tune_part_summary_draw(int ot, int x, int y, int state, int shade)
{
    int half;
    int list_y;
    char *entry;
    int selection;
    char *group;

    font_set_face(1);
    font_set_mode(0);
    half = shade >> 1;
    font_set_tint(menu_palette_color_gtmain(7, half));
    list_y = y + 0x38;
    draw_spaced_text(ot, x + 0x18, y + 0x28, car_name_by_index(g_gtmain_us_player_car_id), 0);
    entry = (char *)&g_gtmain_change_parts_group_cursor + 13;
    selection = *entry;
    font_set_tint(menu_gray_color(half));
    font_set_face(2);
    font_set_mode(2);
    tune_icon_menu_draw(ot, entry - 13, x + 0x20, list_y, state, shade, !g_gtmain_us_tune_sub_active[0]);
    group = (char *)tune_group_menu(selection);
    setup_page_draw(ot, group, x + 0x40, list_y, state, shade, g_gtmain_us_tune_sub_active[0]);
    if (g_gtmain_us_tune_sub_active[0]) {
        tune_help_text_draw(ot, (int)k_gtmain_tune_group_help_tables[selection][group[1]], x, y, shade);
    } else {
        tune_help_text_draw(ot, (int)g_gtmain_us_str_change_parts_help, x, y, shade);
    }
    return 0;
}
#endif
