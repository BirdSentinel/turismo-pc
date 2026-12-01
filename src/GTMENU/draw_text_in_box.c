/* A line of text centred in a box, in the menu font. */
#include "menu_box.h"

void menu_font_select(int);
void menu_font_set_color(int);
int menu_font_measure_text(int, char *);
void menu_font_draw_text(int, int, int, char *);

void draw_text_in_box(int ot, struct MenuBox *box, int color, char *text)
{
    int right;
    int bottom;
    int left;
    int top;
    int width;
    int dx;
    int dy;

    right = box->right;
    bottom = box->bottom;
    left = box->left;
    top = box->top;
    menu_font_select(0);
    menu_font_set_color(color);
    width = menu_font_measure_text(0, text);
    dx = right - left;
    dy = bottom - top;
    __asm__("" : "=r"(dx), "=r"(dy) : "0"(dx), "1"(dy));
    menu_font_draw_text(ot, left + ((dx - width) >> 1), top + ((dy - 16) >> 1), text);
}
