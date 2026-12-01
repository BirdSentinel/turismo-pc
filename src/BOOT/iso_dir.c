extern unsigned char g_boot_cd_sector_buf[0x800];
extern char g_boot_cd_dir_path_buf[0x7c];
extern int g_boot_cd_lba;
static int g_boot_cd_dir_lba = -1;
static char *g_boot_cd_dir_path_cursor = g_boot_cd_dir_path_buf;
void *g_boot_cd_root_dir_buf = 0;
static void *g_boot_cd_dir_read_buf = 0;
static signed char g_boot_cd_dir_walk_state = 0;
int cd_set_sector_handler();
void iso_dir_reset();
void *iso_dir_find_entry();
void cd_read_lba();
void CdGetSector();
int strncmp();

static int iso_dir_sector_cb(void)
{
    char name[128];
    register void *buf __asm__("$16");
    int ret;
    int state;

    buf = g_boot_cd_dir_read_buf;
    g_boot_cd_dir_lba = g_boot_cd_lba - 1;
    CdGetSector(buf, 512);
    ret = 0;
    state = g_boot_cd_dir_walk_state;
    switch (state) {
    case 1:
        {
            register unsigned char *p __asm__("$16") = g_boot_cd_sector_buf;
            register int type __asm__("$17") = p[0];
            if (type == 255 || strncmp(p + 1, "CD001", 5) != 0) {
                iso_dir_reset();
                state = 0;
                ret = 1;
            } else {
                register int one __asm__("$2") = 1;
                __asm__("" : "=r"(one) : "0"(one));
                if (type == one) {
                    register int lba __asm__("$2") = (*(struct { int w; } __attribute__((packed)) *)(p + 158)).w;
                    register void *p94 __asm__("$3") = g_boot_cd_root_dir_buf;
                    g_boot_cd_lba = lba;
                    __asm__ volatile("" : "=r"(p94) : "0"(p94));
                    g_boot_cd_dir_path_cursor = g_boot_cd_dir_path_buf;
                    state = 2;
                    if (p94 != 0) {
                        g_boot_cd_dir_read_buf = p94;
                    }
                }
            }
        }
        break;
    case 2:
        {
            char *src = g_boot_cd_dir_path_cursor;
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
                g_boot_cd_dir_path_cursor = src;
                *dst = 0;
                {
                    register unsigned char *ent __asm__("$3") = iso_dir_find_entry(name, 1, buf);
                    if (ent == 0) {
                        state = 0;
                        ret = 1;
                    } else {
                        register int lba __asm__("$2") = (*(struct { int w; } __attribute__((packed)) *)(ent + 2)).w;
                        __asm__ volatile("" : "=r"(lba) : "0"(lba));
                        g_boot_cd_lba = lba;
                        g_boot_cd_dir_read_buf = g_boot_cd_sector_buf;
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
    g_boot_cd_dir_walk_state = state;
    return ret;
}

void iso_dir_reset(void)
{
    g_boot_cd_dir_walk_state = 0;
    g_boot_cd_dir_lba = -1;
    g_boot_cd_dir_path_buf[0] = 0;
}

void iso_dir_start(void)
{
    g_boot_cd_dir_walk_state = 1;
    g_boot_cd_dir_read_buf = g_boot_cd_sector_buf;
    cd_set_sector_handler(iso_dir_sector_cb);
    cd_read_lba(0x10);
}

extern int g_boot_cd_dir_lba;
extern char *g_boot_cd_dir_path_cursor;
extern char g_boot_cd_dir_path_buf[];
int strcmp();
void crt_strcpy();

int iso_dir_cache_lookup(char *dir_path)
{
    if (strcmp(g_boot_cd_dir_path_buf, dir_path) == 0 || (*dir_path == 0 && g_boot_cd_root_dir_buf != 0)) {
        return g_boot_cd_dir_lba;
    }
    g_boot_cd_dir_path_cursor = g_boot_cd_dir_path_buf + 1;
    crt_strcpy(g_boot_cd_dir_path_buf, dir_path);
    return -1;
}
