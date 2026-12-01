extern char g_gtmain_flare_alloc_bitmap[];
int crt_memset();

void clear_smoke_particles(void)
{
    crt_memset((int)g_gtmain_flare_alloc_bitmap, 0, 0x10);
}
