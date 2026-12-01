#ifndef VERSION_EU
extern int g_gtos_sysdat_car_count;

int car_table_count(void)
{
    int v1;

    v1 = *(short *)&g_gtos_sysdat_car_count;
    return v1;
}
#endif
