/* Tune screen (North America): the setup list, the chosen page and its help line. */
#ifdef VERSION_US
extern char g_gtmain_us_tune_category_index[];
extern int *g_gtmain_us_setup_help_pages[];
extern char g_gtmain_us_tune_sub_active[];
extern short g_gtmain_us_player_car_id;
extern char g_gtmain_us_str_tune_setup_help[];
int menu_palette_color_gtmain();
int menu_gray_color();
int draw_spaced_text();
void tune_help_text_draw();
int tune_setup_page();
void tune_icon_menu_draw();
void setup_page_draw();
int car_name_by_index();
void font_set_face();
void font_set_mode();
void font_set_tint();

int tune_screen_draw(int ot, int x, int y, int fb_y, int shade)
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
    int page;
    int in_page;
    char page_shown;

    font_set_face(1);
    font_set_mode(0);
    half = shade >> 1;
    title_color = menu_palette_color_gtmain(7, half);
    font_set_tint(title_color);
    label_id = g_gtmain_us_player_car_id;
    list_y = y + 0x38;
    label = car_name_by_index(label_id);
    draw_spaced_text(ot, x + 0x18, y + 0x28, label, 0);
    entry = g_gtmain_us_tune_category_index;
    selection = *entry;
    list_color = menu_gray_color(half);
    font_set_tint(list_color);
    font_set_face(2);
    font_set_mode(2);
    state = g_gtmain_us_tune_sub_active;
    picking = *state == 0;
    tune_icon_menu_draw(ot, entry - 13, x + 0x20, list_y, fb_y, shade, picking);
    page = tune_setup_page(selection);
    in_page = *state;
    setup_page_draw(ot, page, x + 0x40, list_y, fb_y, shade, in_page);
    page_shown = *state;

    if (page_shown) {
        tune_help_text_draw(ot, g_gtmain_us_setup_help_pages[selection][((char *)page)[1]], x, y, shade);
    } else {
        tune_help_text_draw(ot, (int)g_gtmain_us_str_tune_setup_help, x, y, shade);
    }
    return 0;
}
#endif
