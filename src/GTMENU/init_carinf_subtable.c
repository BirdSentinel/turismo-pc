/* Car database loading: point a table at the string table that follows its entries. */
#include "carinf_db.h"

void init_string_table_ptrs(int *);

void init_carinf_subtable(CarinfTable *table)
{
    char *entries = (char *)(table + 1);
    int size = table->count * table->entry_size;
    int *strings = (int *)(entries + size);

    table->strings = strings;
    init_string_table_ptrs(strings);
}
