extern int g_gtmain_saved_odometer_dist;
extern short g_gtmain_car0_wear_factor;
void update_car_dirt_level(void)
{
    int v = ((long long)g_gtmain_saved_odometer_dist * 4096) / 600000;
    if (v >= 4096) {
        v = 4096;
    }
    g_gtmain_car0_wear_factor = v;
}
