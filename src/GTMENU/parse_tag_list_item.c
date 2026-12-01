int read_page_string();
int read_s16_le();

unsigned char *parse_tag_list_item(unsigned char *data)
{
    unsigned char flags;
    char buf[64];
    short val;
    unsigned short len;

    data++;
    flags = *data++;
    if (flags & 1) {
        data = (unsigned char *)read_s16_le(data, &val);
    }
    if (flags & 2) {
        data = (unsigned char *)read_page_string(data, buf, &len);
    }
    if (flags & 4) {
        data = (unsigned char *)read_s16_le(data, &val);
    }
    return data;
}
