extern int g_gtmain_sysdat_car_names;
int packed_str_at();

int car_name_by_index(int car_index)
{
    return packed_str_at(g_gtmain_sysdat_car_names, car_index) + 1;
}
