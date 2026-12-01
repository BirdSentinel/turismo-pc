/* Remove a car from the player's garage, closing the gap in its cars and prices; -1 when the garage is empty. */
#include "garage_save.h"

int crt_memcpy();

extern char g_gtmenu_gtos_player_state[];
extern short g_gtmenu_garage_car_count;

int garage_remove_car(int index)
{
    int i;
    int count = g_gtmenu_garage_car_count;
    char *state = g_gtmenu_gtos_player_state;
    GarageCar *cars = ((GarageSave *)(state + 0x40))->cars;
    int *prices = ((GarageSave *)(state + 0x40))->car_prices;

    if (count == 0) {
        return -1;
    }
    for (i = index; i < count - 1; i++) {
        crt_memcpy(&cars[i], &cars[i + 1], sizeof(GarageCar));
        prices[i] = prices[i + 1];
    }
    ((GarageSave *)(state + 0x40))->count--;
    return 0;
}
