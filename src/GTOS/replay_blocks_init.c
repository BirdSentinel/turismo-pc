/* Replay save: sets up the replay header in the card buffer, and the block count the
   player chooses from 2 up to max_blocks. */
extern char *g_gtos_replay_header_ptr;
extern char *g_gtos_replay_card_buf_ptr;
extern signed char g_gtos_replay_alloc_blocks;
extern signed char g_gtos_replay_max_blocks;

void replay_blocks_init(char *buf, int max_blocks)
{
    int i;
    /* kept: the plain form compiles differently; cause not established */
    char **header = &g_gtos_replay_header_ptr;
    short *slot;

    g_gtos_replay_card_buf_ptr = buf;
    *header = buf + 512;
    g_gtos_replay_max_blocks = max_blocks;
    g_gtos_replay_alloc_blocks = 2;
    *(short *)(buf + 514) = 0;
    buf[512] = 0;
    slot = (short *)(*header + 3336);
    for (i = 0; i < 1024; i++) {
        *slot++ = 1024;
    }
}
