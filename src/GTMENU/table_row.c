/* Row lookup in the car and part database. */
#include "part_table.h"

char *table_row(int table, int id, struct DbHdr *db)
{
    struct Tab *tab = (struct Tab *)((char *)db + db->ents[table].off);
    return tab->data + (id - 1) * tab->stride;
}
