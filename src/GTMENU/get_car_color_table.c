#include "system_dat.h"

int get_car_color_table(int car_idx)
{
    return (int)skip_pair_records(g_gtmenu_sysdat_car_colors_ptr, car_idx);
}
