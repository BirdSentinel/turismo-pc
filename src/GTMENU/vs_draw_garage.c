/* The VS screen's garage list for one player: up to nine car names from the row shown first. */
#include "menu_box.h"
#include "vs_screen.h"

void menu_font_set_color(int);
void menu_font_select(int);
char *format_car_name(void *, char *);
void menu_font_draw_text(int, int, int, char *);

void vs_draw_garage(VsState *vs, int player, int ot, struct MenuBox *bounds)
{
    char buf[128];
    int top;
    int end;
    int x;
    register int i __asm__("$17");

    end = vs->garages[player].count;
    top = vs->top[player];
    if (top + 9 < end) {
        end = top + 9;
    }
    menu_font_set_color(0x00808080);
    menu_font_select(0);
    x = bounds->left + 2;
    for (i = 0; i < end - top; ) {
        register int y __asm__("$16") = bounds->top;
        void *car;
        char *b;
        int step;
        char *s;
        __asm__("" : "=r"(y) : "0"(y));
        car = vs->garages[player].cars[i + top];
        b = buf;
        __asm__("" : "=r"(car), "=r"(b) : "0"(car), "1"(b));
        step = i << 4;
        i++;
        y += step;
        s = format_car_name(car, b);
        menu_font_draw_text(ot, x, y, s);
    }
}
