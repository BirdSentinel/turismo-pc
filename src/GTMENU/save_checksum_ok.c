unsigned int compute_state_checksum(unsigned char *data, unsigned int size);

int save_checksum_ok(unsigned char *save)
{
    return *(unsigned int *)(save + 0x6ba4) == compute_state_checksum(save, 0x6ba4);
}
