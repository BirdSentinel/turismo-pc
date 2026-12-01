extern int g_gtmenu_garage_car_count;

static void garage_set_car_count(int count)
{
    *(short *)&g_gtmenu_garage_car_count = count;
}
