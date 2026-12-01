#include "car_db.h"
#include "menu_overlays.h"

int garage_get_current_car(void);
void *garage_get_car(int);
void menu_font_set_color(int);
void menu_font_select(int);
void menu_font_draw_text(int, int, int, char *);
unsigned char *string_table_nth(unsigned char *, int);

void draw_current_car_name(int ot)
{
    struct CarDb *db = car_db_get_table(13);
    struct CarDbEntry *entries = db->entries;

    if (garage_get_current_car() >= 0) {
        unsigned short *car = garage_get_car(garage_get_current_car());
        MenuTextPosition pos;
        unsigned int model_name;

        menu_font_set_color(0x808080);
        menu_font_select(0);
        pos.s.x = 400;
        pos.s.y = 416;
#ifdef VERSION_EU
        pos.s.y += 16;
#endif
        model_name = entries[*car & 0xfff].model_name;
        menu_font_draw_text(ot, pos.s.x, pos.s.y,
                      (char *)string_table_nth(db->names->tab[model_name >> 16], model_name & 0xffff) + 1);
    }
}
