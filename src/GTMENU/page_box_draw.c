/* Draws a page box once: a grey (or, with flag 0x1000000, black) tile of the box's
   size centred between the margins on its own line, moving the cursor below it. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "gt_render.h"
#include "page_node.h"

typedef struct {
    unsigned short w;
    unsigned short h;
    unsigned short dy;
    unsigned short after_dy_padding;
    short left;
    short right;
} FontState;

typedef struct {
    unsigned short cur_x;
    unsigned short cur_y;
    unsigned char before_flags_padding[4];
    int flags;
    unsigned char padC[0x3C];
    FontState font;
} PageCursorState;

typedef struct {
    u_long tag;
    u_long rgbc;
    short x0, y0;
    short w, h;
} TileRect;

extern PageCursorState g_gtmenu_page_cursor_state;
extern unsigned int *g_gtmenu_pkt_ptr;

#define ADD_PRIM_RAW(ot, p) { \
    register unsigned int __t; \
    unsigned int __tag = (unsigned int)(p) << 8; \
    __asm__ volatile ("lwl %0, 2(%1)" : "=&r"(__t) : "r"(ot) : "memory"); \
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(__tag), "r"(ot) : "memory"); \
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(__t), "r"(p) : "memory"); \
}

void draw_page_box(u_long *ot, PageBox *box)
{
    unsigned int color = 0x808080;
    short left = g_gtmenu_page_cursor_state.font.left;
    short right = g_gtmenu_page_cursor_state.font.right;
    RECT r;
    TileRect *p;

    if (box->flags & 0x80000000)
        return;
    box->flags |= 0x80000000;
    if (box->flags & 0x1000000)
        color = 0;
    if (g_gtmenu_page_cursor_state.cur_x != left) {
        g_gtmenu_page_cursor_state.cur_y += g_gtmenu_page_cursor_state.font.h;
        g_gtmenu_page_cursor_state.cur_x = left;
    }
    r.w = box->w;
    r.h = box->h;
    r.x = left + (right - left - r.w) / 2;
    r.y = g_gtmenu_page_cursor_state.cur_y += 4;
    g_gtmenu_page_cursor_state.cur_y += r.h + 4;
    p = (TileRect *)g_gtmenu_pkt_ptr;
    g_gtmenu_pkt_ptr = (unsigned int *)(p + 1);
    ADD_PRIM_RAW(ot, p);
    setlen(p, 3);
    p->rgbc = color | 0x62000000;
    p->x0 = r.x;
    p->y0 = r.y;
    p->w = r.w;
    p->h = r.h;
}
