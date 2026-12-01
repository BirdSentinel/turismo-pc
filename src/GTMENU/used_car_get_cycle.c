/* Used-car lot: the maker lists of one sale cycle. */
#include "used_car_lot.h"

extern int g_gtmenu_used_car_lot_ptr;

int used_car_get_cycle(int cycle)
{
    UsedCarLot *lot = (UsedCarLot *)g_gtmenu_used_car_lot_ptr;

    return (int)lot + lot->cycle_offsets[cycle];
}
