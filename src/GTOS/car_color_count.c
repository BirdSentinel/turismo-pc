#include "car_color.h"

extern int g_gtos_sysdat_car_colors;
char *phalf_list_skip();

int car_color_count(int car)
{
    return ((struct CarColorTable *)phalf_list_skip(g_gtos_sysdat_car_colors, car))->count;
}
