struct PageParseFlagState {
    int flags;
};
extern struct PageParseFlagState g_gtmenu_page_parse_flags;
char *read_page_string(char *, char *, short *);
void add_link_area_group(char *);

char *parse_tag_map(char *p)
{
    char buf[64];
    short len;

    if (*p++ & 0x80) {
        struct PageParseFlagState *s = &g_gtmenu_page_parse_flags;
        __asm__("" : "=r"(s) : "0"(s));
        s->flags &= ~0x1000;
    } else {
        struct PageParseFlagState *s = &g_gtmenu_page_parse_flags;
        __asm__("" : "=r"(s) : "0"(s));
        s->flags |= 0x1000;
        p = read_page_string(p, buf, &len);
        add_link_area_group(buf);
    }
    return p;
}
