typedef struct Node {
    unsigned short a;
    unsigned short b;
    struct Node *pa;
    struct Node *pb;
    char pad[136];
    char *p148;
    char *p152;
    char *p156;
    char *p160;
} Node;

typedef struct {
    int pad;
    unsigned short count;
    unsigned short tex_entry_count;
    char *tail;
    Node *nodes[1];
} Model;

extern char *course_fixup_block_mesh(char *p);
extern void *course_skip_wall_edges(int *a0);
extern unsigned int *course_fixup_surface_grid(void *block, void *offsets);
extern void *course_skip_vis_list(unsigned short *a0);

int course_fixup_blocks(Model *m)
{
    int i;
    int n = m->count;
    char *p = (char *)&m->nodes[n];
    Node *node;
    char *end;
    int k;

    for (i = 0; i < n; i++) {
        m->nodes[i] = (Node *)p;
        node = (Node *)p;
        p = course_fixup_block_mesh(p + sizeof(Node));
        node->p148 = p;
        p = course_fixup_block_mesh(p);
        node->p152 = p;
        p = course_skip_wall_edges((int *)p);
        node->p156 = p;
        p = (char *)course_fixup_surface_grid(p, node);
        node->p160 = p;
        p = course_skip_vis_list((unsigned short *)p);
    }
    m->tail = p;
    end = (char *)(m->tex_entry_count * 32 + (unsigned long)p);
    p = end;
    k = *(int *)p;
    p += 4;
    p += k * 16;
    n = m->count;
    for (i = 0; i < n; i++) {
        node = m->nodes[i];
        k = node->a;
        if (k != -1)
            node->pa = m->nodes[k];
        else
            node->pa = 0;
        k = node->b;
        if (k != -1)
            node->pb = m->nodes[k];
        else
            node->pb = 0;
    }
    return (int)p;
}
