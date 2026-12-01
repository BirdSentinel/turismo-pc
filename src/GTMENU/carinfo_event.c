#include "menu_overlays.h"
#include "page_draw.h"

#include "menu_event.h"

/* kept: the definition takes unsigned short; that prototype compiles differently here */
void car_preview_rotate_yaw(int);
void menu_play_sfx_gtmenu(int);
void carinfo_close(void);

extern short carinfo_car_spin;
void carinfo_draw(int);
int draw_game_day_us(int);
int carinfo_command(void);
void carinfo_event(MenuEvent *event)
{
    switch (event->type) {
    case MENU_EVENT_DRAW:
        car_preview_rotate_yaw(carinfo_car_spin);
        carinfo_draw(event->param);
        draw_current_car_name(event->param);
        draw_credit_balance(event->param);
        draw_game_day_us(event->param);
        draw_menu_page(event->param);
        break;
    case MENU_EVENT_PAD_PRESS:
        if ((event->buttons & 0x9000) != 0) {
            menu_play_sfx_gtmenu(3);
            carinfo_close();
        } else if ((event->buttons & 0x6000) != 0) {
            carinfo_command();
        }
        break;
    }
}
