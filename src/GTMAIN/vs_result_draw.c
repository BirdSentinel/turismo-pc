#include "car_preview.h"
#include "race_font.h"
#include "result_menu.h"

/* VS results screen drawing: car and course names, the result banner, the
   total time and the winner's turning car. */
extern char g_gtmain_str_total_time[];
void font_set_face(int);
void font_set_mode(int);
void result_draw_names(int, int, int, int);
int menu_gray_color(int);
void font_set_tint(int);
void draw_text_slide_in_fast(int, int, int, char *, int, int, int);
void result_draw_time_row(int, int, int, char *, int, int, int, int, int);

int vs_result_draw(int ot, int x, int y, int state, int brightness)
{
    struct ResultMenu *menu = &RESULT_MENU;
    font_set_face(RACE_FONT_8);
    font_set_mode(0);
    result_draw_names(ot, x + 160, y + 48, brightness);
    font_set_face(2);
    font_set_tint(menu_gray_color(brightness >> 1));
    if (RESULT_MENU.timer >= 100) {
        draw_text_slide_in_fast(ot, x + 32, y + 80, g_gtmain_str_total_time, brightness, RESULT_MENU.timer - 100, 3);
    }
    if (menu->total_slide >= 0) {
        result_draw_time_row(ot, x + 148, y + 96, menu->total_text, brightness, menu->total_slide, 0, -1, 0);
    }
    draw_car_preview(ot + 8, x + 160, y + 136, RESULT_MENU.car_yaw, 630, RESULT_MENU.new_record, 3, 2);
    return 0;
}
