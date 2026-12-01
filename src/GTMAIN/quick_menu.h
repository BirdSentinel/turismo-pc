#ifndef GTMAIN_QUICK_MENU_H
#define GTMAIN_QUICK_MENU_H

#include "scroll_menu.h"
#include "gt_screen_descriptor.h"

/* The quick menu shown before and after a race, kept in g_gtmain_quick_menu_state while it runs. */
struct QuickMenuState {
    signed char can_replay;
    signed char result;
    short car_yaw;
    struct ScrollMenu *menu;
    char *actions;              /* action of each menu row */
    signed char show_car;
    signed char after_show_car_padding;
    signed char has_next_session;
    signed char kind;
    unsigned char course;       /* records row drawn highlighted */
};

extern struct QuickMenuState g_gtmain_quick_menu_state;

int quick_menu_run(struct GTScreenDescriptor *screen, int can_replay, struct ScrollMenu *menu, char *actions, int kind);

#endif
