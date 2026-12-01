#include "car_color.h"

int find_car_color_code(int color, struct CarColorTable *tab)
{
    int i;

    for (i = 0; i < tab->count; i++) {
        if (color == tab->entries[i].color) {
            return tab->entries[i].code;
        }
    }
    return 0;
}
