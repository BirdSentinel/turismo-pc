#ifdef VERSION_US
/* The machine name string for a car index. */
extern int g_gtos_us_sysdat_car_names;
int pstr_skip();

int machine_name(int car)
{
    return pstr_skip(g_gtos_us_sysdat_car_names, car) + 1;
}
#endif
