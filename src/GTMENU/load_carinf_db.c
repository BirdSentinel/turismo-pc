/* Car database loading: read the file and point each of its tables at its strings. */
#include "carinf_db.h"

int get_carinf_filename(void);
int get_carinf_load_size(void);
CarinfDb *cd_load_file_retry(int, int, int, int);
void init_carinf_subtable(CarinfTable *);

CarinfDb *load_carinf_db(int buf)
{
    int name = get_carinf_filename();
    int size = get_carinf_load_size();
    CarinfDb *db = cd_load_file_retry(name, buf, 0, size);

    if (db != 0) {
        int i;
        for (i = 0; i < CARINF_TABLE_COUNT; i++) {
            init_carinf_subtable((CarinfTable *)((char *)db + db->tables[i].offset));
        }
    }
    return db;
}
