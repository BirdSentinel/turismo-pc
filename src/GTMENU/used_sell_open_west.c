#if defined(VERSION_US) || defined(VERSION_EU)
#include "menu_event.h"

extern int g_gtmenu_used_sell_has_car;
extern int g_gtmenu_used_sell_ret_page;
extern short g_gtmenu_used_sell_dealer_id;
extern char g_gtmenu_used_sell_car_name[];
extern int g_gtmenu_active_event_handler;
extern short g_gtmenu_cur_maker_id;
void *garage_get_car(int);
int garage_get_current_car(void);
int car_db_get_table(int);
void used_sell_event(MenuEvent *event);
unsigned char *string_table_nth(unsigned char *, int);
int crt_sprintf_gtos_alias(char *, const char *, ...);

void used_sell_open(int page)
{
    int car_db;
    char *car_tbl;
    unsigned short *car;
    int make_name;
    unsigned char *make;
    int model_name;

    car_db = car_db_get_table(13);
    g_gtmenu_used_sell_has_car = 0;
    g_gtmenu_used_sell_ret_page = page;
    g_gtmenu_active_event_handler = (int)used_sell_event;
    g_gtmenu_used_sell_dealer_id = g_gtmenu_cur_maker_id;
    car_tbl = (char *)car_db + 0x18;
    if (garage_get_current_car() >= 0) {
        car = garage_get_car(garage_get_current_car());
        make_name = *(int *)(car_tbl + (*car & 0xfff) * 424 + 0x188);
        make = string_table_nth(*(unsigned char **)(((unsigned int)make_name >> 16 << 2) + *(int *)(car_db + 0x10) + 4), make_name & 0xffff) + 1;
        model_name = *(int *)(car_tbl + (*car & 0xfff) * 424 + 0x18c);
        crt_sprintf_gtos_alias(g_gtmenu_used_sell_car_name, "%s %s", make, string_table_nth(*(unsigned char **)(((unsigned int)model_name >> 16 << 2) + *(int *)(car_db + 0x10) + 4), model_name & 0xffff) + 1);
        g_gtmenu_used_sell_has_car = 1;
    }
}
#endif
