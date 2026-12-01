/* Looks a file up in the disc's ISO 9660 directories, loading its directory
   first when it is not cached; returns 0 and fills *file, or -1. */
#include <sys/types.h>
#include <libcd.h>
#include <stdio.h>

/* An ISO 9660 directory record; the extent and size are read in their
   little-endian copies. */
struct IsoDirRecord {
    unsigned char length;
    unsigned char ext_attr_length;
    int extent;
    int extent_be;
    int size;
    int size_be;
    unsigned char date[7];
    unsigned char flags;
    unsigned char unit_size;
    unsigned char gap_size;
    unsigned char volume_seq[4];
    unsigned char name_length;
    char name[16];
} __attribute__((packed));

extern int disc_check_result;
extern int g_gtos_iso_dir_meta_ptr;
extern int g_crt_cwd_buf;
extern unsigned char g_gtos_iso_sector_buf[];
int disc_check_step();
int cd_is_idle();
void iso_dir_reset_gtos();
void cd_dir_load_start();
int iso_dir_lookup_cache();
int iso_find_dir_entry();
int crt_strcpy();
int path_resolve();
int crt_strrchr();
void crt_strlcpy();

int cd_find_file(const char *name, CdlFILE *file)
{
    char path[128];
    char dir[128];
    char *s;
    char *slash;
    int records;
    struct IsoDirRecord *rec;
    int size;
#if defined(VERSION_US) || defined(VERSION_EU)
    unsigned int caller;
    /* kept: __builtin_return_address(0) compiles differently; cause not established */
    __asm__ volatile("move %0, $31" : "=r"(caller));
#endif

    g_crt_cwd_buf = 5;
    if (disc_check_step() != 0) {
        iso_dir_reset_gtos();
        return -1;
    }
    if (*(unsigned char *)&disc_check_result != 2) {
        return -1;
    }
    if (cd_is_idle() == 0 || path_resolve(path, name) == 0) {
        return -1;
    }
    s = (char *)crt_strcpy(dir, path);
    slash = (char *)crt_strrchr(s, '/');
    slash[1] = 0;
    slash[0] = 0;
    if (iso_dir_lookup_cache(dir + 1) == -1) {
        cd_dir_load_start();
        return -1;
    }
    if (dir[0] == 0) {
        records = g_gtos_iso_dir_meta_ptr;
    } else {
        records = (int)g_gtos_iso_sector_buf;
    }
    rec = (struct IsoDirRecord *)iso_find_dir_entry(crt_strrchr(path, '/') + 1, 0, records);
    if (rec == 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
        printf("CDFileQuery: %s not found, call from %08X\n", path, caller);
#endif
        g_crt_cwd_buf = 2;
        return -1;
    }
    CdIntToPos(rec->extent, &file->pos);
    /* kept: the plain rec->size read compiles differently; cause not established */
    __asm__ volatile("lwl %0, 13(%1)\n\tlwr %0, 10(%1)" : "=r"(size) : "r"(rec));
    file->size = size;
    crt_strlcpy(file->name, rec->name, 0x10);
    g_crt_cwd_buf = 0;
    return 0;
}
