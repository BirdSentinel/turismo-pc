extern int g_gtmain_sysdat_car_colors;
int packed_u16_list_at();

int car_paint_count(int car_idx)
{
    return *(unsigned char *)packed_u16_list_at(g_gtmain_sysdat_car_colors, car_idx);
}
