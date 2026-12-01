extern unsigned char g_gtend_iso_dir_sector_buf[];
int strncmp(char *, unsigned char *, int);

unsigned char *dir_find_record(char *name, int is_dir, unsigned char *buf)
{
    char upper[128];
    int len = 0;
    int c;
    int flen;
    unsigned char *p;
    unsigned char *end;
    while ((c = name[len]) != 0) {
        if ((unsigned int)(c - 'a') < 26) {
            c -= 32;
        }
        upper[len] = c;
        len++;
    }
    if (is_dir != 0) {
        upper[len] = 0;
        flen = len;
    } else {
        upper[len] = ';';
        upper[len + 1] = '1';
        upper[len + 2] = 0;
        flen = len + 2;
    }
    if (buf == 0) {
        buf = g_gtend_iso_dir_sector_buf;
    }
    p = buf;
    end = p + 2048;
    while (1) {
        int rec_len = p[0];
        unsigned char *next = p + rec_len;
        if (next >= end) {
            break;
        }
        if (rec_len == 0) {
            return 0;
        }
        if (p[32] == flen && strncmp(upper, p + 33, flen) == 0) {
            return p;
        }
        p = next;
    }
    return 0;
}
