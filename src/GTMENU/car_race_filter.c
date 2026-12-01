#include "car_db.h"

extern char *g_gtmenu_lightweight_eligible_cars[];
extern int strcmp(const char *, const char *);

int car_matches_race_filter(const unsigned short *car, int field, int value)
{
    int matched = 0;
    const struct CarDbEntry *record;
    char maker;
    int i;
    int flag;
    const char *name;

    record = car_db_get_table(13)->entries;
    record += car[0] & 0xfff;
    switch (field) {
    case 0:
        maker = record->code[0];
        if (value == 0 && (maker == 't' || maker == 'n' || maker == 'a' ||
                           maker == 'm' || maker == 's' || maker == 'h')) {
            matched = 1;
            break;
        }
        if (value == 1 && (maker == 'c' || maker == 'd')) {
            matched = 1;
            break;
        }
        if (value == 2 && (maker == 'l' || maker == 'v')) {
            matched = 1;
        }
        break;
    case 1:
        if (value == record->drivetrain) {
            matched = 1;
        }
        break;
    case 4:
        flag = car[17];
        if (flag != 0) {
        matched = 1;
        }
        break;
    case 2:
        flag = record->flag;
    if (flag != 0) {
            matched = 1;
        }
        break;
    case 3:
        for (i = 0; !matched; i++) {
            name = g_gtmenu_lightweight_eligible_cars[i];
            if (name == 0) {
                break;
            }
            if (strcmp(record->code, name) == 0) {
                matched = 1;
            }
        }
        break;
    }
    return matched;
}
