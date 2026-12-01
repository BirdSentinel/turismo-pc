extern int g_gtmain_replay_primary_buf;
int replay_block_byte_size(char *);

int replay_total_byte_size(void)
{
    unsigned char *data = (unsigned char *)&g_gtmain_replay_primary_buf;
    int size = replay_block_byte_size((char *)data);
    int extra = 0;

    if (data[817] == 2)
        extra = replay_block_byte_size((char *)(data + 9044));
    return size + extra;
}
