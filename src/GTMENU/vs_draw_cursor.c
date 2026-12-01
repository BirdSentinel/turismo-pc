/* The VS screen's cursor bar over one player's garage row. */
#include "menu_box.h"
#include "vs_screen.h"

int draw_filled_rect();

void vs_draw_cursor(VsState *vs, int player, int ot, struct MenuBox *bounds, int brightness)
{
    struct MenuBox bar;
    int y;
    int top;
    int row;
    int level;

    y = bounds->top;
    top = vs->top[player];
    row = vs->car_index[player];
    bar = *bounds;
    y += (row - top) * 16;
    bar.top = y;
    bar.bottom = y + 16;
    level = 255;
    if (brightness < 256) {
        level = brightness & 0xff;
    }
    draw_filled_rect(ot, &bar, level);
}
