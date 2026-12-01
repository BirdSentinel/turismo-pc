#include "menu_box.h"

struct PulseState;
extern struct MenuBox g_gtmenu_trade_opt_boxes[2];
extern struct PulseState g_gtmenu_trade_pulse_state;
void pulse_box(int, int, struct PulseState *);
int darken_box(int, int, int);

void trade_draw_choice_boxes(int ot, int option)
{
    pulse_box(ot, (int)&g_gtmenu_trade_opt_boxes[option], &g_gtmenu_trade_pulse_state);
    darken_box(ot, (int)&g_gtmenu_trade_opt_boxes[option ^ 1], 128);
}
