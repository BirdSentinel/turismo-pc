#ifndef GTMENU_PAGE_NODE_H
#define GTMENU_PAGE_NODE_H

/* A parsed page is a list of nodes, each pointing to its element: text, image, table, box or break. */

#include "page_table.h"

typedef struct {
    int type;
    int flags;
    int after_flags_reserved;
    char *text;
    int len;
} PageText;

typedef struct {
    int type;
    unsigned int flags;
    union {
        struct { short w, h; } dim;
        int word;
    } size;
    char name[32];
    char tag[32];
    unsigned int color;
} PageImage;

typedef struct {
    int type;
    int flags;
    short w;
    short h;
} PageBox;

typedef struct {
    int type;
    int flags;
} PageBreak;

typedef struct PageNode {
    union {
        void *raw;
        int *type;
        PageText *text;
        PageImage *image;
        PageTable *table;
        PageBox *box;
        PageBreak *brk;
    } data;
    struct PageNode *next;
} PageNode;

/* The page parser's state: while it is inside a table cell, nodes go to that cell. */
typedef struct {
    unsigned int flags;
    unsigned char after_flags_padding[140];
    PageNode *table;
    PageCell *cell;
} PageParseState;

#define PAGE_PARSE_IN_CELL 0x200
#define PAGE_PARSE_IN_CAPTION 0x400   /* text goes to the active table's caption */

/* The table being filled: PageParseState.table. */
extern PageNode *g_gtmenu_page_active_table_node;

#define PAGE_NODE_TEXT 0x8000
#define PAGE_NODE_IMAGE 0x8001
#define PAGE_NODE_TABLE 0x8004
#define PAGE_NODE_BOX 0x8005
#define PAGE_NODE_SPACED_BREAK 0x803d

#define PAGE_IMAGE_BACKGROUND 0x01000000U
#define PAGE_IMAGE_SOLID 0x02000000U

PageNode *new_page_node(void);
void *alloc_page_data(int size);
void append_page_box(int list, int flags, int h, int w);
void append_page_image(int list, int align, char *name, char *tag);

#endif
