#include "link_area.h"

int page_widget_type_from_name();
void page_widgets_append();
void set_back_page();
int read_page_string();
int read_s16_le();

char *parse_tag_area(void *doc, char *p)
{
    char href[64];
    LinkAreaCoords coords;
    short rect[4];
    unsigned short dummy;
    unsigned short len;
    unsigned char shape;
    int id;

    p++;
    shape = *p++;
    p = (char *)read_s16_le(p, &dummy);
    switch (shape) {
    case 1:
        p = (char *)read_s16_le(p, &coords.s[0]);
        p = (char *)read_s16_le(p, &coords.s[1]);
        p = (char *)read_s16_le(p, &coords.s[2]);
        p = (char *)read_s16_le(p, &coords.s[3]);
        goto after_coords;
    case 2:
        p = (char *)read_s16_le(p, &coords.s[2]);
        p = (char *)read_s16_le(p, &coords.s[3]);
        p = (char *)read_s16_le(p, &coords.s[0]);
    after_coords:
#ifdef VERSION_EU
        coords.s[1] += 16;
        coords.s[3] += 16;
#endif
        break;
    }
    p = (char *)read_page_string(p, href, &len);
    if (href[0] == 'B' && href[1] == 'P') {
        set_back_page(href);
        return p;
    }
    id = page_widget_type_from_name(href);
    if (id == 0x38) {
        append_link_area(href, shape, &coords);
    } else {
        rect[0] = coords.s[0];
        rect[1] = coords.s[1];
        rect[2] = coords.s[2] - coords.s[0];
        rect[3] = coords.s[3] - coords.s[1];
        page_widgets_append(id, rect);
        if (id == 1 || id == 2 || id == 5 || id == 6 || id == 3 || id == 4 || id == 7 || id == 8 || id == 9 || id == 10 || id == 14) {
            append_link_area("LIST_MODE1", shape, &coords);
        } else if (id == 11) {
            append_link_area("LIST_MODE2", shape, &coords);
        }
    }
    return p;
}
