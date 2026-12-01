#ifdef VERSION_US
extern int g_gtmenu_us_carwash_active_flag;
int carwash_has_car_us(void)
{
    int v1;

    v1 = *(char *)&g_gtmenu_us_carwash_active_flag;
    return v1;
}
#endif
