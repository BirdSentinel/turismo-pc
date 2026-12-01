/* Turns a model table's level-of-detail distances into squared distances after loading. */

/* dist is q14 as loaded, an integer square after lod_table_square_dists. */
struct LodTable {
    unsigned short count;
    unsigned short after_count_padding;
    struct {
        int dist;
        void *model;
    } level[1];
};

void lod_table_square_dists(struct LodTable *table)
{
    int i;
    int count = table->count;

    for (i = 0; i < count; i++) {
        int dist = table->level[i].dist >> 14;
        table->level[i].dist = dist * dist;
    }
}
asm("\t.globl\tmodel_lod_square_dists\nmodel_lod_square_dists = lod_table_square_dists\n");
