#ifdef VERSION_EU
void shop_lists_clear();
void car_list_add_trade_garage();
void rebuild_garage_catalogs_eu(void)
{
    shop_lists_clear();
    car_list_add_trade_garage();
}
#endif
