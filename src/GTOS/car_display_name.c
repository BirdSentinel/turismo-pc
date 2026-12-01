#ifndef VERSION_EU
extern int g_gtos_sysdat_car_names;
int pstr_skip();

int car_display_name(int index)
{
    return pstr_skip(g_gtos_sysdat_car_names, index) + 1;
}
#endif
