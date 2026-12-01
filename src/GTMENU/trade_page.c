extern int g_gtmenu_trade_selected_opt;
extern int g_gtmenu_trade_page_state;
void trade_draw_car_info();
void trade_draw_choice_boxes(int, int);
void trade_draw_card_check(int ot);
void trade_draw_loading(int ot);
void menu_font_select(int);
void menu_font_set_color(int);

void trade_draw_page(int ot)
{
    int page;

    menu_font_set_color(0x808080);
    menu_font_select(0);
    page = *(short *)&g_gtmenu_trade_page_state;
    switch (page) {
    case 4:
    case 5:
        trade_draw_car_info(ot);
        trade_draw_choice_boxes(ot, *(short *)&g_gtmenu_trade_selected_opt);
        break;
    case 1:
        trade_draw_card_check(ot);
        break;
    case 2:
        trade_draw_loading(ot);
        break;
    case 0:
    case 6:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
        trade_draw_choice_boxes(ot, *(short *)&g_gtmenu_trade_selected_opt);
        break;
    }
}
