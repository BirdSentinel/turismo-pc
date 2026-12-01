extern short g_gtmenu_used_sell_dealer_id;
int garage_get_car();
int garage_get_car_price();
int garage_get_current_car();
int car_matches_maker();
void menu_font_select();
void menu_font_set_color();
int menu_font_draw_text();
int insert_commas();
void crt_sprintf_gtos_alias();

void used_sell_draw_price(int ot)
{
    unsigned int bonus = 0;
    unsigned int value;
    int car;
    long long total;
    char digits[128];
    char text[128];

#ifdef VERSION_EU
    const int y = 362;
#else
    const int y = 346;
#endif
    if (garage_get_current_car() < 0) {
        menu_font_set_color(0x808080);
        menu_font_select(1);
        menu_font_draw_text(ot, 420, y, "0");
    } else {
        car = garage_get_car(garage_get_current_car());
        value = garage_get_car_price(garage_get_current_car());
        if (car_matches_maker(car, g_gtmenu_used_sell_dealer_id))
            bonus = value / 10;
        total = (long long)(value >> 1);
        total += bonus;
        menu_font_set_color(0x808080);
        menu_font_select(1);
#if defined(VERSION_US) || defined(VERSION_EU)
        total /= 100;
#endif
        crt_sprintf_gtos_alias(digits, "%Ld", total);
        insert_commas(text, digits);
        menu_font_draw_text(ot, 420, y, text);
    }
}
