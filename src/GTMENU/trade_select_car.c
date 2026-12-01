/* Takes the highlighted garage car for trading: records it, its name, the value of its
 * fitted parts and its price in the trade state. */
/* The trade state from its selection on: +26 the chosen car, +30 its name, +94 its parts'
 * value, +102 its price (long longs). */
extern char g_gtmenu_trade_selected_opt[];
extern int g_gtmenu_trade_save_buf_ptr;
char *format_car_name(unsigned short *car, char *dst);
int car_fitted_parts_value();
int trade_garage_get_price(int idx);

void trade_select_car(void)
{
    char *trade;
    int idx;
    int car;

    /* kept: the plain form compiles differently; cause not established */
    trade = g_gtmenu_trade_selected_opt;
    __asm__("" : "=r"(trade) : "0"(trade));
    idx = *(short *)trade;
    car = idx * 96 + 940;
    __asm__("" : "=r"(car) : "0"(car));
    car += g_gtmenu_trade_save_buf_ptr;
    *(int *)(trade + 26) = car;
    format_car_name((unsigned short *)car, trade + 30);
    *(long long *)(trade + 94) = car_fitted_parts_value(car);
    *(long long *)(trade + 102) = (unsigned int)trade_garage_get_price(idx);
}
