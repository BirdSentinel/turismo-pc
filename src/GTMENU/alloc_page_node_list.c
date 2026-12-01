int heap_alloc();
int crt_memset();

int alloc_page_node_list(void)
{
    int v1;

    v1 = heap_alloc(8);
    crt_memset(v1, 0, 8);
    return v1;
}
