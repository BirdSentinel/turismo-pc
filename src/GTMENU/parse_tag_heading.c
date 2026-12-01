int read_page_string();

char *parse_tag_heading(void *list, char *src)
{
    unsigned char flags;
    char buf[64];
    unsigned short len;
    int val;

    if ((*src++ & 0x80) == 0) {
        flags = *src++;
        if (flags & 1) {
            src = (char *)read_page_string(src, buf, &len);
        }
        if (flags & 2) {
            val = *src++;
            switch (val) {
            case 0:
                break;
            case 1:
                val = 2;
                break;
            }
        }
    }
    return src;
}
