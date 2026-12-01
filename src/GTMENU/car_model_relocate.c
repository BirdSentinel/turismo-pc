struct Mdl;
struct ModelEntry {
    int id;
    struct Mdl *model;
};
struct ModelSet {
    char header[56];
    void *tail;
    unsigned short count;
    unsigned short pad;
    struct ModelEntry entries[1];
};
char *car_model_relocate_mesh(char *);
void car_model_patch_tpage(struct Mdl *, int);
void *model_relocate_wheel_data(char *);
void model_square_lod_dists(int);
void car_model_relocate_gtmenu(void *base, int clut)
{
    struct ModelSet *set = (struct ModelSet *)base;
    int i;
    int count = set->count;
    char *p = (char *)base + (64 + count * 8);

    for (i = 0; i < count; i++) {
        set->entries[i].model = (struct Mdl *)p;
        p = car_model_relocate_mesh(p);
    }
    model_square_lod_dists((int)&set->count);
    set->tail = p;
    model_relocate_wheel_data(p);
    for (i = 0; i < count; i++) {
        car_model_patch_tpage(set->entries[i].model, clut);
    }
}
