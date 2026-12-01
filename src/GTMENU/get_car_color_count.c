#include "system_dat.h"

int get_car_color_count_gtmenu(int car_index)
{
    return *(unsigned char *)skip_pair_records(g_gtmenu_sysdat_car_colors_ptr, car_index);
}
