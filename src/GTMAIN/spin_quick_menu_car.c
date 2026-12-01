extern short g_gtmain_quick_menu_car_yaw;

void spin_quick_menu_car(void)
{
    short v = g_gtmain_quick_menu_car_yaw + 10;
    g_gtmain_quick_menu_car_yaw = v;
    if (v >= 4096) {
        g_gtmain_quick_menu_car_yaw = v - 4096;
    }
}
