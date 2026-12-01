/* Reads a table cell's attributes from page data and makes it the current cell. */
#include "page_node.h"
#include "read_u24.h"

/* The current cell, then the current row's cell count and the table's row count. */
typedef struct {
    PageCell *cell;
    int cursor_reserved_first;
    int cursor_reserved_second;
    unsigned short row_cells;
    unsigned short rows;
} PageCellCursor;

extern PageCellCursor g_gtmenu_page_cell_cursor;
unsigned char *read_s16_le(unsigned char *, short *);

unsigned char *read_page_cell(unsigned char *p, PageCell *cell)
{
    unsigned char flags = *p++;

    if (flags & 1) {
        unsigned char c = *p++;
        if (c == 0 || c == 3) {
            cell->flags |= 2;
        } else if (c == 1) {
            cell->flags |= 1;
        } else if (c == 5) {
            cell->flags |= 4;
        }
    }
    if (flags & 2) {
        p = read_s16_le(p, &cell->f0C);
    }
    if (flags & 4) {
        cell->flags |= 0x100;
    }
    if (flags & 8) {
        p = read_s16_le(p, &cell->f0E);
    }
    if (flags & 0x10) {
        unsigned char c = *p++;
        if (c == 0 || c == 2) {
            cell->flags |= 0x20;
        } else if (c == 4) {
            cell->flags |= 8;
        } else if (c == 6) {
            cell->flags |= 0x10;
        }
    }
    if (flags & 0x20) {
        p = read_s16_le(p, &cell->f10);
    }
    if (flags & 0x40) {
        p = read_u24_le(p, (int *)&cell->bg_color);
        cell->flags |= PAGE_CELL_BG_COLOR;
    }
    g_gtmenu_page_cell_cursor.cell = cell;
    g_gtmenu_page_cell_cursor.row_cells++;
    if (g_gtmenu_page_cell_cursor.rows == 0) {
        g_gtmenu_page_cell_cursor.rows++;
    }
    return p;
}
