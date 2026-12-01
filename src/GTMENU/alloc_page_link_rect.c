int heap_alloc();
int crt_memset();

int alloc_page_link_rect(void)
{
    int v1;

    v1 = heap_alloc(0x30);
    crt_memset(v1, 0, 0x30);
    return v1;
}
