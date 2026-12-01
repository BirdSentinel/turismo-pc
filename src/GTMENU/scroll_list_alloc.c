int heap_alloc();
int crt_memset();

int scroll_list_alloc_gtmenu(void)
{
    int v1;

    v1 = heap_alloc(0x18);
    if (v1 != 0) {
        crt_memset(v1, 0, 0x18);
    }
    return v1;
}
