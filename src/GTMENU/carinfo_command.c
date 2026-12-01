/* Car-info screen: carry out a CARINFO_* page command. */
#include "carinfo.h"

extern char g_gtmenu_carinfo_confirm_text[];
extern char g_gtmenu_carinfo_car_record[];
extern char g_gtmenu_carinfo_perf_stats[];
extern char g_gtmenu_carinfo_car_spec[];
extern int g_gtmenu_hovered_link_cmd;
int menu_play_sfx_gtmenu();
int carinfo_close();
void carinfo_leave();
void carinfo_select_garage_car();
int car_preview_get_color_gtmenu();
int car_preview_color_count_gtmenu();
void car_preview_next_color_gtmenu();
void carinfo_more_open_jp();
void carinfo_more_open();
void car_spec_open();
void confirm_open();
int dispatch_menu_command();
int strcmp();

int carinfo_command(void)
{
    const char *command = (const char *)g_gtmenu_hovered_link_cmd;
    int color = car_preview_get_color_gtmenu(0);
    int handled = 0;

    if (command == 0)
        return 0;
    if (strcmp(command, "CARINFO_COLOR_NEXT") == 0) {
        if (car_preview_color_count_gtmenu(0) >= 2) {
            menu_play_sfx_gtmenu(5);
            car_preview_next_color_gtmenu(0);
            handled = 1;
            (*(unsigned short *)g_gtmenu_carinfo_car_record) = ((*(unsigned short *)g_gtmenu_carinfo_car_record) & 0xfff) | (color << 12);
        } else {
            menu_play_sfx_gtmenu(6);
        }
    } else if (strcmp(command, "CARINFO_NEXT") == 0 ||
               strcmp(command, "CARINFO_PREV") == 0) {
        return handled;
    } else if (strcmp(command, "CARINFO_BACK") == 0) {
        menu_play_sfx_gtmenu(5);
        carinfo_close();
        handled = 1;
    } else if (strcmp(command, "CARINFO_MORE") == 0) {
        menu_play_sfx_gtmenu(5);
#if defined(VERSION_US) || defined(VERSION_EU)
        carinfo_more_open(g_gtmenu_carinfo_car_record, carinfo_return_page, 0);
#else
        carinfo_more_open_jp(g_gtmenu_carinfo_car_record, carinfo_return_page, 0);
#endif
        handled = 1;
    } else if (strcmp(command, "CARINFO_SPEC") == 0) {
        menu_play_sfx_gtmenu(5);
        if ((unsigned char)carinfo_mode < 2)
            car_spec_open(g_gtmenu_carinfo_car_record, g_gtmenu_carinfo_car_spec, g_gtmenu_carinfo_perf_stats, carinfo_return_page, 0);
        else
            car_spec_open(g_gtmenu_carinfo_car_record, g_gtmenu_carinfo_car_spec, g_gtmenu_carinfo_perf_stats, carinfo_return_page, 2);
        handled = 1;
    } else if (strcmp(command, "CARINFO_BUY") == 0) {
        if (((CarListItem *)carinfo_item)->not_for_sale != 0) {
            menu_play_sfx_gtmenu(6);
        } else {
            menu_play_sfx_gtmenu(5);
            confirm_open(0, g_gtmenu_carinfo_confirm_text, carinfo_return_page, 0);
        }
        handled = 1;
    } else if (strcmp(command, "CARINFO_CHANGE") == 0) {
        menu_play_sfx_gtmenu(5);
        handled = 1;
        carinfo_select_garage_car();
        confirm_open(3, g_gtmenu_carinfo_confirm_text, carinfo_return_page, 0);
    } else {
        carinfo_leave();
        handled = dispatch_menu_command() != 0;
    }
    return handled;
}
