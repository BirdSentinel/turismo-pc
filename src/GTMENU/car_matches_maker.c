#include "car_db.h"

int car_matches_maker(unsigned short *car, int manufacturer)
{
    struct CarDbEntry *entries;
    char code;

    entries = car_db_get_table(13)->entries;
    code = entries[*car & 0xfff].code[0];
    if (code == 't' && manufacturer == 1)
        return 1;
    if ((code == 'n' && manufacturer == 2) ||
        (code == 'a' && manufacturer == 3) ||
        (code == 'm' && manufacturer == 5) ||
        (code == 'h' && manufacturer == 6) ||
        (code == 's' && manufacturer == 4) ||
        (code == 'l' && manufacturer == 7) ||
        (code == 'd' && manufacturer == 10) ||
        (code == 'v' && manufacturer == 9) ||
        (code == 'c' && manufacturer == 8))
        return 1;
    return 0;
}
