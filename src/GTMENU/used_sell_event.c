#include "page_draw.h"

#include "menu_event.h"

typedef union {
    struct {
        short x;
        short y;
    } s;
    int raw;
} ScreenPoint;
typedef struct {
    ScreenPoint tl;
    ScreenPoint br;
} ScreenBox;
extern int g_gtmenu_used_sell_has_car;
extern int g_gtmenu_used_sell_ret_page;
extern short g_gtmenu_used_sell_rot_step;
extern short g_gtmenu_prev_page_id;
extern short g_gtmenu_cur_page_id;
/* the original passes 0 to these two; their definitions take no parameter */
int car_preview_color_count_gtmenu(int);
int car_preview_get_color_gtmenu(int);
void used_sell_draw_price(int);
void car_preview_rotate_yaw(int);
void car_preview_set_viewport(ScreenBox *);
int car_preview_draw(int);
void draw_logo(int, int, int);
char *get_back_page(void);
void menu_play_sfx_gtmenu(int);
void used_sell_close(void);
void load_menu_page(char *);
int used_sell_select(void);
void car_preview_set_color_gtmenu(int, int);

void used_sell_event(MenuEvent *event)
{
    int cnt = 0;

    if (g_gtmenu_used_sell_has_car != 0) {
        cnt = car_preview_color_count_gtmenu(0);
    }
    switch (event->type) {
    case MENU_EVENT_DRAW:
        draw_menu_page(event->param);
        used_sell_draw_price(event->param);
        if (g_gtmenu_used_sell_has_car == 0) {
            return;
        }
        {
            ScreenBox b = { (ScreenPoint){ { 150, 65 } }, (ScreenPoint){ { 458, 252 } } };
            car_preview_rotate_yaw(g_gtmenu_used_sell_rot_step);
            car_preview_set_viewport(&b);
            car_preview_draw(0);
#ifdef VERSION_EU
            draw_logo(event->param, 192, 80);
#else
            draw_logo(event->param, 192, 64);
#endif
        }
        break;
    case MENU_EVENT_PAD_PRESS:
        if ((event->buttons & 0x9000) && get_back_page() != 0) {
            menu_play_sfx_gtmenu(3);
            used_sell_close();
            g_gtmenu_prev_page_id = g_gtmenu_cur_page_id;
            g_gtmenu_cur_page_id = *(short *)&g_gtmenu_used_sell_ret_page;
            load_menu_page(get_back_page());
        } else if (event->buttons & 0x6000) {
            used_sell_select();
        }
        break;
    }
    if (g_gtmenu_used_sell_has_car != 0) {
        if (car_preview_get_color_gtmenu(0) >= cnt) {
            car_preview_set_color_gtmenu(0, cnt - 1);
        }
    }
}
