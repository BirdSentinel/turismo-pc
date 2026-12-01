#ifdef VERSION_EU
extern char g_gtmain_eu_tune_category_cursor[];
extern void *setup_help_pages[3];
extern char g_gtmain_eu_tune_sub_active[];
extern short g_gtmain_eu_player_car_id;
extern char g_gtmain_eu_str_tune_setup_help[];

int menu_palette_color_gtmain(int, int);
int menu_gray_color(int);
int draw_spaced_text(int, int, int, int, int);
void tune_help_text_draw(int, int, int, int, int);
int tune_setup_page(int);
void tune_icon_menu_draw();
void setup_page_draw();
int car_name_by_index(int);
void font_set_face(int);
void font_set_mode(int);
void font_set_tint(unsigned int);

int tune_screen_draw(int ot, int x, int y, int fb_y, int shade)
{
    int half;
    int list_y;
    char *entry;
    int selection;
    char *page;

    font_set_face(1);
    font_set_mode(0);
    half = shade >> 1;
    font_set_tint(menu_palette_color_gtmain(7, half));
    list_y = y + 0x38;
    draw_spaced_text(ot, x + 0x18, y + 0x28, car_name_by_index(g_gtmain_eu_player_car_id), 0);
    entry = g_gtmain_eu_tune_category_cursor + 13;
    selection = *entry;
    font_set_tint(menu_gray_color(half));
    font_set_face(2);
    font_set_mode(2);
    tune_icon_menu_draw(ot, entry - 13, x + 0x20, list_y, fb_y, shade, !g_gtmain_eu_tune_sub_active[0]);
    page = (char *)tune_setup_page(selection);
    setup_page_draw(ot, page, x + 0x40, list_y, fb_y, shade, g_gtmain_eu_tune_sub_active[0]);
    if (g_gtmain_eu_tune_sub_active[0]) {
        tune_help_text_draw(ot, (int)((char **)setup_help_pages[selection])[page[1]], x, y, shade);
    } else {
        tune_help_text_draw(ot, (int)g_gtmain_eu_str_tune_setup_help, x, y, shade);
    }
    return 0;
}
#endif
