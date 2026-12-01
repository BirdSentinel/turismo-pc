#include "menu_overlays.h"

#ifdef VERSION_EU
#define PAL_Y_OFFSET 16
#else
#define PAL_Y_OFFSET 0
#endif

typedef struct MenuRect {
    short x0;
    short y0;
    short x1;
    short y1;
} __attribute__((aligned(4))) MenuRect;

#define MAKE_MENU_RECT(x0_, y0_, x1_, y1_) ({ \
    MenuRect _r; \
    _r.x0 = (x0_); \
    _r.y0 = (y0_); \
    _r.x1 = (x1_); \
    _r.y1 = (y1_); \
    _r; \
})

int darken_box();
void pulse_box();

void draw_hifi_overlay(int ot, int mode)
{
    MenuRect steady = MAKE_MENU_RECT(546, 90 + PAL_Y_OFFSET, 611, 122 + PAL_Y_OFFSET);
    MenuRect pulse = MAKE_MENU_RECT(549, 60 + PAL_Y_OFFSET, 610, 90 + PAL_Y_OFFSET);

    if (mode == 0) {
        darken_box(ot, &steady, 0xff);
    } else if (mode == 2) {
        pulse_box(ot, &pulse, 0);
    }
}
