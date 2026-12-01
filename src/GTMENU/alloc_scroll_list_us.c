#ifdef VERSION_US
int heap_alloc();
int crt_memset();
int alloc_scroll_list_us_gtmenu_us(void)
{
    int v1;

    v1 = heap_alloc(0x18);
    if (v1 != 0) {
        crt_memset(v1, 0, 0x18);
    }
    return v1;
}
#endif
