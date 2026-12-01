/* Draws the championship standings: each car's place, name and points, player 1's car in yellow. */
#include "car_physics.h"

extern signed char g_gtmain_champ_place_points[20];
extern int g_gtmain_champ_standings_head;
int car_name_by_index();
int font_set_face();
int font_set_tint();
int font_string_width();
int font_print_string();
void crt_sprintf_gtos_alias();

void draw_championship_standings(int ot, int y, int rows, int totals_only)
{
    CarSlot *car;
    int row;
    int highlight;
    char text[64];

    font_set_face(2);
    car = (CarSlot *)g_gtmain_champ_standings_head;
    if (car != 0) {
        row = 0;
        highlight = 1;
        /* kept: the plain form compiles differently; cause not established */
        for (;;) {
            if (row < rows) {
                font_set_tint(car->driver == highlight ? 0x808000 : 0x808080);
                text[0] = row + '1';
                text[1] = 0;
                font_print_string(ot, 0x10, y, text);
                font_print_string(ot, 0x20, y, car_name_by_index(car->car_index));
                if (totals_only == 0) {
                    crt_sprintf_gtos_alias(text, "%d+%dpts", car->champ_points,
                                           g_gtmain_champ_place_points[car->race_place]);
                } else {
                    crt_sprintf_gtos_alias(text, "%dpts", car->champ_points);
                }
                font_print_string(ot, 0x130 - font_string_width(2, text), y, text);
                y += 0x12;
                car = car->next;
                row++;
                if (car != 0) {
                    continue;
                }
            }
            break;
        }
    }
}
