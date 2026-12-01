/* Prints a string with the menu font from a pen position. */
#include "menu_font.h"

extern MenuFont g_gtmenu_ascii_font_state;
int menu_font_draw_char();

static void menu_font_draw_simple(void *ot, int x, int y, char *str)
{
    int c;

    g_gtmenu_ascii_font_state.x = x;
    g_gtmenu_ascii_font_state.y = y;
    g_gtmenu_ascii_font_state.cursor = 0;
    g_gtmenu_ascii_font_state.ot = ot;
    c = *str;
    if (c != 0) {
        do {
            ++str;
            menu_font_draw_char(c);
            c = *str;
        } while (c != 0);
    }
}
