/* Relocates a loaded model set: each model's parts, the shared tail block, then each model's CLUT. */
#include "model.h"

struct ModelEntry {
    int id;
    struct Model *model;
};

struct ModelSet {
    char header[56];
    void *tail;
    unsigned short count;
    unsigned short pad;
    struct ModelEntry entries[1];
};

char *model_relocate(char *);
void model_set_clut(struct Model *, unsigned int);
void model_lod_square_dists(int);
void *model_tail_relocate(char *);

void model_set_relocate(char *base, unsigned int clut)
{
    struct ModelSet *set = (struct ModelSet *)base;
    int i;
    int count = set->count;
    char *p = base + (64 + count * 8);

    for (i = 0; i < count; i++) {
        set->entries[i].model = (struct Model *)p;
        p = model_relocate(p);
    }
    model_lod_square_dists((int)&set->count);
    set->tail = p;
    model_tail_relocate(p);
    for (i = 0; i < count; i++) {
        model_set_clut(set->entries[i].model, clut);
    }
}
