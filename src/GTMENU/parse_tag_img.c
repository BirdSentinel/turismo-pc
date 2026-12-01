#include "page_node.h"

int read_page_string();
int read_s16_le();

char *parse_tag_img(int doc, unsigned char *p)
{
    int align = 0x20;
    short flags;
    char buf1[64];
    char buf2[64];
    char img_tag[64];
    char skipped_attr[64];
    unsigned short len;
    short s1, s2, s3, s4, s5, s6, s7;

    p++;
    flags = ((signed char)p[1] << 8) | (signed char)p[0];
    p += 2;
    p = (unsigned char *)read_page_string(p, buf1, &len);
    if (flags & 1) {
        p = (unsigned char *)read_page_string(p, skipped_attr, &len);
    }
    if (flags & 2) {
        unsigned char a = *p++;
        if (a == 1 || a == 2) {
            align = 8;
        } else if (a == 3) {
            align = 0x80;
        } else if (a == 5) {
            align = 0x40;
        } else if (a == 4) {
            align = 0x10;
        }
    }
    if (flags & 4) {
        p = (unsigned char *)read_page_string(p, buf2, &len);
    }
    if (flags & 8) {
        p = (unsigned char *)read_s16_le(p, &s1);
    }
    if (flags & 0x10) {
        p = (unsigned char *)read_s16_le(p, &s2);
    }
    if (flags & 0x20) {
        p = (unsigned char *)read_s16_le(p, &s3);
    }
    if (flags & 0x40) {
        p = (unsigned char *)read_s16_le(p, &s4);
    }
    if (flags & 0x80) {
        p = (unsigned char *)read_s16_le(p, &s5);
    }
    if (flags & 0x100) {
        p = (unsigned char *)read_s16_le(p, &s6);
    }
    if (flags & 0x200) {
        p = (unsigned char *)read_s16_le(p, &s7);
    }
    if (flags & 0x400) {
        p = (unsigned char *)read_page_string(p, img_tag, &len);
    }
    append_page_image(doc, align, buf1, img_tag);
    return (char *)p;
}
