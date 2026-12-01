/* Used-car lot: its number of sale cycles. */
#include "used_car_lot.h"

extern int g_gtmenu_used_car_lot_ptr;

static int used_car_cycle_count(void)
{
    return ((UsedCarLot *)g_gtmenu_used_car_lot_ptr)->cycle_count;
}
