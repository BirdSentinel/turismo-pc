#ifndef GTMENU_MENU_OVERLAYS_H
#define GTMENU_MENU_OVERLAYS_H

typedef union {
    int xy;
    struct {
        short x;
        short y;
    } s;
} MenuTextPosition;

void draw_credit_balance(int ot);
void draw_current_car_name(int ot);
void draw_license_results(int ot);
void draw_menu_page_pulse(int ot);
void draw_hifi_overlay(int ot, int mode);

#endif
