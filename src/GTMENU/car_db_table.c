/* Finds a table of the car database file by its directory slot. */
#include "carinf_db.h"

extern int g_gtmenu_car_db_ptr;

int car_db_get_table(int idx)
{
    CarinfDb *db;

    db = (CarinfDb *)g_gtmenu_car_db_ptr;
    return (int)db + db->tables[idx].offset;
}
