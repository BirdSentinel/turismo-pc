/* Draws a page image whose texture the page state already holds as a sprite at the page
   cursor (at the right margin for flag 0x40), advances the cursor and returns where it drew. */
#include "page_node.h"

#define LINK_PRIM(ot, p) { \
    unsigned int _tmp; \
    unsigned int _sh = (unsigned int)(p) << 8; \
    __asm__ volatile ("lwl %0, 2(%1)" : "=r"(_tmp) : "r"(ot)); \
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(_sh), "r"(ot) : "memory"); \
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(_tmp), "r"(p) : "memory"); \
}

typedef struct {
    unsigned short x;
    unsigned short y;
} __attribute__((aligned(4))) PageCursorPoint;

struct PageLinkRectBounds {
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
};

struct PageLinkSource {
    char *base;
};

typedef struct {
    union {
        struct {
            unsigned int clut_x : 6;
            unsigned int clut_y : 9;
            unsigned int clut_pad : 1;
            unsigned int tp_x : 4;
            unsigned int tp_y : 1;
            unsigned int abr : 2;
            unsigned int tp : 2;
            unsigned int tp_pad : 7;
        } b;
        struct {
            unsigned short clut;
            unsigned short tpage;
        } r;
    } u;
    short tu;
    short tv;
} TexInfo;

typedef struct {
    short w;
    unsigned short h;
    unsigned short dy;
    unsigned short after_dy_padding;
    short left;
    short right;
} FontState;

typedef struct {
    int f0;
    int flags;
} PageLayoutCell;

typedef struct {
    unsigned short cur_x;
    unsigned short cur_y;
    unsigned char before_flags_padding[4];
    int flags;
    unsigned char padC[0x14];
    int link_color;
    unsigned char before_cur_color_padding[0x08];
    int cur_color;
    unsigned char before_font_padding[0x18];
    FontState font;
    unsigned char after_font_padding[2];
    short bottom;
    unsigned char after_bottom_padding[0x0C];
    void *f64;
    int *f68;
    PageLayoutCell *f6C;
    unsigned short f70;
    unsigned short f72;
    unsigned char before_tex_padding[0x18];
    TexInfo tex;
} PageCursorState;

typedef struct {
    unsigned char ot_addr[3];
    unsigned char len;
    unsigned int code;
    short x;
    short y;
    unsigned char u;
    unsigned char v;
    unsigned short clut;
    short w;
    short h;
} SprtPrim;

typedef struct {
    unsigned char ot_addr[3];
    unsigned char len;
    unsigned int code;
} TpagePrim;

extern PageCursorState g_gtmenu_page_cursor_state;
extern unsigned int *g_gtmenu_pkt_ptr;

void add_page_link_rect(struct PageLinkRectBounds, struct PageLinkSource *);

PageCursorPoint draw_page_cached_image(void *ot, PageImage *image)
{
    PageCursorPoint pos;
    struct PageLinkRectBounds rect;
    SprtPrim *sprt;
    TpagePrim *tpage;

    if (image->flags & 0x40)
        g_gtmenu_page_cursor_state.cur_x = (g_gtmenu_page_cursor_state.font.right -= image->size.dim.w);

    sprt = (SprtPrim *)g_gtmenu_pkt_ptr;
    g_gtmenu_pkt_ptr = (unsigned int *)(sprt + 1);
    LINK_PRIM(ot, sprt);
    sprt->len = 4;
    sprt->code = 0x64808080;
    pos.x = g_gtmenu_page_cursor_state.cur_x;
    rect.x = sprt->x = g_gtmenu_page_cursor_state.cur_x;
    pos.y = g_gtmenu_page_cursor_state.cur_y;
    rect.y = sprt->y = g_gtmenu_page_cursor_state.cur_y;
    rect.w = sprt->w = image->size.dim.w;
    rect.h = sprt->h = image->size.dim.h;
    sprt->u = g_gtmenu_page_cursor_state.tex.tu;
    sprt->v = g_gtmenu_page_cursor_state.tex.tv;
    sprt->clut = g_gtmenu_page_cursor_state.tex.u.r.clut;

    tpage = (TpagePrim *)g_gtmenu_pkt_ptr;
    g_gtmenu_pkt_ptr = (unsigned int *)(tpage + 1);
    LINK_PRIM(ot, tpage);
    tpage->len = 1;
    tpage->code = g_gtmenu_page_cursor_state.tex.u.r.tpage | 0xe1000200;
    if (g_gtmenu_page_cursor_state.flags & 0x100)
        add_page_link_rect(rect, (struct PageLinkSource *)g_gtmenu_page_cursor_state.f64);
    g_gtmenu_page_cursor_state.flags |= (unsigned short)image->flags;
    g_gtmenu_page_cursor_state.f70 = (g_gtmenu_page_cursor_state.cur_x += rect.w);
    g_gtmenu_page_cursor_state.f72 = rect.y + rect.h;
    return pos;
}
