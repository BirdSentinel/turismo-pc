#include "page_table.h"

typedef struct {
    unsigned int x : 16;
    unsigned int y : 16;
} PageCursorPoint;

typedef struct {
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
} PageRect;

typedef struct {
    short w;
    unsigned short h;
    unsigned short dy;
    unsigned short after_dy_padding;
    short left;
    short right;
} FontState;

typedef struct {
    int lead_padding[2];
    PageCursorPoint cur;
    PageCursorPoint saved;
    int flags;
    unsigned char padC[0x3C];
    FontState font;
} PageLayout;

extern PageLayout g_gtmenu_page_layout;

void draw_page_nodes();
void draw_page_text();
void draw_page_rect();
void measure_page_table();
void draw_page_table_borders();

void draw_page_table(void *ot, PageTable **table_p)
{
    PageTable *tbl = *table_p;
    short pad = tbl->cellpad;
    short spc = tbl->cellspace;
    unsigned short border = tbl->border;
    short saved_left = g_gtmenu_page_layout.font.left;

    if (tbl->flags & 0x80000000) {
        return;
    }
    tbl->flags |= 0x80000000;
    g_gtmenu_page_layout.flags |= 0x200;
    g_gtmenu_page_layout.saved = g_gtmenu_page_layout.cur;

    measure_page_table(table_p);
    if ((*table_p)->flags & 0x800) {
        draw_page_table_borders(ot, table_p);
    }

    if ((*table_p)->caption != 0) {
        g_gtmenu_page_layout.cur.x += ((*table_p)->w - (*table_p)->caption_len * (g_gtmenu_page_layout.font.w / 2)) / 2;
        if ((*table_p)->flags & 0x20) {
            g_gtmenu_page_layout.cur.y += (*table_p)->h + pad * 2;
        }
        draw_page_text(ot, table_p);
        if ((*table_p)->flags & 0x20) {
            g_gtmenu_page_layout.cur.y = g_gtmenu_page_layout.saved.y;
        }
    }

    g_gtmenu_page_layout.cur.x = g_gtmenu_page_layout.font.left + (pad + border + spc);
    g_gtmenu_page_layout.cur.y += pad + border + spc;
    g_gtmenu_page_layout.saved = g_gtmenu_page_layout.cur;

    {
        int col = 0;
        int row = 0;
        PageCell *cell;
        PageCell *next;
        for (cell = (*table_p)->head, next = cell->next; cell != 0; cell = next, next = cell->next) {
            PageRect r;
            PageCursorPoint orig;
            r.x = g_gtmenu_page_layout.cur.x;
            r.y = g_gtmenu_page_layout.cur.y;
            orig = g_gtmenu_page_layout.cur;
            if (cell->flags & 0x8000) {
                g_gtmenu_page_layout.flags |= 0x10000;
            } else {
                g_gtmenu_page_layout.flags &= ~0x10000;
            }
            g_gtmenu_page_layout.font.left = (g_gtmenu_page_layout.cur.x += pad);
            g_gtmenu_page_layout.cur.y += ((*table_p)->dims[row].h - cell->h) / 2;
            draw_page_nodes(ot, &cell->head);
            if (cell->flags & 0x10000) {
                r.w = (*table_p)->dims[col].w;
                r.h = (*table_p)->dims[row].h;
                draw_page_rect(ot, cell->bg_color, r);
            }
            g_gtmenu_page_layout.cur.x = orig.x + (*table_p)->dims[col].w + spc;
            g_gtmenu_page_layout.cur.y = orig.y;
            col++;
            if (col >= (*table_p)->cols) {
                col = 0;
                g_gtmenu_page_layout.cur.x = g_gtmenu_page_layout.saved.x;
                g_gtmenu_page_layout.cur.y = orig.y + (*table_p)->dims[row].h + spc;
                row++;
            }
        }
        if ((*table_p)->caption != 0 && (cell->flags & 0x20)) {
            g_gtmenu_page_layout.cur.y = g_gtmenu_page_layout.saved.y + (*table_p)->h + (g_gtmenu_page_layout.font.h + g_gtmenu_page_layout.font.dy);
        }
    }
    g_gtmenu_page_layout.font.left = saved_left;
}
