#ifndef GTMENU_GARAGE_SAVE_H
#define GTMENU_GARAGE_SAVE_H

#include "garage_car.h"

/* The game data as written to a memory card. On the card each car's code is
 * stored one higher than in memory. */
typedef struct {
    char header_prefix_padding[4];
    int credits;
    int game_day;
    char pad0c[0xc];
    short current_car;
    short count;
    int car_prices[100];
    GarageCar cars[100];
    char pad272c[0x4478];
    unsigned int checksum;
} GarageSave;

#endif
