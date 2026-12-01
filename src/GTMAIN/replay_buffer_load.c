extern char g_gtmain_replay_primary_buf[];
extern char g_gtmain_replay_ghost_buf[];
int replay_block_byte_size(char *);
void copy_replay_buffer(char *, char *, int);

void load_replay_buffer(char *a0)
{
    int n = replay_block_byte_size(a0);
    copy_replay_buffer(g_gtmain_replay_primary_buf, a0, n);
    if ((unsigned char)a0[817] == 2) {
        a0 += n;
        copy_replay_buffer(g_gtmain_replay_ghost_buf, a0, replay_block_byte_size(a0));
    }
}
asm("\t.globl\tload_as_replay\nload_as_replay = load_replay_buffer\n");
