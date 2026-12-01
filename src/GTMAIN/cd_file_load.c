/* Disc files by path: looks one up in the ISO 9660 directory and loads it,
   allocating the buffer when none is given. */
#include <sys/types.h>
#include <libcd.h>
#include "iso9660.h"

extern int errno;
extern unsigned char g_gtmain_cd_disc_type;
extern int g_gtmain_iso_root_dir_buf;
extern unsigned char g_gtmain_iso_sector_buf[];
int cd_file_query_gtend(char *name, CdlFILE *file);
int cd_read_sectors_sync();
int cd_read_lz_sync();
int heap_free();
int heap_alloc();
int cd_poll_disc_ready();
int iso_dir_cache_reset();
void cd_dir_load_start();
int iso_dir_cache_lookup();
void *iso_find_dir_entry();
int cd_read_is_idle();
void crt_strlcpy();
int crt_strcpy();
char *path_resolve();
int crt_strrchr();
#if defined(VERSION_US) || defined(VERSION_EU)
int printf();
#endif

int cd_read_file(char *path, int buf, unsigned int size, unsigned int lz_size)
{
    CdlFILE file;
    int allocated;
    int lba;

    if (cd_file_query_gtend(path, &file) == -1)
        return 0;

    if (size == 0)
        size = lz_size ? lz_size : file.size;

    allocated = 0;
    if (buf == 0) {
        buf = heap_alloc(size);
        allocated = 1;
        if (buf == 0) {
            errno = 12;
            return 0;
        }
    }

    if (size > file.size)
        size = file.size;
    lba = CdPosToInt(&file.pos);
    if (lz_size == 0) {
        if (cd_read_sectors_sync(buf, lba, size) != -1)
            allocated = 0;
    } else {
        if (cd_read_lz_sync(buf, lba << 11, size, lz_size) != -1)
            allocated = 0;
    }
    if (allocated) {
        heap_free(buf);
        buf = 0;
    }
    return errno == 0 ? buf : 0;
}

void cd_load_retry_hook(void)
{
}

int cd_file_query_gtend(char *name, CdlFILE *file)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    unsigned int caller;
#endif
    char path[128];
    char dir[128];
    char *copy;
    char *slash;
    unsigned char *dir_buf;
    DirRec *rec;

#if defined(VERSION_US) || defined(VERSION_EU)
    __asm__ volatile("move %0, $31" : "=r"(caller));
#endif
    errno = 5;
    if (cd_poll_disc_ready() != 0) {
        iso_dir_cache_reset();
        return -1;
    }
    if (g_gtmain_cd_disc_type != 2) {
        return -1;
    }
    if (cd_read_is_idle() == 0 || path_resolve(path, name) == 0) {
        return -1;
    }
    copy = (char *)crt_strcpy(dir, path);
    slash = (char *)crt_strrchr(copy, '/');
    slash[1] = 0;
    slash[0] = 0;
    if (iso_dir_cache_lookup(dir + 1) == -1) {
        cd_dir_load_start();
        return -1;
    }
    dir_buf = g_gtmain_iso_sector_buf;
    if (dir[0] == 0) {
        dir_buf = (unsigned char *)g_gtmain_iso_root_dir_buf;
    }
    rec = (DirRec *)iso_find_dir_entry((char *)crt_strrchr(path, '/') + 1, 0, dir_buf);
    if (rec == 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
        printf("CDFileQuery: %s not found, call from %08X\n", path, caller);
#endif
        errno = 2;
        return -1;
    }
    CdIntToPos(rec->lba, &file->pos);
    {
        int sz = rec->size;
        __asm__ volatile("" : "=r"(sz) : "0"(sz));
        file->size = sz;
    }
    crt_strlcpy(file->name, rec->name, 16);
    errno = 0;
    return 0;
}
