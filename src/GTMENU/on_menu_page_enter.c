#include <stdio.h>

#if defined(VERSION_US) || defined(VERSION_EU)
#define get_race_trophy get_race_trophy_us
#define bgm_switch bgm_change_west
#define setup_racing_mod_preview setup_racing_mod_preview_west
#ifdef VERSION_EU
#define g_gtmenu_cur_page_id g_gtmenu_eu_cur_page_id
#else
#define g_gtmenu_cur_page_id g_gtmenu_eu_active_event_handler
#endif
#endif

extern unsigned short g_gtmenu_cur_page_id;
void bgm_stop(void);
int get_race_trophy(int);
void bgm_switch(int);
int page_resolve_name(char *);
void page_set_hifi_locked(int);
void setup_racing_mod_preview(short);
int prepare_shop_part_preview();
void used_sell_open(int);
void carwash_open(void);

int on_menu_page_enter(char *name)
{
    int id = page_resolve_name(name);

    page_set_hifi_locked(1);
    if (id >= 165 && id <= 654) {
        prepare_shop_part_preview(id);
        setup_racing_mod_preview((short)id);
        return id;
    }

    switch (id) {
    case 656:
        bgm_stop();
        break;
    case 1:
        bgm_switch(1);
        break;
    case 2 ... 3:
        bgm_switch(0);
        break;
    case 8:
    case 12:
    case 40:
#if defined(VERSION_US) || defined(VERSION_EU)
        bgm_switch(3);
#else
        bgm_switch(2);
#endif
        break;
    case 19:
#if defined(VERSION_US) || defined(VERSION_EU)
        printf("CHECK result GT_I_CUP = %d\n", get_race_trophy(3));
#endif
        if (get_race_trophy(3) == 1) {
            page_set_hifi_locked(0);
        }
        break;
    case 74:
        bgm_switch(4);
        break;
    case 82:
        bgm_switch(5);
        break;
    case 78:
        bgm_switch(7);
        break;
    case 86:
        bgm_switch(12);
        break;
    case 50:
        bgm_switch(11);
        break;
    case 54:
        bgm_switch(13);
        break;
    case 62:
        bgm_switch(8);
        break;
    case 58:
        bgm_switch(9);
        break;
    case 70:
        bgm_switch(6);
        break;
    case 66:
        bgm_switch(10);
        break;
    case 100 ... 109:
        used_sell_open(g_gtmenu_cur_page_id);
        break;
    case 49:
#if defined(VERSION_US) || defined(VERSION_EU)
        bgm_switch(2);
#else
        bgm_switch(3);
#endif
        carwash_open();
        break;
    }
    return id;
}
