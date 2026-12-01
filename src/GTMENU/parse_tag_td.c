extern void *g_gtmenu_page_cell_cursor;
void append_page_cell(void *);
void *new_page_cell(void);
char *read_page_cell(char *, void *);

char *parse_tag_td(char *p)
{
    if (*p++ & 0x80) {
        append_page_cell(g_gtmenu_page_cell_cursor);
    } else {
        p = read_page_cell(p, new_page_cell());
    }
    return p;
}
