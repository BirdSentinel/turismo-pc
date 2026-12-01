extern int g_gtmain_sysdat_car_count;

int car_count(void)
{
    int v1;

    v1 = *(short *)&g_gtmain_sysdat_car_count;
    return v1;
}
