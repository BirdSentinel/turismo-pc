/* The bytes a replay block takes in the buffer, a multiple of four. */
int replay_block_byte_size(char *replay)
{
    return *(unsigned short *)(replay + 0x34c) + 0x356 & -4;
}
