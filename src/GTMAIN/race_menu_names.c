/* Car and course labels above the race menu. */

extern unsigned char current_course;
extern short g_gtmain_player_car_ids[];
char *strip_arcade_course_prefix(char *);
int menu_palette_color_gtmain(int, int);
int draw_spaced_text(int, int, int, int, int);
int font_text_width_spaced_gtos_us(int, int, int);
int car_name_by_index(int);
void font_set_face(int);
void font_set_mode(int);
void font_set_tint(unsigned int);
int course_name_by_index(int);

void draw_race_menu_names(int ot, int x, int y, int shade, int show_course)
{
    enum { LABEL_FONT = 1 };
    int car_name;
    int course_name;

    font_set_face(LABEL_FONT);
    font_set_mode(0);
    font_set_tint(menu_palette_color_gtmain(7, shade >> 1));
    car_name = car_name_by_index(g_gtmain_player_car_ids[0]);
    draw_spaced_text(ot, 160 + x - (font_text_width_spaced_gtos_us(LABEL_FONT, car_name, 0) >> 1), y + 48, car_name, 0);
    if (show_course != 0) {
        course_name = (int)strip_arcade_course_prefix((char *)course_name_by_index(current_course));
        draw_spaced_text(ot, 160 + x - (font_text_width_spaced_gtos_us(LABEL_FONT, course_name, 0) >> 1), y + 57, course_name, 0);
    }
}
