extern unsigned char g_gtmenu_cd_dir_sector_buf[];
int strncmp();

void *cd_dir_find_entry(char *name, int is_dir, unsigned char *dir)
{
    char buf[128];
    int i;
    int len;
    int c;
    unsigned char *end;
    unsigned char *cur;
    int rec_len;
    unsigned char *next;

    c = name[0];
    i = 0;
    while (c != 0) {
        if ((unsigned int)(c - 'a') < 26) {
            c -= 32;
        }
        buf[i] = c;
        i++;
        c = name[i];
    }
    if (is_dir != 0) {
        buf[i] = 0;
        len = i;
    } else {
        len = i + 2;
        buf[i] = ';';
        buf[i + 1] = '1';
        buf[i + 2] = 0;
    }
    if (dir == 0) {
        dir = g_gtmenu_cd_dir_sector_buf;
    }
    cur = dir;
    end = cur + 2048;
    while (1) {
        rec_len = cur[0];
        next = cur + rec_len;
        if (next >= end) {
            break;
        }
        if (rec_len == 0) {
            return 0;
        }
        if (cur[32] == len && strncmp(buf, cur + 33, len) == 0) {
            return cur;
        }
        cur = next;
    }
    return 0;
}
