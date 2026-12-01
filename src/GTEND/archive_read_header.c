/* Read an archive's header: the fixed part and its entry table. */
#include <sys/types.h>
#include <libcd.h>
#include "archive.h"

int cd_file_query_gtend(char *name, CdlFILE *file);
int cd_read_sync();
void *heap_alloc(unsigned int);
void crt_memcpy(void *, void *, unsigned int);

void *archive_read_header(char *path, int *out_lba, void *buf, unsigned int size)
{
    CdlFILE file;
    char sector[2048];
    int has_buf = (buf != 0 && size != 0);

    __asm__("" : "=r"(buf) : "0"(buf));
    __asm__("" : "=r"(buf) : "0"(buf));
    __asm__("" : "=r"(buf) : "0"(buf));
    __asm__("" : "=r"(buf) : "0"(buf));
    for (;;) {
        int lba;
#if defined(VERSION_US) || defined(VERSION_EU)
        lba = *out_lba;
        if (path != 0) {
            if (cd_file_query_gtend(path, &file) == -1) {
                continue;
            }
            lba = CdPosToInt(&file.pos);
            *out_lba = lba;
        }
#else
        if (cd_file_query_gtend(path, &file) == -1) {
            continue;
        }
        lba = CdPosToInt(&file.pos);
        *out_lba = lba;
#endif
        if (has_buf) {
            if (cd_read_sync(buf, lba, size) != -1) {
                return buf;
            }
        } else {
            register char *sec __asm__("$19") = sector;
            __asm__ volatile("" : "=r"(sec) : "0"(sec));
            if (cd_read_sync(sec, lba, 2048) == -1) {
                continue;
            }
            {
                register int n __asm__("$3") = ((ArchiveHeader *)sector)->count;
                size = n * 12 + 16;
            }
            buf = heap_alloc(size);
            if (buf == 0) {
                return 0;
            }
            crt_memcpy(buf, sec, size);
            if (size <= 2048) {
                return buf;
            }
            if (cd_read_sync((char *)buf + 2048, lba + 1, size - 2048) != -1) {
                return buf;
            }
        }
    }
}
