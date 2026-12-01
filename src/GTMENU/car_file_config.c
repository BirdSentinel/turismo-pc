/* Configuration for the car.file loader. */
#include "car_file_config.h"

extern short g_gtmenu_car_file_tpage_limit;
extern short g_gtmenu_car_file_clut_limit;

void configure_car_file(char *path, const unsigned short *tpages,
                        const unsigned short *cluts, int tpage_limit,
                        unsigned short clut_limit)
{
    g_gtmenu_car_file_path = path;
    g_gtmenu_car_file_tpages = tpages;
    g_gtmenu_car_file_cluts = cluts;
    g_gtmenu_car_file_tpage_limit = tpage_limit;
    g_gtmenu_car_file_clut_limit = clut_limit;
}
