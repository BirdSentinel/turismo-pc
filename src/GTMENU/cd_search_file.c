/* Look up a disc file by path in the ISO 9660 directory and fill in its CdlFILE. */
#include <sys/types.h>
#include <libcd.h>
#include "cd_directory.h"

extern unsigned char g_gtmenu_cd_disc_ready_state;
extern int errno;
extern unsigned char g_gtmenu_cd_dir_sector_buf[];
int cd_check_disc_ready(void);
int cd_is_idle_gtmenu(void);
int crt_strcpy();
void crt_strlcpy();
int path_resolve();
int crt_strrchr();
#if defined(VERSION_US) || defined(VERSION_EU)
int printf();
#endif

int cd_search_file(char *name, CdlFILE *file)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    unsigned int caller;
#endif
    char path[128];
    char dir[128];
    char *slash;
    unsigned char *dir_buf;
    struct CdDirectoryRecord *rec;

#if defined(VERSION_US) || defined(VERSION_EU)
    __asm__ volatile("move %0, $31" : "=r"(caller));
#endif
    errno = 5;
    if (cd_check_disc_ready() != 0) {
        cd_dir_reset();
        return -1;
    }
    if (g_gtmenu_cd_disc_ready_state != 2) {
        return -1;
    }
    if (cd_is_idle_gtmenu() == 0 || path_resolve(path, name) == 0) {
        return -1;
    }
    slash = (char *)crt_strrchr(crt_strcpy(dir, path), '/');
    slash[1] = 0;
    slash[0] = 0;
    if (cd_dir_cache_lookup(dir + 1) == -1) {
        cd_dir_begin_read();
        return -1;
    }
    dir_buf = g_gtmenu_cd_dir_sector_buf;
    if (dir[0] == 0) {
        dir_buf = cd_dir_root_buf;
    }
    rec = cd_dir_find_entry((char *)crt_strrchr(path, '/') + 1, 0, dir_buf);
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
