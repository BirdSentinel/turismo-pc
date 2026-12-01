enum { DIR_LOOKUP_IDLE, DIR_LOOKUP_VOLUME, DIR_LOOKUP_PATH };

extern int dir_lba;
extern char *dir_path_next;
extern void *dir_root_buf;
static void *dir_read_buf = 0;
static signed char dir_lookup_state = 0;
extern unsigned char g_gtend_iso_dir_sector_buf[];
extern char g_gtend_iso_cached_path[];
extern int g_gtend_cd_read_lba;
void dir_lookup_reset();
unsigned char *dir_find_record(char *, int, unsigned char *);
void cd_read_start();
int cd_read_set_sector_cb();
void CdGetSector();
int strncmp();

static int dir_lookup_sector_cb(void)
{
    char name[128];
    register void *buf __asm__("$16");
    int ret;
    int state;

    buf = dir_read_buf;
    dir_lba = g_gtend_cd_read_lba - 1;
    CdGetSector(buf, 512);
    ret = 0;
    state = dir_lookup_state;
    switch (state) {
    case DIR_LOOKUP_VOLUME:
        {
            register unsigned char *p __asm__("$16") = g_gtend_iso_dir_sector_buf;
            register int type __asm__("$17") = p[0];
            if (type == 255 || strncmp(p + 1, "CD001", 5) != 0) {
                dir_lookup_reset();
                state = DIR_LOOKUP_IDLE;
                ret = 1;
            } else {
                register int one __asm__("$2") = 1;
                __asm__("" : "=r"(one) : "0"(one));
                if (type == one) {
                    register int lba __asm__("$2") = (*(struct { int w; } __attribute__((packed)) *)(p + 158)).w;
                    register void *root __asm__("$3") = dir_root_buf;
                    g_gtend_cd_read_lba = lba;
                    __asm__ volatile("" : "=r"(root) : "0"(root));
                    dir_path_next = g_gtend_iso_cached_path;
                    state = DIR_LOOKUP_PATH;
                    if (root != 0) {
                        dir_read_buf = root;
                    }
                }
            }
        }
        break;
    case DIR_LOOKUP_PATH:
        {
            char *src = dir_path_next;
            if (*src == 0) {
                state = DIR_LOOKUP_IDLE;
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
                dir_path_next = src;
                *dst = 0;
                {
                    register unsigned char *ent __asm__("$3") = dir_find_record(name, 1, buf);
                    if (ent == 0) {
                        state = DIR_LOOKUP_IDLE;
                        ret = 1;
                    } else {
                        register int lba __asm__("$2") = (*(struct { int w; } __attribute__((packed)) *)(ent + 2)).w;
                        __asm__ volatile("" : "=r"(lba) : "0"(lba));
                        g_gtend_cd_read_lba = lba;
                        dir_read_buf = g_gtend_iso_dir_sector_buf;
                    }
                }
            }
        }
        break;
    default:
        state = DIR_LOOKUP_IDLE;
        ret = 1;
        break;
    }
    dir_lookup_state = state;
    return ret;
}

void dir_lookup_reset(void)
{
    dir_lookup_state = DIR_LOOKUP_IDLE;
    dir_lba = -1;
    g_gtend_iso_cached_path[0] = 0;
}

void dir_lookup_start(void)
{
    dir_lookup_state = DIR_LOOKUP_VOLUME;
    dir_read_buf = g_gtend_iso_dir_sector_buf;
    cd_read_set_sector_cb(dir_lookup_sector_cb);
    cd_read_start(0x10);
}
