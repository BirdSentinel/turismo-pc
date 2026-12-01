int read_page_string();

char *parse_tag_div(char *src)
{
    char buf[64];
    unsigned char flags;
    unsigned char value;
    short len = 0;

    if ((*src++ & 0x80) == 0) {
        flags = *src++;
        if (flags & 1) {
            value = *src++;
            switch (value) {
            case 0:
                break;
            case 1:
                value = 2;
                break;
            }
        }
        if (flags & 2) {
            src = (char *)read_page_string((int)src, (int)buf, (int)&len);
        }
    }
    return src;
}
