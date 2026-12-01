#include "car_db.h"

int strcmp(char *, char *);

unsigned short car_db_find_by_code(char *name)
{
    struct CarDb *db = car_db_get_table(13);
    struct CarDbEntry *entries = db->entries;
    int found = -1;
    int i;

    for (i = 0; i < db->count && found < 0; i++) {
        if (strcmp(entries[i].code, name) == 0) {
            found = i;
        }
    }
    if (found < 0) {
        found = 0;
    }
    return found;
}
