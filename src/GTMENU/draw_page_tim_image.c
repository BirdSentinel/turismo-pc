typedef struct {
    unsigned short x;
    unsigned short y;
} __attribute__((aligned(4))) PageCursorPoint;

typedef struct {
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
} PageRect;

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
    int lead_padding[2];
    PageCursorPoint cur;
    PageCursorPoint saved;
    int flags;
    unsigned char after_flags_padding[0x3C];
    short font_w;
    unsigned short font_h;
    unsigned short font_dy;
    unsigned short before_margins_padding;
    short left;
    short right;
    unsigned char pad5C[0x10];
    void *f6C;
    unsigned char after_link_padding[0x08];
    unsigned short f78;
    unsigned short f7A;
    unsigned char pad7C[0x18];
    TexInfo tex;
} PageLayout;

typedef struct {
    unsigned short img_x;
    unsigned short img_y;
    unsigned short clut_x;
    unsigned short clut_y;
    int max_h;
} VramAlloc;

typedef struct {
    int f0;
    int flags;
    short w;
    short h;
    char name[1];
} ImgNode;

typedef struct {
    int len;
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
} TimBlock;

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

extern VramAlloc g_gtmenu_inline_img_vram_alloc;
extern PageLayout g_gtmenu_page_layout;
extern unsigned int *g_gtmenu_pkt_ptr;

int menu_img_load();
void add_page_link_rect();
int upload_tim_block();
void heap_free();

static PageCursorPoint draw_page_tim_image(void *ot, ImgNode *node)
{
    int avail_w = g_gtmenu_page_layout.right - g_gtmenu_page_layout.left;
    void *buf;
    int max_h = g_gtmenu_inline_img_vram_alloc.max_h;
    int clut_xy = g_gtmenu_inline_img_vram_alloc.clut_x | (g_gtmenu_inline_img_vram_alloc.clut_y << 16);
    int img_xy = g_gtmenu_inline_img_vram_alloc.img_x | (g_gtmenu_inline_img_vram_alloc.img_y << 16);
    int *tim;
    int *blk;
    TimBlock *p;
    TimBlock tb;
    PageCursorPoint ret;
    PageRect r;
    PageCursorPoint dim;

    buf = (void *)menu_img_load(node->name);
    blk = (int *)buf;
    if (blk == 0) {
        { PageCursorPoint z = { 0, 0 }; return z; }
    }
    tim = ++blk;
    blk = tim + 1;

    if (*tim & 8) {
        clut_xy = upload_tim_block(blk, clut_xy, -1);
        blk = (int *)((char *)blk + tim[1]);
    }

    {
        unsigned short w = ((TimBlock *)blk)->w << (2 - (*tim & 7));
        unsigned short h;
        dim.x = w;
        node->w = w;
        h = ((TimBlock *)blk)->h;
        dim.y = h;
        node->h = h;
    }

    p = (TimBlock *)blk;
    if (g_gtmenu_page_layout.flags & 1) {
        if ((int)dim.x >= avail_w) {
            g_gtmenu_page_layout.cur.x = g_gtmenu_page_layout.left;
        } else {
            g_gtmenu_page_layout.cur.x = (avail_w - (int)dim.x) / 2;
        }
    }
    if (node->flags & 0x40) {
        g_gtmenu_page_layout.cur.x = (g_gtmenu_page_layout.right -= node->w);
    }
    if ((int)dim.y >= max_h) {
        tb.x = p->x;
        tb.y = p->y;
        tb.w = p->w;
        tb.h = max_h;
        tb.len = tb.w * tb.h + 12;
    } else {
        SprtPrim *sp;
        TpagePrim *tp;
        short img_y;

        img_xy = upload_tim_block(p, img_xy, -1);
        g_gtmenu_page_layout.tex.u.r.clut = (g_gtmenu_page_layout.tex.u.r.tpage = 0);
        g_gtmenu_page_layout.tex.u.b.clut_x = clut_xy & 0x3f;
        g_gtmenu_page_layout.tex.u.b.clut_y = clut_xy >> 16;
        g_gtmenu_page_layout.tex.u.b.tp_x = (unsigned int)img_xy >> 6;
        img_y = img_xy >> 16;
        g_gtmenu_page_layout.tex.u.b.tp_y = img_y >> 8;
        g_gtmenu_page_layout.tex.u.b.abr = 1;
        g_gtmenu_page_layout.tex.u.b.tp = *tim & 3;
        sp = (SprtPrim *)g_gtmenu_pkt_ptr;
        g_gtmenu_pkt_ptr = (unsigned int *)(sp + 1);
        g_gtmenu_page_layout.tex.tu = (img_xy & 0x3f) << (2 - (*tim & 7));
        g_gtmenu_page_layout.tex.tv = img_y & 0xff;
        {
            register unsigned int ot_next __asm__("$3");
            __asm__ volatile (
                "lwl %0, 2(%1)\n\t"
                "swl %2, 2(%3)\n\t"
                "swl %0, 2(%4)"
                : "=&r"(ot_next)
                : "r"(ot), "r"((unsigned int)sp << 8), "r"(ot), "r"(sp)
                : "memory");
        }
        sp->len = 4;
        sp->code = 0x64808080;
        ret.x = g_gtmenu_page_layout.cur.x;
        r.x = sp->x = g_gtmenu_page_layout.cur.x;
        ret.y = g_gtmenu_page_layout.cur.y;
        r.y = sp->y = g_gtmenu_page_layout.cur.y;
        r.w = sp->w = node->w;
        r.h = sp->h = node->h;
        sp->u = g_gtmenu_page_layout.tex.tu;
        sp->v = g_gtmenu_page_layout.tex.tv;
        sp->clut = g_gtmenu_page_layout.tex.u.r.clut;

        tp = (TpagePrim *)g_gtmenu_pkt_ptr;
        g_gtmenu_pkt_ptr = (unsigned int *)(tp + 1);
        {
            register unsigned int ot_next __asm__("$3");
            __asm__ volatile (
                "lwl %0, 2(%1)\n\t"
                "swl %2, 2(%3)\n\t"
                "swl %0, 2(%4)"
                : "=&r"(ot_next)
                : "r"(ot), "r"((unsigned int)tp << 8), "r"(ot), "r"(tp)
                : "memory");
        }
        tp->len = 1;
        tp->code = g_gtmenu_page_layout.tex.u.r.tpage | 0xe1000200;
    }
    if (g_gtmenu_page_layout.flags & 0x100) {
        add_page_link_rect(r, g_gtmenu_page_layout.f6C);
    }
    g_gtmenu_page_layout.flags |= (unsigned short)node->flags;
    g_gtmenu_page_layout.f78 = (g_gtmenu_page_layout.cur.x += r.w);
    g_gtmenu_page_layout.f7A = r.y + r.h;
    heap_free(buf);
    return ret;
}
