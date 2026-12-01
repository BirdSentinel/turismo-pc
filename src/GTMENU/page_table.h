#ifndef GTMENU_PAGE_TABLE_H
#define GTMENU_PAGE_TABLE_H

#define PAGE_TABLE_BYTES 120

struct PageNode;

typedef struct PageCell {
    int f0;
    int flags;
    unsigned short w;
    unsigned short h;
    short f0C;
    short f0E;
    short f10;
    short f12;
    unsigned int bg_color;
    struct PageNode *head;
    struct PageNode *tail;
    struct PageCell *next;
} PageCell;

typedef struct {
    int type;
    int flags;
    unsigned short w;
    unsigned short h;
    int caption;
    short caption_len;
    unsigned short border;
    short cellpad;
    short cellspace;
    short attr_width;
    short cols;
    short rows;
    short f1E;
    struct {
        unsigned short w;
        unsigned short h;
    } dims[20];
    PageCell *head;
    PageCell *tail;
} PageTable;

#define PAGE_CELL_BG_COLOR 0x10000

void begin_page_table(short border, short cellpad, short cellspace, short value);
PageCell *new_page_cell(void);
unsigned char *read_page_cell(unsigned char *p, PageCell *cell);
void append_page_cell(PageCell *cell);
void free_page_table(PageTable *table);

#endif
