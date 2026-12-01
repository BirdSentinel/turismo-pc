/* Front ordering-table submission and reset. */
#include "menu_draw_area.h"

int get_front_ot(void);
void disp_draw_ot(int);
void disp_reset_ot(int);

static void submit_front_ot(void)
{
    enum { FRONT_BUFFER = 0 };
    int ot;

    ot = get_front_ot();
    set_menu_draw_area((void *)ot);
    disp_draw_ot(FRONT_BUFFER);
    disp_reset_ot(FRONT_BUFFER);
}
