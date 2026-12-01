extern char end[];
extern unsigned int g_boot_saved_sp;
extern unsigned int g_crt_heap_buf;
void heap_init_region(void *base, int size);

void heap_init(void)
{
    unsigned int start;
    unsigned int top;
    int size;

    start = (((unsigned int)(end + 15)) & ~15) | 0x80000000;
    top = ((g_boot_saved_sp - g_crt_heap_buf) & ~15) | 0x80000000;
    size = top - start;
    if (size < 0) {
        size = 0;
    }
    heap_init_region((void *)start, size);
}
