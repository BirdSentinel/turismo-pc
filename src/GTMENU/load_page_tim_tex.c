typedef struct {
    unsigned short x;
    unsigned short y;
} __attribute__((aligned(4))) PageCursorPoint;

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

extern PageLayout g_gtmenu_page_layout;

int menu_img_load();
int upload_tim_block(void *block, int xy, int limit);
void heap_free(void *buf);

PageCursorPoint load_page_tim_tex(ImgNode *node, int clut_xy, int img_xy)
{
    void *buf;
    int *tim;
    int *blk;
    short img_y;
    PageCursorPoint dim;

    buf = (void *)menu_img_load(node->name);
    blk = buf;
    if (blk == 0) {
        PageCursorPoint zero = { 0, 0 };
        return zero;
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

    img_xy = upload_tim_block(blk, img_xy, -1);
    g_gtmenu_page_layout.tex.u.r.clut = (g_gtmenu_page_layout.tex.u.r.tpage = 0);
    g_gtmenu_page_layout.tex.u.b.clut_x = clut_xy & 0x3f;
    g_gtmenu_page_layout.tex.u.b.clut_y = clut_xy >> 16;
    g_gtmenu_page_layout.tex.u.b.tp_x = (unsigned int)img_xy >> 6;
    img_y = img_xy >> 16;
    g_gtmenu_page_layout.tex.u.b.tp_y = img_y >> 8;
    g_gtmenu_page_layout.tex.u.b.abr = 1;
    g_gtmenu_page_layout.tex.u.b.tp = *tim & 3;
    g_gtmenu_page_layout.tex.tu = (img_xy & 0x3f) << (2 - (*tim & 7));
    g_gtmenu_page_layout.tex.tv = img_y & 0xff;
    heap_free(buf);
    return dim;
}
