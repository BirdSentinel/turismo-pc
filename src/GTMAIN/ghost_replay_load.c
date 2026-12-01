extern char g_gtmain_replay_ghost_buf[];
void reset_loaded_cars();
int replay_block_byte_size();
int copy_replay_buffer();

static void load_ghost_replay_buffer(int replay_buf)
{
    int v1;

    v1 = replay_block_byte_size(replay_buf);
    copy_replay_buffer((int)g_gtmain_replay_ghost_buf, replay_buf, v1);
    reset_loaded_cars();
}
asm("\t.globl\tload_as_ghost\nload_as_ghost = load_ghost_replay_buffer\n");
