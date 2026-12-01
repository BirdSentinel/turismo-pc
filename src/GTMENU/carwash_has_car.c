extern int g_gtmenu_carwash_active_flag;

static int carwash_has_car(void)
{
    int v1;

    v1 = *(char *)&g_gtmenu_carwash_active_flag;
    return v1;
}
