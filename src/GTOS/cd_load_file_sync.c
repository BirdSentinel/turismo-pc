/* Load a disc file into memory, decompressing it when out_len is given;
   a buffer is allocated when none is passed. */
#include <sys/types.h>
#include <libcd.h>

extern int g_crt_cwd_buf;
int cd_find_file();
int cd_read_sync();
int cd_lz77_decompress();
void heap_free();
int heap_alloc();

int cd_load_file_sync(char *path, int buf, u_long size, u_long out_len)
{
    CdlFILE file;
    int allocated;
    u_long file_size;
    int pos;
    int mask;

    if (cd_find_file(path, &file) == -1) {
        return 0;
    }
    if (size == 0 && (size = out_len) == 0) {
        size = file.size;
    }
    allocated = 0;
    if (buf == 0) {
        buf = heap_alloc(size);
        allocated = 1;
        if (buf == 0) {
            g_crt_cwd_buf = 12;
            return 0;
        }
    }
    file_size = file.size;
    if (file_size < size) {
        size = file_size;
    }
    pos = CdPosToInt(&file.pos);
    if (out_len == 0) {
        if (cd_read_sync(buf, pos, size) != -1) {
            allocated = 0;
        }
    } else {
        if (cd_lz77_decompress(buf, pos << 11, size, out_len) != -1) {
            allocated = 0;
        }
    }
    if (allocated != 0) {
        heap_free(buf);
        buf = 0;
    }
    mask = g_crt_cwd_buf == 0 ? -1 : 0;
    return mask & buf;
}
