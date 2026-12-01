#ifdef VERSION_EU
extern int g_gtmenu_eu_carwash_active_flag;
int carwash_has_car_eu(void)
{
    int v1;

    v1 = *(char *)&g_gtmenu_eu_carwash_active_flag;
    return v1;
}
#endif
