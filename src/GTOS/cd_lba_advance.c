/* The sector that follows size bytes read from sector lba (2048-byte sectors). */
int cd_lba_advance(int lba, int size)
{
    return lba + ((unsigned int)(size + 0x7ff) >> 11);
}
