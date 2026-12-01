/* The number of music tracks the loaded system.dat lists. */

extern char g_system_dat_buf[];

int system_dat_music_count_gtend(void)
{
    return *(short *)(g_system_dat_buf + 0x12);
}
