extern int g_gtmain_sysdat_car_colors;
int packed_u16_list_at();

int car_color_table(int car)
{
    return packed_u16_list_at(g_gtmain_sysdat_car_colors, car);
}
