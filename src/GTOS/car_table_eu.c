#ifdef VERSION_EU
extern int g_gtos_sysdat_car_count;
extern int g_gtos_sysdat_car_names;
int pstr_skip();

int car_table_count(void)
{
    int v1;

    v1 = *(short *)&g_gtos_sysdat_car_count;
    return v1;
}

int car_display_name(int car_index)
{
    return pstr_skip(g_gtos_sysdat_car_names, car_index) + 1;
}
#endif
