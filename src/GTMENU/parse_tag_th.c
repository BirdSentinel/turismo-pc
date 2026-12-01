struct PageTableHeaderCell {
    int f0;
    int flags;
};
extern void *g_gtmenu_page_cell_cursor;
void append_page_cell(void *);
struct PageTableHeaderCell *new_page_cell(void);
char *read_page_cell(char *, struct PageTableHeaderCell *);

char *parse_tag_th(char *p)
{
    if (*p++ & 0x80) {
        append_page_cell(g_gtmenu_page_cell_cursor);
    } else {
        struct PageTableHeaderCell *obj = new_page_cell();
        obj->flags |= 0x8000;
        p = read_page_cell(p, obj);
    }
    return p;
}
