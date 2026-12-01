/* Looks up a disc file by path in the ISO 9660 directory and fills in its CdlFILE. */
#include <sys/types.h>
#include <libcd.h>

/* ISO 9660 directory record; multi-byte fields are little-endian, then big-endian. */
typedef struct {
    unsigned char len;
    unsigned char ext_len;
    int lba;
    int lba_be;
    int size;
    int size_be;
    unsigned char date[7];
    unsigned char flags;
    unsigned char unit_size;
    unsigned char gap_size;
    unsigned char vol_seq[4];
    unsigned char name_len;
    char name[16];
} __attribute__((packed)) DirRec;

extern unsigned char g_boot_cd_disc_type;
extern void *g_boot_cd_root_dir_buf;
extern int errno;
extern unsigned char g_boot_cd_sector_buf[];
int cd_is_idle();
int cd_toc_step_boot();
void iso_dir_reset();
void iso_dir_start();
int iso_dir_cache_lookup();
void *iso_dir_find_entry(char *name, int is_dir, unsigned char *dir);
char *crt_strcpy();
char *path_resolve();
char *crt_strrchr();
void crt_strlcpy();
#if defined(VERSION_US) || defined(VERSION_EU)
int printf();
#endif

int cd_file_query_gtend(char *name, CdlFILE *file)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    unsigned int caller;
#endif
    char path[128];
    char dir[128];
    char *slash;
    unsigned char *dir_buf;
    DirRec *rec;

#if defined(VERSION_US) || defined(VERSION_EU)
    __asm__ volatile("move %0, $31" : "=r"(caller));
#endif
    errno = 5;
    if (cd_toc_step_boot() != 0) {
        iso_dir_reset();
        return -1;
    }
    if (g_boot_cd_disc_type != 2) {
        return -1;
    }
    if (cd_is_idle() == 0 || path_resolve(path, name) == 0) {
        return -1;
    }
    slash = crt_strrchr(crt_strcpy(dir, path), '/');
    slash[1] = 0;
    slash[0] = 0;
    if (iso_dir_cache_lookup(dir + 1) == -1) {
        iso_dir_start();
        return -1;
    }
    dir_buf = g_boot_cd_sector_buf;
    if (dir[0] == 0) {
        dir_buf = g_boot_cd_root_dir_buf;
    }
    rec = iso_dir_find_entry(crt_strrchr(path, '/') + 1, 0, dir_buf);
    if (rec == 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
        printf("CDFileQuery: %s not found, call from %08X\n", path, caller);
#endif
        errno = 2;
        return -1;
    }
    CdIntToPos(rec->lba, &file->pos);
    {
        int size = rec->size;
        /* kept: the plain form compiles differently; cause not established */
        __asm__ volatile("" : "=r"(size) : "0"(size));
        file->size = size;
    }
    crt_strlcpy(file->name, rec->name, 16);
    errno = 0;
    return 0;
}
