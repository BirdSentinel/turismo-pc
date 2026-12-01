typedef struct {
    char *first;
    char *lists[8];
    char *tailA;
    char *tailB;
    int firstCount;
    unsigned short counts[8];
    unsigned short tailACount;
    unsigned short tailBCount;
} ListLayout;

unsigned char k_gtmain_course_prim_list_strides[8] = { 12, 12, 20, 24, 12, 12, 20, 24 };

char *course_fixup_block_mesh(char *p)
{
    ListLayout *layout = (ListLayout *)p;
    int i;
    char *end;

    p += sizeof(*layout);
    layout->first = p;
    end = (char *)(layout->firstCount * 8 + (unsigned long)p);
    p = end;
    for (i = 0; i < 8; i++) {
        layout->lists[i] = p;
        p += layout->counts[i] * k_gtmain_course_prim_list_strides[i];
    }
    layout->tailA = p;
    end = (char *)(layout->tailACount * 16 + (unsigned long)p);
    p = end;
    layout->tailB = p;
    return (char *)(layout->tailBCount * 20 + (unsigned long)p);
}
