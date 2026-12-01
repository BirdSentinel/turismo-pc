void free_page_table();
int heap_free();

int free_page_node(int node)
{
    int v1;
    int v2;

    v1 = *(int *)node;
    if (*(int *)v1 == 0x8004) {
        free_page_table(v1);
        v2 = *(int *)node;
    } else {
        v2 = v1;
    }
    heap_free(v2);
    return heap_free(node);
}
