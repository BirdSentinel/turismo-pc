/* The race standings list: each car's place and name, the leader's total time
   and every other car's gap to it ("Running..." until it finishes). */
#include "car_physics.h"

signed char g_gtmain_champ_place_points[20] = { 9, 6, 4, 3, 2, 1 };
int g_gtmain_race_order_list_head = 0;
int g_gtmain_champ_standings_head = 0;
int car_name_by_index();
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_eu_hud_locale_text_bank[];
#endif
#if defined(VERSION_US)
void font_set_spacing_us(int);
#elif defined(VERSION_EU)
void font_set_spacing_eu(int);
#else
void font_set_spacing(int);
#endif
int font_draw_mono_string();
int font_set_face();
int font_set_tint();
int font_string_width();
int font_print_string();
int format_race_time();
void crt_sprintf_gtos_alias();

void draw_race_standings(int ot, int y, int rows)
{
    CarSlot *car;
    int leader_time;
    int place;
    int driver;
    int tint;
    int name;
    int time;
    char text[64];
    int gap;
    int seconds;

    font_set_face(2);
#if defined(VERSION_US)
    font_set_spacing_us(10);
#elif defined(VERSION_EU)
    font_set_spacing_eu(10);
#else
    font_set_spacing(10);
#endif
    car = (CarSlot *)g_gtmain_race_order_list_head;
    leader_time = car->finish_time;
    if (car != 0) {
        place = 0;
        for (;;) {
            if ((unsigned char)(place < rows) != 0) {
                driver = car->driver;
                if (driver == 1) {
                    tint = 0x808000;
                } else {
                    tint = 0x808080;
                }
                font_set_tint(tint);
                text[0] = (char)(place + '1');
                text[1] = 0;
                font_draw_mono_string(ot, 0x10, y, text);
                name = car_name_by_index(car->car_index);
                font_print_string(ot, 0x20, y, name);
                time = leader_time;
                if (place != 0) {
                    if (car->finish_time == -1) {
#if defined(VERSION_US) || defined(VERSION_EU)
                        crt_sprintf_gtos_alias(text, g_gtmain_eu_hud_locale_text_bank + 0x20f);
#else
                        crt_sprintf_gtos_alias(text, "Running...");
#endif
                        font_print_string(ot, 0x130 - font_string_width(2, text), y, text);
                        goto next;
                    }
                    time = car->finish_time - leader_time;
                }
                if (place == 0) {
                    format_race_time(text, time);
                } else {
                    gap = time;
                    if ((unsigned char)(gap > 0x5f5e0ff) != 0) {
                        gap = 0x5f5e0ff;
                    }
                    seconds = gap / 1000;
                    crt_sprintf_gtos_alias(text, "%+5d'%03d\"", seconds, gap % 1000);
                }
                font_draw_mono_string(ot, 0xcc, y, text);
next:
                y += 0x12;
                car = car->race_next;
                ++place;
                if (car != 0) {
                    continue;
                }
            }
            break;
        }
    }
}
