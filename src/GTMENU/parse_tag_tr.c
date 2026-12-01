typedef struct {
    unsigned char before_cols_padding[0x1a];
    short cols;
} ParsedTableCols;

typedef struct {
    ParsedTableCols *table;
} ParsedTableRef;

extern char g_gtmenu_page_active_table_node[];
extern short g_gtmenu_page_table_row_counts[2];

char *parse_tag_tr(unsigned char *p)
{
    unsigned char flags;
    unsigned char val;

    p++;
    flags = *p++;
    if (flags & 1) {
        val = *p++;
        switch (val) {
        case 0:
            break;
        case 1:
            val = 2;
            break;
        }
    }
    if (flags & 2) {
        val = *p++;
        switch (val) {
        case 0:
            break;
        case 1:
            val = 2;
            break;
        }
    }
    if ((*(ParsedTableRef **)g_gtmenu_page_active_table_node)->table->cols < (unsigned short)g_gtmenu_page_table_row_counts[0]) {
        (*(ParsedTableRef **)g_gtmenu_page_active_table_node)->table->cols = g_gtmenu_page_table_row_counts[0];
    }
    g_gtmenu_page_table_row_counts[0] = 0;
    g_gtmenu_page_table_row_counts[1]++;
    return (char *)p;
}
