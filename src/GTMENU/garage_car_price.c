extern int g_gtmenu_garage_car_prices[];

int garage_get_car_price(int car_index)
{
    int *base = g_gtmenu_garage_car_prices;

    if (car_index < 0) {
        return 0;
    }
    return base[car_index];
}
