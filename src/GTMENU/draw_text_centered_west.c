/* A line of text centred across a box at a given height, in the menu font (Western builds). */
#if defined(VERSION_US) || defined(VERSION_EU)
#include "menu_box.h"

void menu_font_select(int);
void menu_font_set_color(int);
int menu_font_measure_text(int, char *);
int menu_font_draw_text(int, int, int, char *);

void draw_text_centered(int ot, struct MenuBox *bounds, int y, unsigned int color, char *text)
{
    int width = bounds->right - bounds->left;
    int left = bounds->left;
    int w;

    menu_font_select(0);
    menu_font_set_color(color);
    w = menu_font_measure_text(0, text);
    menu_font_draw_text(ot, left + ((width - w) >> 1), y, text);
}
#endif
