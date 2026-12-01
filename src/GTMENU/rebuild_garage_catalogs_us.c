#ifdef VERSION_US
void shop_lists_clear();
void car_list_add_trade_garage();
void rebuild_garage_catalogs_us(void)
{
    shop_lists_clear();
    car_list_add_trade_garage();
}
#endif
