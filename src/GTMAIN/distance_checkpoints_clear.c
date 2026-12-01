extern char g_gtmain_dist_checkpoint_times[];
int crt_memset();

void clear_distance_checkpoint_times(void)
{
    crt_memset((int)g_gtmain_dist_checkpoint_times, 0, 0x14);
}
