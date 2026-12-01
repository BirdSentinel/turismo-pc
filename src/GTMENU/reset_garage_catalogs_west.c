#if defined(VERSION_US) || defined(VERSION_EU)
void shop_lists_clear();
void garage_cache_refresh_stub();
void reset_garage_catalogs_west(void)
{
    shop_lists_clear();
    garage_cache_refresh_stub();
}
#endif
