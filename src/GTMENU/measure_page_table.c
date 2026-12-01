typedef union {
    int raw;
    struct {
        unsigned short width;
        unsigned short height;
    } s;
} TextExtent;

struct TextNode;

typedef struct LayoutItem {
    int lead_padding[2];
    TextExtent extent;
    int padC[3];
    struct TextNode *text;
    int pad1C;
    struct LayoutItem *next;
} LayoutItem;

typedef struct {
    unsigned short col_w;
    unsigned short row_h;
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
    CellSize sizes[20];
    LayoutItem *items;
} LayoutTable;

TextExtent measure_text_nodes(struct TextNode *list);

void measure_page_table(LayoutTable **table)
{
    LayoutItem *item;
    TextExtent ext;
    TextExtent size;
    int col = 0;
    int row = 0;
    short margin = (*table)->cellpad * 2;
    short pad = (*table)->cellspace;
    short ncols = (*table)->cols;
    short nrows = (*table)->rows;
    short sum;

    for (item = (*table)->items; item != 0; item = item->next) {
        ext = measure_text_nodes(item->text); item->extent = ext; size = ext; size.s.width = margin + size.s.width; size.s.height = margin + size.s.height;
        if ((*table)->sizes[row].row_h < size.s.height) {
            (*table)->sizes[row].row_h = size.s.height;
        }
        if ((*table)->sizes[col].col_w < size.s.width) {
            (*table)->sizes[col].col_w = size.s.width;
        }
        if (++col >= ncols) {
            col = 0;
            row++;
        }
    }
    sum = 0;
    for (col = 0; col < ncols; col++) {
        sum += (*table)->sizes[col].col_w;
    }
    (*table)->w = sum + pad * (ncols + 1) + (*table)->border * 2;
    sum = 0;
    for (row = 0; row < nrows; row++) {
        sum += (*table)->sizes[row].row_h;
    }
    (*table)->h = sum + pad * (nrows + 1) + (*table)->border * 2;
}
