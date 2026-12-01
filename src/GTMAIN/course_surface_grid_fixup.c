typedef struct {
    int pad[2];
    unsigned short counts[16];
    unsigned int *lists[16];
    unsigned int entries[1];
} ListBlock;

typedef struct {
    int pad[42];
    int offsets[8];
} ListOffsets;

extern unsigned char k_gtmain_course_prim_list_strides[];

unsigned int *course_fixup_surface_grid(ListBlock *block, ListOffsets *offsets)
{
    unsigned int *entry = block->entries;
    int i;
    int j;

    for (i = 0; i < 16; i++) {
        block->lists[i] = entry;
        for (j = 0; j < block->counts[i]; j++) {
            unsigned int word = *entry;
            int type = (word >> 16) & 7;
            *entry++ = k_gtmain_course_prim_list_strides[type] * (word & 0xffff) + offsets->offsets[type];
        }
    }
    return entry;
}
