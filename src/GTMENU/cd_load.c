#include <sys/types.h>
#include <libcd.h>

extern int errno;
int cd_search_file();
int cd_read_sectors_sync();
int cd_read_lz_stream();
int heap_alloc();
void heap_free();

int cd_load_file(char *path, int buf, unsigned int size, unsigned int unpacked_size)
{
    CdlFILE file;
    int ok_mask;
    int allocated;
    int lba;

    if (cd_search_file(path, &file) == -1) {
        return 0;
    }
    if (size == 0) {
        size = unpacked_size;
        if (unpacked_size == 0) {
            size = file.size;
        }
    }
    allocated = 0;
    if (buf == 0) {
        buf = heap_alloc(size);
        if (buf == 0) {
            errno = 0xc;
            return 0;
        }
        allocated = 1;
    }
    if (file.size < size) {
        size = file.size;
    }
    lba = CdPosToInt(&file.pos);
    if (unpacked_size == 0) {
        if (cd_read_sectors_sync(buf, lba, size) != -1) {
            allocated = 0;
        }
    } else {
        if (cd_read_lz_stream(buf, lba << 11, size, unpacked_size) != -1) {
            allocated = 0;
        }
    }
    if (allocated != 0) {
        heap_free(buf);
        buf = 0;
    }
    ok_mask = -(errno == 0);
    return ok_mask & buf;
}
