extern int g_gtos_iso_cached_file_lba;
extern char *g_gtos_iso_path_cursor_ptr;
extern void *g_gtos_iso_dir_meta_ptr;
void *g_gtmain_cd_sector_dest_ptr = 0;
signed char g_gtos_iso_walk_state = 0;
extern unsigned char g_gtos_iso_sector_buf[];
extern char g_gtos_cd_cached_dir_path[];
extern int g_gtos_cd_read_cur_lba;
void iso_dir_reset_gtos(void);
void *iso_find_dir_entry();
void cd_read_begin_lba(int);
int cd_set_sector_cb_gtos(int);
int CdGetSector();
int strncmp();

int iso_dir_walk_sector_cb(void)
{
    char name[128];
    register void *buf __asm__("$16");
    int ret;
    int state;

    buf = g_gtmain_cd_sector_dest_ptr;
    g_gtos_iso_cached_file_lba = g_gtos_cd_read_cur_lba - 1;
    CdGetSector(buf, 512);
    ret = 0;
    state = g_gtos_iso_walk_state;
    switch (state) {
    case 1:
        {
            register unsigned char *p __asm__("$16") = g_gtos_iso_sector_buf;
            register int type __asm__("$17") = p[0];
            if (type == 255 || strncmp(p + 1, "CD001", 5) != 0) {
                iso_dir_reset_gtos();
                state = 0;
                ret = 1;
            } else {
                register int one __asm__("$2") = 1;
                __asm__("" : "=r"(one) : "0"(one));
                if (type == one) {
                    register int lba __asm__("$2") = (*(struct { int w; } __attribute__((packed)) *)(p + 158)).w;
                    register void *p94 __asm__("$3") = g_gtos_iso_dir_meta_ptr;
                    g_gtos_cd_read_cur_lba = lba;
                    __asm__ volatile("" : "=r"(p94) : "0"(p94));
                    g_gtos_iso_path_cursor_ptr = g_gtos_cd_cached_dir_path;
                    state = 2;
                    if (p94 != 0) {
                        g_gtmain_cd_sector_dest_ptr = p94;
                    }
                }
            }
        }
        break;
    case 2:
        {
            char *src = g_gtos_iso_path_cursor_ptr;
            if (*src == 0) {
                state = 0;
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
                g_gtos_iso_path_cursor_ptr = src;
                *dst = 0;
                {
                    register unsigned char *ent __asm__("$3") = iso_find_dir_entry(name, 1, buf);
                    if (ent == 0) {
                        state = 0;
                        ret = 1;
                    } else {
                        register int lba __asm__("$2") = (*(struct { int w; } __attribute__((packed)) *)(ent + 2)).w;
                        __asm__ volatile("" : "=r"(lba) : "0"(lba));
                        g_gtos_cd_read_cur_lba = lba;
                        g_gtmain_cd_sector_dest_ptr = g_gtos_iso_sector_buf;
                    }
                }
            }
        }
        break;
    default:
        state = 0;
        ret = 1;
        break;
    }
    g_gtos_iso_walk_state = state;
    return ret;
}

void iso_dir_reset_gtos(void)
{
    g_gtos_iso_walk_state = 0;
    g_gtos_iso_cached_file_lba = -1;
    g_gtos_cd_cached_dir_path[0] = 0;
}

void cd_dir_load_start(void)
{
    g_gtos_iso_walk_state = 1;
    g_gtmain_cd_sector_dest_ptr = g_gtos_iso_sector_buf;
    cd_set_sector_cb_gtos((int)iso_dir_walk_sector_cb);
    cd_read_begin_lba(0x10);
}

extern void *g_gtos_iso_dir_meta_ptr;
int strcmp(char *, char *);
int crt_strcpy(char *, char *);

int iso_dir_lookup_cache(char *dir_path)
{
    if (strcmp(g_gtos_cd_cached_dir_path, dir_path) == 0 || (*dir_path == 0 && g_gtos_iso_dir_meta_ptr != 0)) {
        return g_gtos_iso_cached_file_lba;
    }
    g_gtos_iso_path_cursor_ptr = g_gtos_cd_cached_dir_path + 1;
    crt_strcpy(g_gtos_cd_cached_dir_path, dir_path);
    return -1;
}


