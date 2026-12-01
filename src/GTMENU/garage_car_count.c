extern int g_gtmenu_garage_car_count;

int garage_car_count(void)
{
    int v1;

    v1 = *(short *)&g_gtmenu_garage_car_count;
    return v1;
}
