/* Load a disc file into memory, allocating the buffer when none is given. */
#include <sys/types.h>
#include <libcd.h>

extern int errno;
int cd_file_query_gtend(char *name, CdlFILE *file);
int cd_read_sync();
int cd_lzss_decompress();
int heap_alloc();
void heap_free();

int cd_file_load(char *name, int buf, unsigned int src_len, unsigned int out_len)
{
    CdlFILE file;
    int ok_mask;
    int allocated;
    int lba;

    if (cd_file_query_gtend(name, &file) == -1) {
        return 0;
    }
    if (src_len == 0) {
        src_len = out_len;
        if (out_len == 0) {
            src_len = file.size;
        }
    }
    allocated = 0;
    if (buf == 0) {
        buf = heap_alloc(src_len);
        if (buf == 0) {
            errno = 12;
            return 0;
        }
        allocated = 1;
    }
    if (file.size < src_len) {
        src_len = file.size;
    }
    lba = CdPosToInt(&file.pos);
    if (out_len == 0) {
        if (cd_read_sync(buf, lba, src_len) != -1) {
            allocated = 0;
        }
    } else {
        if (cd_lzss_decompress(buf, lba << 11, src_len, out_len) != -1) {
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
