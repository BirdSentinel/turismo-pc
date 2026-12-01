/* XA streaming: the sector after a stream of SIZE bytes starting at sector START. */
int xa_end_sector(int start, int size)
{
    return start + ((unsigned int)(size + 0x7ff) >> 0xb);
}
