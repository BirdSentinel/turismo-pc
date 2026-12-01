extern char g_gtmenu_used_sell_car_name[];
extern unsigned short g_gtmenu_cur_page_id;
extern char *g_gtmenu_hovered_link_cmd;
int garage_get_car_price();
int garage_get_current_car();
int menu_play_sfx_gtmenu();
void confirm_open();
int dispatch_menu_command();
void used_sell_close();
int strcmp(char *, char *);

int used_sell_select(void)
{
    int ret = 0;

    if (strcmp(g_gtmenu_hovered_link_cmd, "USED_SELL") == 0) {
        if (garage_get_current_car() >= 0 && garage_get_car_price(garage_get_current_car()) != 0) {
            menu_play_sfx_gtmenu(5);
            confirm_open(2, g_gtmenu_used_sell_car_name, g_gtmenu_cur_page_id, 0);
            ret = 1;
        } else {
            menu_play_sfx_gtmenu(6);
        }
    } else if (dispatch_menu_command() != 0) {
        ret = 1;
        used_sell_close();
    }
    return ret;
}
