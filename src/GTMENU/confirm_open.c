/* Confirm dialog: open the shop confirm or notice page of a kind over the current screen. */
#include "menu_event.h"

extern void (*g_gtmenu_active_event_handler)(MenuEvent *);
extern void (*g_gtmenu_confirm_prev_handler)(MenuEvent *);
void confirm_event(MenuEvent *event);
extern int confirm_active;
extern short confirm_return_page;
extern unsigned short g_gtmenu_confirm_saved_item_id;
extern int g_gtmenu_confirm_subject_text;
extern char g_gtmenu_confirm_subject_kind;
extern char confirm_kind;
extern char g_gtmenu_confirm_show_power_diff;

extern const char k_gtmenu_confirm_htm_false_racing[];
extern const char k_gtmenu_confirm_htm_need_lightweight[];
extern const char k_gtmenu_confirm_htm_need_4wd[];
extern const char k_gtmenu_confirm_htm_need_fr[];
extern const char k_gtmenu_confirm_htm_need_ff[];
extern const char k_gtmenu_confirm_htm_need_normal[];
extern const char k_gtmenu_confirm_htm_need_ba[];
extern const char k_gtmenu_confirm_htm_need_jb[];
extern const char k_gtmenu_confirm_htm_need_ja[];
extern const char k_gtmenu_confirm_htm_need_champ[];
extern const char k_gtmenu_confirm_htm_more_money[];
extern const char k_gtmenu_confirm_htm_save_complete[];
extern const char k_gtmenu_confirm_htm_empty[];
extern const char k_gtmenu_confirm_htm_regulation[];
extern const char k_gtmenu_confirm_htm_get_license[];
extern const char k_gtmenu_confirm_htm_need_ia[];
extern const char k_gtmenu_confirm_htm_need_a[];
extern const char k_gtmenu_confirm_htm_need_b[];
extern const char k_gtmenu_confirm_htm_machine[];
extern const char k_gtmenu_confirm_htm_change[];
extern const char k_gtmenu_confirm_htm_sell_confirm[];
extern const char k_gtmenu_confirm_htm_buy_parts_conf2[];
extern const char k_gtmenu_confirm_htm_buy_confirm[];
static char *confirm_pages[26] = {
    (void *)&k_gtmenu_confirm_htm_buy_confirm, (void *)&k_gtmenu_confirm_htm_buy_parts_conf2, (void *)&k_gtmenu_confirm_htm_sell_confirm, (void *)&k_gtmenu_confirm_htm_change,
    (void *)&k_gtmenu_confirm_htm_machine, (void *)&k_gtmenu_confirm_htm_need_b, (void *)&k_gtmenu_confirm_htm_need_a, (void *)&k_gtmenu_confirm_htm_need_ia,
    (void *)&k_gtmenu_confirm_htm_get_license, (void *)&k_gtmenu_confirm_htm_regulation, (void *)&k_gtmenu_confirm_htm_empty, (void *)&k_gtmenu_confirm_htm_empty,
    (void *)&k_gtmenu_confirm_htm_empty, (void *)&k_gtmenu_confirm_htm_empty, (void *)&k_gtmenu_confirm_htm_save_complete, (void *)&k_gtmenu_confirm_htm_more_money,
    (void *)&k_gtmenu_confirm_htm_need_champ, (void *)&k_gtmenu_confirm_htm_need_ja, (void *)&k_gtmenu_confirm_htm_need_jb, (void *)&k_gtmenu_confirm_htm_need_ba,
    (void *)&k_gtmenu_confirm_htm_need_normal, (void *)&k_gtmenu_confirm_htm_need_ff, (void *)&k_gtmenu_confirm_htm_need_fr, (void *)&k_gtmenu_confirm_htm_need_4wd,
    (void *)&k_gtmenu_confirm_htm_need_lightweight, (void *)&k_gtmenu_confirm_htm_false_racing,
};
extern unsigned short g_gtmenu_prev_page_id;
extern unsigned short g_gtmenu_cur_page_id;
extern unsigned short g_gtmenu_cur_page_sub_id;
#if defined(VERSION_US)
int car_logo_load_current_us(void);
#elif defined(VERSION_EU)
int car_logo_load_current_eu(void);
#else
int car_logo_load_current(void);
#endif
void load_menu_page(char *);

void confirm_open(int kind, int a1, short return_page, char a3)
{
    void (**handler)(MenuEvent *);
    void (*previous)(MenuEvent *);
    unsigned short prev_306;
    unsigned short prev_page;

    handler = &g_gtmenu_active_event_handler;
    __asm__("" : "=r"(handler) : "0"(handler));
    g_gtmenu_confirm_subject_text = a1;
    previous = *handler;
    confirm_active = 1;
    *handler = confirm_event;
    prev_306 = g_gtmenu_cur_page_sub_id;
    prev_page = g_gtmenu_cur_page_id;
    g_gtmenu_cur_page_id = 658;
    confirm_return_page = return_page;
    g_gtmenu_confirm_subject_kind = a3;
    confirm_kind = kind;
    g_gtmenu_confirm_show_power_diff = 0;
    g_gtmenu_cur_page_sub_id = 0;
    g_gtmenu_confirm_saved_item_id = prev_306;
    g_gtmenu_confirm_prev_handler = previous;
    g_gtmenu_confirm_saved_item_id = prev_306;
    g_gtmenu_prev_page_id = prev_page;
    switch (kind) {
    case 9:
#if defined(VERSION_US)
        car_logo_load_current_us();
#elif defined(VERSION_EU)
        car_logo_load_current_eu();
#else
        car_logo_load_current();
#endif
        break;
    case 14: {
        unsigned short p = g_gtmenu_cur_page_id;
        g_gtmenu_cur_page_id = 659;
        g_gtmenu_prev_page_id = p;
        break;
    }
    }
    load_menu_page(confirm_pages[kind]);
}
