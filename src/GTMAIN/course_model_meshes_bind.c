struct CourseModelLodEntry {
    int pad;
    int idx;
};
struct CourseModelLodTable {
    unsigned short count;
    unsigned short pad;
    struct CourseModelLodEntry items[1];
};
struct CourseModelLodList {
    unsigned int count;
    struct CourseModelLodTable *ptrs[1];
};
struct RefList {
    int pad;
    int ptrs[1];
};
void lod_table_square_dists(void *);

void course_bind_model_meshes(struct CourseModelLodList *a0, struct RefList *a1)
{
    unsigned int n = a0->count;
    unsigned int i;
    for (i = 0; i < n; i++) {
        struct CourseModelLodTable *obj = a0->ptrs[i];
        unsigned int m;
        unsigned int j;
        lod_table_square_dists(obj);
        m = obj->count;
        for (j = 0; j < m; j++) {
            int idx = obj->items[j].idx;
            if (idx != -1) {
                obj->items[j].idx = a1->ptrs[idx];
            }
        }
    }
}
