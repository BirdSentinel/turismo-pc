typedef struct {
    short x;
    short y;
} __attribute__((aligned(4))) PageCursorPoint;

typedef struct {
    short x0;
    short y0;
    short x1;
    short y1;
} PageBorderBox;

typedef struct {
    int lead_padding[2];
    PageCursorPoint cur;
    PageCursorPoint saved;
} PageLayout;

typedef struct {
    short col_w;
    short row_h;
} CellSize;

typedef struct {
    int lead_padding[2];
    short w;
    short h;
    int padC;
    short before_border_padding;
    short border;
    short cellpad;
    short cellspace;
    short before_cols_padding;
    short cols;
    short rows;
    short pad1E;
    CellSize sizes[1];
} PageTableBorderLayout;

extern PageLayout g_gtmenu_page_layout;
unsigned char *draw_convex_poly_f();
void *draw_filled_rect();

void draw_page_table_borders(void *ot, PageTableBorderLayout **table_p)
{
    PageTableBorderLayout *t = *table_p;
    short x0 = t->cellpad + g_gtmenu_page_layout.saved.x;
    short y0 = t->cellpad + g_gtmenu_page_layout.saved.y;
    short pad = t->cellspace;
    short border = t->border;
    short x1 = x0 + t->w - 1;
    short y1 = y0 + t->h - 1;
    PageCursorPoint quad[4];
    PageBorderBox box;
    int i;

    quad[0].x = x0;
    quad[0].y = y0;
    quad[1].x = x1 + border;
    quad[1].y = y0;
    quad[2].y = border + y0;
    quad[2].x = x1;
    quad[3].x = border + x0;
    quad[3].y = quad[2].y;
    draw_convex_poly_f(ot, quad, 4, 0);

    quad[1] = quad[3];
    quad[2].x = quad[3].x;
    quad[2].y = y1;
    quad[3].x = quad[0].x;
    quad[3].y = y1 + border;
    draw_convex_poly_f(ot, quad, 4, 0);

    quad[0] = quad[2];
    quad[1].x = x1;
    quad[1].y = quad[0].y;
    quad[2].x = x1 + border;
    quad[2].y = y1 + border;
    draw_convex_poly_f(ot, quad, 4, 0);

    quad[3] = quad[1];
    quad[0].x = x1;
    quad[0].y = border + y0;
    quad[1].x = x1 + border;
    quad[1].y = y0;
    draw_convex_poly_f(ot, quad, 4, 0);

    box.x0 = border + x0;
    box.y0 = border + y0;
    box.x1 = pad + (border + x0);
    box.y1 = y1;
    for (i = 0; i < (*table_p)->cols; i++) {
        draw_filled_rect(ot, &box, 0);
        box.x0 += pad + (*table_p)->sizes[i].col_w;
        box.x1 = pad + box.x0;
    }
    draw_filled_rect(ot, &box, 0);

    box.x0 = x0 + border;
    box.y0 = y0 + border;
    box.y1 = pad + box.y0;
    box.x1 = x1;
    for (i = 0; i < (*table_p)->rows; i++) {
        draw_filled_rect(ot, &box, 0);
        box.y0 += pad + (*table_p)->sizes[i].row_h;
        box.y1 = pad + box.y0;
    }
    draw_filled_rect(ot, &box, 0);
}
