#include "scroll_menu.h"

void scroll_menu_clamp_window(struct ScrollMenu *a0)
{
    int vis = a0->rows;
    int cur = a0->selected;
    int total = a0->count;
    int half = vis >> 1;
    int rem = vis - half;

    if (cur - half < 0) {
        cur = half;
    }
    if (cur + rem >= total) {
        cur = total - rem;
    }
    if (cur >= total) {
        cur = total - 1;
    }
    if (cur < 0) {
        cur = 0;
    }
    a0->selected = cur;
}
