#ifndef GTMENU_CD_DIRECTORY_H
#define GTMENU_CD_DIRECTORY_H

enum {
    CD_DIR_IDLE,
    CD_DIR_SCAN_VOLUME,
    CD_DIR_WALK_PATH
};

/* An ISO 9660 directory record: each number little-endian, then the big-endian copy. */
struct CdDirectoryRecord {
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
    char name[1];
} __attribute__((packed));

extern signed char cd_dir_lookup_state;
extern int cd_dir_lba;
extern char *cd_dir_path_next;
extern void *cd_dir_root_buf;
#if defined(VERSION_US) || defined(VERSION_EU)
extern void *g_gtmenu_west_cd_root_buf_ptr;
#endif
extern char g_gtmenu_cd_dir_cached_path[128];

void cd_dir_reset(void);
void cd_dir_begin_read(void);
int cd_dir_cache_lookup(char *path);
void *cd_dir_find_entry(char *name, int is_dir, unsigned char *dir);

#endif
