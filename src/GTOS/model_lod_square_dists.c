/* Model set: squares each level of detail's switch distance, after dropping its low 14 bits. */
#include "model_lod.h"

void model_lod_square_dists(int table)
{
    ModelLodTable *lod_table = (ModelLodTable *)table;
    int i;
    int n = lod_table->count;

    for (i = 0; i < n; i++) {
        int dist = lod_table->lods[i].dist >> 14;
        lod_table->lods[i].dist = dist * dist;
    }
}
