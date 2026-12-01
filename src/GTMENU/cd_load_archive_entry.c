#include "archive.h"

int cd_search_file();
int cd_read_sectors_sync();
int cd_read_lz_stream();
int heap_alloc();
int CdPosToInt();

void *cd_load_archive_entry(char *name, ArchiveHeader *header, int base_sector, int index, void *dst, unsigned int max_size)
{
    int cdfile[6];
    char buf[2048];
    unsigned int size;
    unsigned int offset;
    unsigned int comp_size;
    int sector;
    int ret;

    for (;;) {
        while (cd_search_file(name, cdfile) == -1) {
        }
        if (header == 0) {
            base_sector = CdPosToInt(cdfile);
            sector = (int)(index * sizeof(ArchiveEntry) + 16) / 2048;
            if (cd_read_sectors_sync(buf, base_sector + sector, 2048) == -1) {
                continue;
            }
            header = (ArchiveHeader *)(buf - sector * 2048);
        }
        size = header->entries[index].size;
        offset = header->entries[index].offset;
        comp_size = header->entries[index].comp_size;
        if (max_size != 0 && max_size < size) {
            size = max_size;
        }
        if (dst == 0) {
            dst = (void *)heap_alloc(size);
            if (dst == 0) {
                return 0;
            }
        }
        if ((header->flags & ARCHIVE_COMPRESSED) == 0) {
            ret = cd_read_sectors_sync(dst, base_sector + (offset / 2048), size);
        } else {
            ret = cd_read_lz_stream(dst, (base_sector * 2048) + offset, comp_size, size);
        }
        if (ret != -1) {
            return dst;
        }
    }
}
