/* Car models: relocate a mesh's tables in place after loading, and set its textured primitives' page. */

/* A mesh's 80-byte header; its two tables of 8-byte entries and eight primitive lists follow it.
   Lists 4..7 hold textured primitives. */
typedef struct {
    void *table0;
    void *table1;
    char *prims[8];
    unsigned short table0_count;
    unsigned short table1_count;
    unsigned short prim_counts[8];
    char header_tail_padding[20];
} CarModelMesh;

typedef struct {
    unsigned int before_tpage_padding[5];
    unsigned int before_page_bits : 16;
    unsigned int page : 5;
    unsigned int after_page_bits : 11;
} CarModelPrim;

static const unsigned short k_gtmenu_model_prim_strides[8] = { 0x10, 0x10, 0x18, 0x1c, 0x1c, 0x1c, 0x24, 0x28 };

char *car_model_relocate_mesh(char *p)
{
    CarModelMesh *mesh = (CarModelMesh *)p;
    unsigned int count0, count1;
    int i;

    p += sizeof(CarModelMesh);
    count0 = mesh->table0_count;
    count1 = mesh->table1_count;
    mesh->table0 = p;
    p = (char *)mesh->table0 + count0 * 8;
    mesh->table1 = p;
    p = (char *)mesh->table1 + count1 * 8;
    for (i = 0; i < 8; i++) {
        /* kept: mesh->prims[i] compiles with the addu operands swapped */
        *(char **)((char *)mesh + (i << 2) + 8) = p;
        p += mesh->prim_counts[i] * k_gtmenu_model_prim_strides[i];
    }
    return p;
}

void car_model_patch_tpage(CarModelMesh *mesh, int page)
{
    int i;
    int j;
    int count;
    int stride;
    char *p;

    for (i = 0; i < 8; i++) {
        if ((i & 4) != 0) {
            /* kept: mesh->prims[i] compiles with the addu operands swapped */
            p = *(char **)((char *)mesh + (i << 2) + 8);
            count = mesh->prim_counts[i];
            stride = k_gtmenu_model_prim_strides[i];
            for (j = 0; j < count; j++) {
                ((CarModelPrim *)p)->page = page;
                p += stride;
            }
        }
    }
}
