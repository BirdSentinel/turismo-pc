/* Look up a disc file by path in the ISO 9660 directory and fill in its CdlFILE. */
#include <sys/types.h>
#include <stdio.h>
#include <libcd.h>

extern void *dir_root_buf;
extern unsigned char g_gtend_cd_disc_type;
extern int errno;
extern unsigned char g_gtend_iso_dir_sector_buf[];
void dir_lookup_reset(void);
void dir_lookup_start(void);
int dir_cached_lba(char *);
unsigned char *dir_find_record(char *name, int is_dir, unsigned char *buf);
int cd_probe_poll(void);
int cd_is_idle(void);
int crt_strcpy();
void crt_strlcpy();
char *path_resolve();
int crt_strrchr();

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

int cd_file_query_gtend(char *name, CdlFILE *file)
{
    char *slash;
    char path[128];
    unsigned char *dir_buf;
    DirRec *rec;
    char dir[128];
#if defined(VERSION_US) || defined(VERSION_EU)
    unsigned int ra;
    __asm__ volatile("move %0, $31" : "=r"(ra));
#endif

    errno = 5;
    if (cd_probe_poll() != 0) {
        dir_lookup_reset();
        return -1;
    }
    if (g_gtend_cd_disc_type != 2) {
        return -1;
    }
    if (cd_is_idle() != 0) {
        if (path_resolve(path, name) != 0) {
            slash = (char *)crt_strrchr(crt_strcpy(dir, path), '/');
            slash[1] = 0;
            slash[0] = 0;
            if (dir_cached_lba(dir + 1) == -1) {
                dir_lookup_start();
                return -1;
            }
            dir_buf = g_gtend_iso_dir_sector_buf;
            if (dir[0] == 0) {
                dir_buf = dir_root_buf;
            }
            rec = (DirRec *)dir_find_record((char *)crt_strrchr(path, '/') + 1, 0, dir_buf);
            if (rec != 0) {
                CdIntToPos(rec->lba, &file->pos);
                {
                    int sz;
                    __asm__ volatile("lwl %0, 13(%1)\n\tlwr %0, 10(%1)" : "=r"(sz) : "r"(rec));
                    file->size = sz;
                }
                crt_strlcpy(file->name, rec->name, 16);
                errno = 0;
                return 0;
            }
#if defined(VERSION_US) || defined(VERSION_EU)
            printf("CDFileQuery: %s not found, call from %08X\n", path, ra);
#endif
            errno = 2;
        }
    }
    return -1;
}
