/* Draws the tune screen's setting sliders: the window of visible rows around the cursor,
   sliding a row in and the other out when the cursor moves the window. */
#include "race_font.h"
#include "setting_slider.h"

extern char blink_on;
int menu_palette_color_gtmain(int, int);
void draw_arrow_up_gtmain(int, int, int, int);
void draw_arrow_down_gtmain(int, int, int, int);
void setting_slider_row_draw(unsigned int *ot, short *meter, int x, int y, int intensity, int shaded);
void font_set_face(int);
void font_set_mode(int);
void *add_tpage_prim(unsigned int *ot, unsigned short arg1);

void setting_slider_list_draw(unsigned int *ot, SettingSliderList *list, int x, int top, int unused, int shade)
{
    int cursor;
    int leaving;
    int entering;
    int y;
    int rows;
    int half;
    int start;
    int end;
    int count;
    int prev_start;
    int timer;
    int color;
    int row_shade;
    SettingSlider *item;

    leaving = 0;
    entering = 0;
    font_set_mode(0);
    font_set_face(RACE_FONT_12);
    y = top;
    rows = list->visible;
    cursor = list->cursor;
    half = rows / 2;
    start = cursor - half;
    if (start < 0) {
        start = 0;
    }
    count = list->count;
    if (start + rows > count) {
        start = count - rows;
    }
    prev_start = list->prev_cursor - half;
    end = start + rows;
    if (prev_start < 0) {
        prev_start = 0;
    }
    if (prev_start + rows > count) {
        prev_start = count - rows;
    }
    if (start != prev_start) {
        if (prev_start < start) {
            list->scroll_dir = SLIDER_SCROLL_FORWARD;
        } else {
            list->scroll_dir = SLIDER_SCROLL_BACK;
        }
        list->scroll_timer = 8;
    }
    if (list->scroll_dir != SLIDER_SCROLL_NONE) {
        list->scroll_timer--;
        timer = list->scroll_timer;
        if (timer <= 0) {
            list->scroll_dir = SLIDER_SCROLL_NONE;
            list->scroll_timer = 0;
        } else {
            switch (list->scroll_dir) {
            case SLIDER_SCROLL_FORWARD:
                start--;
                y -= (8 - timer) * 3;
                leaving = start;
                entering = end - 1;
                break;
            case SLIDER_SCROLL_BACK:
                end++;
                y -= timer * 3;
                entering = start;
                leaving = end - 1;
                break;
            }
        }
    }
    prev_start = top;
    row_shade = prev_start + rows * 24;
    if (blink_on != 0) {
        color = menu_palette_color_gtmain(2, shade);
        if (start != 0) {
            draw_arrow_up_gtmain((int)ot, x + 36, prev_start - 8, color);
        }
        if (end != list->count) {
            draw_arrow_down_gtmain((int)ot, x + 36, row_shade + 8, color);
        }
        add_tpage_prim(ot, 0x220);
    }
    item = &list->items[start];
    for (; start < end; start++, item++) {
        row_shade = shade;
        if (list->scroll_dir != SLIDER_SCROLL_NONE) {
            if (start == leaving) {
                row_shade = (list->scroll_timer * 255) / 8;
            } else if (start == entering) {
                row_shade = 255 - (list->scroll_timer * 255) / 8;
            }
        }
        prev_start = (start == cursor);
        setting_slider_row_draw(ot, (short *)item, x, (short)y, row_shade, prev_start);
        y += 24;
    }
}
