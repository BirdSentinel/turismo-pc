static int k_gtmain_scene_bucket_strides[7] = { 12, 12, 20, 24, 24, 24, 32 };

typedef struct {
    int base;
    int tab[8];
    int a;
    int b;
    unsigned short n;
    unsigned short pad;
    unsigned short count[8];
    unsigned short na;
    unsigned short nb;
} Pool;

void *course_mesh_pool_relocate(void *q)
{
    Pool *p = q;
    int i;

    q = (void *)((int)q + 88);
    p->base = (int)q;
    q = (void *)(p->base + p->n * 8);
    for (i = 0; i < 8; i++) {
        *(int *)((int)p + (i << 2) + 4) = (int)q;
        q = (void *)(p->count[i] * k_gtmain_scene_bucket_strides[i] + (int)q);
    }
    p->a = (int)q;
    q = (void *)(p->a + p->na * 28);
    p->b = (int)q;
    return (void *)(p->nb * 20 + (int)q);
}
