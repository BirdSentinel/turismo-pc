/* Scan ISO 9660 volume descriptors and follow the directory path by sector. */
#include <sys/types.h>
#include <libcd.h>
#include <string.h>
#include "cd_directory.h"
#include "cd_read_async.h"

enum {
    ISO_FIRST_VOLUME_SECTOR = 16,
    ISO_VOLUME_PRIMARY = 1,
    ISO_VOLUME_TERMINATOR = 255
};

struct CdVolumeDescriptor {
    unsigned char type;
    char id[5];
    unsigned char before_root_padding[150];
    struct CdDirectoryRecord root;
} __attribute__((packed));

extern unsigned char g_gtmenu_cd_dir_sector_buf[];
int cd_dir_lba = -1;
char *cd_dir_path_next = g_gtmenu_cd_dir_cached_path;
void *cd_dir_root_buf = 0;
#if defined(VERSION_US) || defined(VERSION_EU)
asm("\t.globl\tg_gtmenu_west_cd_root_buf_ptr\ng_gtmenu_west_cd_root_buf_ptr = cd_dir_root_buf\n");
#endif
static void *cd_dir_read_buf = 0;
signed char cd_dir_lookup_state = CD_DIR_IDLE;

static int cd_dir_sector_cb(void)
{
    char name[128];
    register void *buf __asm__("$16");
    int ret;
    int state;

    buf = cd_dir_read_buf;
    cd_dir_lba = g_gtmenu_cd_cur_sector_lba - 1;
    CdGetSector(buf, 512);
    ret = 0;
    state = cd_dir_lookup_state;
    switch (state) {
    case CD_DIR_SCAN_VOLUME:
        {
            register struct CdVolumeDescriptor *p __asm__("$16") = (struct CdVolumeDescriptor *)g_gtmenu_cd_dir_sector_buf;
            register int type __asm__("$17") = p->type;
            if (type == ISO_VOLUME_TERMINATOR || strncmp(p->id, "CD001", 5) != 0) {
                cd_dir_reset();
                state = CD_DIR_IDLE;
                ret = 1;
            } else {
                register int primary __asm__("$2") = ISO_VOLUME_PRIMARY;
                __asm__("" : "=r"(primary) : "0"(primary));
                if (type == primary) {
                    register int lba __asm__("$2") = p->root.lba;
                    register void *root_buf __asm__("$3") = cd_dir_root_buf;
                    g_gtmenu_cd_cur_sector_lba = lba;
                    __asm__ volatile("" : "=r"(root_buf) : "0"(root_buf));
                    cd_dir_path_next = g_gtmenu_cd_dir_cached_path;
                    state = CD_DIR_WALK_PATH;
                    if (root_buf != 0) {
                        cd_dir_read_buf = root_buf;
                    }
                }
            }
        }
        break;
    case CD_DIR_WALK_PATH:
        {
            char *src = cd_dir_path_next;
            if (*src == 0) {
                state = CD_DIR_IDLE;
                ret = 1;
            } else {
                char *dst = name;
                char c;
                while ((c = *src) != 0) {
                    src++;
                    if (c == '/') {
                        break;
                    }
                    *dst++ = c;
                }
                cd_dir_path_next = src;
                *dst = 0;
                {
                    register struct CdDirectoryRecord *ent __asm__("$3") = cd_dir_find_entry(name, 1, buf);
                    if (ent == 0) {
                        state = CD_DIR_IDLE;
                        ret = 1;
                    } else {
                        register int lba __asm__("$2") = ent->lba;
                        __asm__ volatile("" : "=r"(lba) : "0"(lba));
                        g_gtmenu_cd_cur_sector_lba = lba;
                        cd_dir_read_buf = g_gtmenu_cd_dir_sector_buf;
                    }
                }
            }
        }
        break;
    default:
        state = CD_DIR_IDLE;
        ret = 1;
        break;
    }
    cd_dir_lookup_state = state;
    return ret;
}

void cd_dir_reset(void)
{
    cd_dir_lookup_state = CD_DIR_IDLE;
    cd_dir_lba = -1;
    g_gtmenu_cd_dir_cached_path[0] = 0;
}


void cd_dir_begin_read(void)
{
    cd_dir_lookup_state = CD_DIR_SCAN_VOLUME;
    cd_dir_read_buf = g_gtmenu_cd_dir_sector_buf;
    cd_read_set_sector_cb(cd_dir_sector_cb);
    cd_read_start_sector(ISO_FIRST_VOLUME_SECTOR);
}
