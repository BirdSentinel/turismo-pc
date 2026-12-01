/* Car database: a car's colour name, looked up in the colour table by the colour's code letter. */
#include "carinf_db.h"

typedef struct {
    unsigned short car;     /* car index + 1 */
    char codes[16];         /* colour code letters */
    int names[16];          /* string keys: group << 16 | string */
} CarColorEntry;

int string_table_nth(int, int);

int get_car_color_name(int car, char code, CarinfDb *db)
{
    CarinfTable *table;
    CarColorEntry *entry;
    int i;
    char key;

    key = code | 0x20;
    table = (CarinfTable *)((char *)db + db->tables[CARINF_COLOR_TABLE].offset);
    entry = (CarColorEntry *)(table + 1);
    for (i = 0; i < (int)table->count; i++, entry++) {
        if (car == entry->car) {
            break;
        }
    }
    if (i != table->count) {
        char *codes = entry->codes;
        int *names = entry->names;
        for (i = 0; i < 16; i++, names++) {
            if (*codes++ == key) {
                int name = *names;
                return string_table_nth(table->strings[(name >> 16) + 1], name & 0xffff) + 1;
            }
        }
    }
    return 0;
}
