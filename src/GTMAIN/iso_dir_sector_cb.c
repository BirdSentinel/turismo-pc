int g_gtmain_iso_cached_dir_lba = -1;
extern char g_gtmain_iso_path_buf[];
char *g_gtmain_iso_path_cursor = g_gtmain_iso_path_buf;
void *g_gtmain_iso_root_dir_buf = 0;
static void *g_gtmain_iso_active_sector_buf = 0;
signed char g_gtmain_iso_walk_state = 0;
asm("\t.globl\tg_gtmain_cd_sector_dest_ptr\ng_gtmain_cd_sector_dest_ptr = g_gtmain_iso_active_sector_buf\n"
    "\t.globl\tg_gtos_iso_walk_state\ng_gtos_iso_walk_state = g_gtmain_iso_walk_state\n");
extern unsigned char g_gtmain_iso_sector_buf[];
extern int g_gtmain_cd_read_lba;
void iso_dir_cache_reset();
void *iso_find_dir_entry();
void CdGetSector();
int strncmp();

static int iso_dir_sector_cb_gtmain(void)
{
    char name[128];
    register void *buf __asm__("$16");
    int ret;
    int state;

    buf = g_gtmain_iso_active_sector_buf;
    g_gtmain_iso_cached_dir_lba = g_gtmain_cd_read_lba - 1;
    CdGetSector(buf, 512);
    ret = 0;
    state = g_gtmain_iso_walk_state;
    switch (state) {
    case 1:
        {
            register unsigned char *p __asm__("$16") = g_gtmain_iso_sector_buf;
            register int type __asm__("$17") = p[0];
            if (type == 255 || strncmp(p + 1, "CD001", 5) != 0) {
                iso_dir_cache_reset();
                state = 0;
                ret = 1;
            } else {
                register int one __asm__("$2") = 1;
                __asm__("" : "=r"(one) : "0"(one));
                if (type == one) {
                    register int lba __asm__("$2") = (*(struct { int w; } __attribute__((packed)) *)(p + 158)).w;
                    register void *p94 __asm__("$3") = g_gtmain_iso_root_dir_buf;
                    g_gtmain_cd_read_lba = lba;
                    __asm__ volatile("" : "=r"(p94) : "0"(p94));
                    g_gtmain_iso_path_cursor = g_gtmain_iso_path_buf;
                    state = 2;
                    if (p94 != 0) {
                        g_gtmain_iso_active_sector_buf = p94;
                    }
                }
            }
        }
        break;
    case 2:
        {
            char *src = g_gtmain_iso_path_cursor;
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
                g_gtmain_iso_path_cursor = src;
                *dst = 0;
                {
                    register unsigned char *ent __asm__("$3") = iso_find_dir_entry(name, 1, buf);
                    if (ent == 0) {
                        state = 0;
                        ret = 1;
                    } else {
                        register int lba __asm__("$2") = (*(struct { int w; } __attribute__((packed)) *)(ent + 2)).w;
                        __asm__ volatile("" : "=r"(lba) : "0"(lba));
                        g_gtmain_cd_read_lba = lba;
                        g_gtmain_iso_active_sector_buf = g_gtmain_iso_sector_buf;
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
    g_gtmain_iso_walk_state = state;
    return ret;
}
asm("\t.globl\tiso_dir_walk_sector_cb\niso_dir_walk_sector_cb = iso_dir_sector_cb_gtmain\n");
