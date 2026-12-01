/* Unpacks one member of a loaded pack file into dst. */
void *lz_decompress(void *, void *, int);

/* A pack file: 16 header bytes, then one entry per member; offset is from
   the start of the pack and size is the member's packed size. */
struct PackEntry {
    int offset;
    int compressed_size;
    int size;
};
struct Pack {
    int archive_header[4];
    struct PackEntry entries[1];
};

int pack_decompress_entry(int pack, int idx, int dst, int unused)
{
    struct Pack *p;

    p = (struct Pack *)pack;
    return (int)lz_decompress((void *)dst, (char *)pack + p->entries[idx].offset, p->entries[idx].size);
}
