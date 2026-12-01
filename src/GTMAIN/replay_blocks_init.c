extern char *g_gtmain_mc_replay_header_ptr;
extern char *g_gtmain_mc_replay_buf_ptr;
extern signed char g_gtmain_replay_folder_blocks;
extern signed char g_gtmain_replay_folder_max_blocks;

void mc_init_replay_blocks(char *buf, int max_blocks)
{
    int i;
    char **header = &g_gtmain_mc_replay_header_ptr;
    short *sector_link;
    g_gtmain_mc_replay_buf_ptr = buf;
    *header = buf + 512;
    g_gtmain_replay_folder_max_blocks = max_blocks;
    g_gtmain_replay_folder_blocks = 2;
    *(short *)(buf + 514) = 0;
    buf[512] = 0;
    sector_link = (short *)(*header + 3336);
    for (i = 0; i < 1024; i++) {
        *sector_link++ = 1024;
    }
}
