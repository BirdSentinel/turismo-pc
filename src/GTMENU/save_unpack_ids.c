/* Turns each garage car's code back from its stored form on the card. */
#include "garage_save.h"

void save_unpack_car_ids(GarageSave *save)
{
    int i;

    for (i = 0; i < save->count; i++) {
        save->cars[i].code--;
    }
}
