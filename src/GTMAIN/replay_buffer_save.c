extern char g_gtmain_replay_primary_buf[];
extern unsigned char g_gtmain_replay_primary_event_kind;
int replay_block_byte_size(char *);
void crt_memcpy(char *, char *, int);

void save_replay_buffer(char *a0)
{
    char *src = g_gtmain_replay_primary_buf;
    int n = replay_block_byte_size(src);
    crt_memcpy(a0, src, n);
    if (g_gtmain_replay_primary_event_kind == 2) {
        int n2 = replay_block_byte_size(g_gtmain_replay_primary_buf + 9044);
        crt_memcpy(a0 + n, g_gtmain_replay_primary_buf + 9044, n2);
    }
}
