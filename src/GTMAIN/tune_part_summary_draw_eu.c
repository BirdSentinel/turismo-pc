/* Change parts screen: the part group list, the chosen group and its help line. */
#ifdef VERSION_EU
struct TuneCursorHeader;
extern struct TuneCursorHeader g_gtmain_change_parts_group_cursor;
extern char **k_gtmain_tune_group_help_tables[];
extern char g_gtmain_eu_tune_sub_active[];
extern short g_gtmain_eu_player_car_id;
extern char g_gtmain_eu_str_change_parts_help[];
int menu_palette_color_gtmain();
int menu_gray_color();
int draw_spaced_text();
void tune_help_text_draw();
int tune_group_menu();
void tune_icon_menu_draw();
void setup_page_draw();
int car_name_by_index();
int font_set_face();
void font_set_mode();
int font_set_tint();

int tune_part_summary_draw(int ot, int x, int y, int phase, int shade)
{
    int half;
    int title_color;
    int label_id;
    int list_y;
    int label;
    char *entry;
    int selection;
    int list_color;
    char *state;
    int picking;
    int group;
    int in_group;
    char group_shown;

    font_set_face(1);
    font_set_mode(0);
    half = shade >> 1;
    title_color = menu_palette_color_gtmain(7, half);
    font_set_tint(title_color);
    label_id = g_gtmain_eu_player_car_id;
    list_y = y + 0x38;
    label = car_name_by_index(label_id);
    draw_spaced_text(ot, x + 0x18, y + 0x28, label, 0);
    entry = (char *)&g_gtmain_change_parts_group_cursor + 13;
    selection = *entry;
    list_color = menu_gray_color(half);
    font_set_tint(list_color);
    font_set_face(2);
    font_set_mode(2);
    state = g_gtmain_eu_tune_sub_active;
    picking = *state == 0;
    tune_icon_menu_draw(ot, entry - 13, x + 0x20, list_y, phase, shade, picking);
    group = tune_group_menu(selection);
    in_group = *state;
    setup_page_draw(ot, group, x + 0x40, list_y, phase, shade, in_group);
    group_shown = *state;

    if (group_shown) {
        tune_help_text_draw(ot, (int)k_gtmain_tune_group_help_tables[selection][((char *)group)[1]], x, y, shade);
    } else {
        tune_help_text_draw(ot, (int)g_gtmain_eu_str_change_parts_help, x, y, shade);
    }
    return 0;
}
#endif
