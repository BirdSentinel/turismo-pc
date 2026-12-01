/* Unpacks one entry of a PSLZ archive held in memory: its 12-byte entries begin at 0x10,
   each holding the entry's offset from the archive, its packed size and its size. */
int pslz_decompress();

int decompress_archive_entry(int archive, int index, int dst, int max_size)
{
    int entry;

    entry = archive + ((index << 1) + index << 2);
    return pslz_decompress(dst, archive + *(int *)(entry + 0x10), *(int *)(entry + 0x18), max_size);
}
