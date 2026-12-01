/* A garage car's name from the car database: its model name, then a space and its suffix name unless that begins with '-'. */
#include "car_db.h"

unsigned char *string_table_nth(unsigned char *, int);
char *crt_strcpy(char *, const char *);
char *crt_strcat(char *, const char *);

char *format_car_name(unsigned short *car, char *dst)
{
    struct CarDb *db = car_db_get_table(13);
    struct CarDbEntry *entries = db->entries;
    char *model;
    char *suffix;

    model = (char *)string_table_nth(db->names->tab[entries[*car & 0xfff].model_name >> 16], entries[*car & 0xfff].model_name & 0xffff) + 1;
    suffix = (char *)string_table_nth(db->names->tab[entries[*car & 0xfff].suffix_name >> 16], entries[*car & 0xfff].suffix_name & 0xffff) + 1;
    crt_strcpy(dst, model);
    if (*suffix != '-') {
        crt_strcat(dst, " ");
        crt_strcat(dst, suffix);
    }
    return dst;
}
