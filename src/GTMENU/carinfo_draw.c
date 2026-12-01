/* Car-info screen: draw it each frame; the car model fills the view box. */
#include "carinfo.h"

typedef union MenuPoint {
    struct {
        short x;
        short y;
    } s;
    int word;
} MenuPoint;

typedef struct MenuBox {
    MenuPoint p0;
    MenuPoint p1;
} MenuBox;

#if defined(VERSION_US) || defined(VERSION_EU)
int darken_box();
#endif
void carinfo_draw_overlay();
void car_preview_set_viewport();
int car_preview_draw();

void carinfo_draw(int ot)
{
    MenuBox view = { (MenuPoint){{150, 55}}, (MenuPoint){{458, 242}} };
#if defined(VERSION_US) || defined(VERSION_EU)
    MenuBox more_box, values;

    values.p0.s.x = 448;
#ifdef VERSION_EU
    values.p0.s.y = 338;
    values.p1.s.x = 517;
    values.p1.s.y = 407;
#else
    values.p0.s.y = 322;
    values.p1.s.x = 517;
    values.p1.s.y = 391;
#endif
    more_box = values;
#endif
    carinfo_draw_overlay();
    car_preview_set_viewport(&view);
    car_preview_draw(0);
#if defined(VERSION_US) || defined(VERSION_EU)
    if (carinfo_no_more != 0) {
        darken_box(ot, &more_box, 96);
    }
#endif
}
