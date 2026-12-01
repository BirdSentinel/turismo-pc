#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char g_jp_str_80093168[];
#endif
/* Draws the first car's name and the course name as two centred text lines. */

extern unsigned char current_course;
extern short g_gtmain_player_car_ids[];
extern unsigned char g_gtmain_active_event_kind;
int strip_arcade_course_prefix();
int menu_palette_color_gtmain();
int draw_spaced_text();
int font_text_width_spaced_gtos_us();
int car_name_by_index();
int font_set_face();
void font_set_mode();
int font_set_tint();
int course_name_by_index();

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_test_course[];
#endif

void draw_car_course_names(int ot, int x, int y, int shade)
{
    int color;
    int car;
    int car_name;
    int course_name;
    int name;
    int center = 160;

    font_set_face(1);
    font_set_mode(0);
    color = menu_palette_color_gtmain(7, shade >> 1);
    font_set_tint(color);
    car = g_gtmain_player_car_ids[0];
    car_name = car_name_by_index(car);
    draw_spaced_text(ot, x - ((font_text_width_spaced_gtos_us(1, car_name, 0) >> 1) - center), y + 0x2c, car_name, 0);
    course_name = course_name_by_index(current_course);
    name = strip_arcade_course_prefix(course_name);
    if (g_gtmain_active_event_kind == 5) {
#if defined(VERSION_US) || defined(VERSION_EU)
        name = (int)g_gtmain_str_test_course;
#else
        name = (int)g_jp_str_80093168;
#endif
    }
    draw_spaced_text(ot, x - ((font_text_width_spaced_gtos_us(1, name, 0) >> 1) - center), y + 0x34, name, 0);
}
