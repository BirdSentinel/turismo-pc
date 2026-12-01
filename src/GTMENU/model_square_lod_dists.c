/* Squares each level of detail's switch distance, after dropping its low 14 bits. */
#include "model_lod.h"

void model_square_lod_dists(ModelLodTable *table)
{
    int i;
    int count = table->count;

    for (i = 0; i < count; i++) {
        int dist = table->lods[i].dist >> 14;
        table->lods[i].dist = dist * dist;
    }
}
