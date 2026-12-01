/* Maker special-car links: a link to a maker's SPECIAL page opens that maker's special car. */
#include "special_car_link.h"

extern SpecialCarLink g_gtmenu_special_car_link_table[];
extern unsigned short g_gtmenu_cur_page_id;
int menu_play_sfx_gtmenu();
int car_db_find_by_code();
void carinfo_open_car();
int find_carcode_index();
int gtmenu_strcasecmp();

int special_car_command(const char *command)
{
    int found;
    int i;
    SpecialCarLink *table;
    SpecialCarLink *link;

    found = 0;
    i = 0;
    table = g_gtmenu_special_car_link_table;
    while (found == 0 && i < 6) {
        link = (SpecialCarLink *)((i * sizeof(*table)) + (unsigned long)table);
        if (gtmenu_strcasecmp(command, link->page) == 0) {
            if (find_carcode_index(link->car) >= 0) {
                menu_play_sfx_gtmenu(5);
                carinfo_open_car(car_db_find_by_code(link->car) & 0xffff, g_gtmenu_cur_page_id);
            } else {
                menu_play_sfx_gtmenu(6);
            }
            found = 1;
        }
        ++i;
    }
    return found;
}
