/* The page background texture: uploads a TIM to VRAM and draws it as SPRT tiles. */
typedef struct {
    unsigned char ot_link_reserved[3];
    unsigned char len;
    unsigned int code;
    short x;
    short y;
    unsigned char u;
    unsigned char v;
    unsigned short clut;
    short w;
    short h;
} SprtPacket;

typedef struct {
    unsigned char ot_link_reserved[3];
    unsigned char len;
    unsigned int code;
} TpagePacket;

typedef struct {
    union {
        struct {
            unsigned short clut;
            unsigned short tpage;
        } s;
        struct {
            unsigned int pad : 16;
            unsigned int tx : 4;
            unsigned int ty : 1;
            unsigned int hi : 11;
        } bf;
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
    } u;
    unsigned int mode;
    short x;
    short y;
    short w;
    short h;
    int tail_padding;
} BackgroundTexture;

typedef struct {
    int bnum;
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
} TimBlock;

extern unsigned char *g_gtmenu_pkt_ptr;
extern BackgroundTexture g_gtmenu_bg_tex_state;
int upload_tim_block(void *, unsigned int, int);
void crt_memset(void *, int, int);

void draw_background_sprite(void *ot, int tpage, unsigned int xy, unsigned int wh)
{
    int ty;
    int tx;
    SprtPacket *sp;
    TpagePacket *tp;

    ty = (tpage & 0x10) << 4;
    tx = (tpage & 0x0f) << 6;
    sp = (SprtPacket *)g_gtmenu_pkt_ptr;
    g_gtmenu_pkt_ptr = (unsigned char *)(sp + 1);
    {
        register unsigned int ot_next __asm__("$3");
        __asm__ volatile (
            "lwl %0, 2(%1)\n\t"
            "swl %2, 2(%1)\n\t"
            "swl %0, 2(%3)"
            : "=&r"(ot_next)
            : "r"(ot), "r"((unsigned int)sp << 8), "r"(sp)
            : "memory"
        );
    }
    sp->len = 4;
    sp->code = 0x647f7f7fU;
    sp->x = xy;
    sp->y = xy >> 16;
    sp->u = (tx & 0x3f) << (2 - (g_gtmenu_bg_tex_state.mode & 7));
    sp->v = ty;
    sp->clut = g_gtmenu_bg_tex_state.u.s.clut;
    sp->w = wh;
    sp->h = wh >> 16;

    tp = (TpagePacket *)g_gtmenu_pkt_ptr;
    g_gtmenu_pkt_ptr = (unsigned char *)(tp + 1);
    {
        register unsigned int ot_next __asm__("$3");
        __asm__ volatile (
            "lwl %0, 2(%1)\n\t"
            "swl %2, 2(%1)\n\t"
            "swl %0, 2(%3)"
            : "=&r"(ot_next)
            : "r"(ot), "r"((unsigned int)tp << 8), "r"(tp)
            : "memory"
        );
    }
    tp->len = 1;
    g_gtmenu_bg_tex_state.u.bf.tx = tx >> 6;
    g_gtmenu_bg_tex_state.u.bf.ty = (ty != 0);
    tp->code = g_gtmenu_bg_tex_state.u.s.tpage | 0xe1000000U;
}

void load_background_tim(int *tim, unsigned int clut_xy, unsigned int img_xy)
{
    TimBlock *img;

    crt_memset(&g_gtmenu_bg_tex_state, 0, sizeof(g_gtmenu_bg_tex_state));
    g_gtmenu_bg_tex_state.mode = tim[1];
    if ((tim[1] & 8) == 0) {
        img = (TimBlock *)(tim + 2);
        upload_tim_block(img, img_xy, -1);
        g_gtmenu_bg_tex_state.y = img_xy >> 16;
        g_gtmenu_bg_tex_state.x = img_xy;
        g_gtmenu_bg_tex_state.w = img->w << (2 - (tim[1] & 7));
        g_gtmenu_bg_tex_state.h = img->h;
    } else {
        int *blk = tim + 2;
        img = (TimBlock *)((char *)blk + tim[2]);
        upload_tim_block(blk, clut_xy, -1);
        upload_tim_block(img, img_xy, -1);
        g_gtmenu_bg_tex_state.x = img_xy;
        g_gtmenu_bg_tex_state.y = img_xy >> 16;
        g_gtmenu_bg_tex_state.w = img->w << (2 - (tim[1] & 7));
        g_gtmenu_bg_tex_state.h = img->h;
        g_gtmenu_bg_tex_state.u.b.clut_x = clut_xy >> 4;
        g_gtmenu_bg_tex_state.u.b.clut_y = clut_xy >> 16;
        g_gtmenu_bg_tex_state.u.b.tp_x = img_xy >> 6;
        g_gtmenu_bg_tex_state.u.b.tp_y = (unsigned short)(img_xy >> 16) >> 8;
        g_gtmenu_bg_tex_state.u.b.abr = 1;
        g_gtmenu_bg_tex_state.u.b.tp = tim[1] & 3;
    }
}
