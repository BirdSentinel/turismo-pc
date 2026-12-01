#include "page_node.h"
#include "page_screen.h"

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
    int next;
    PageCursorPoint pos;
} PageLinkAreaAnchor;

extern unsigned short g_gtmenu_cur_page_id;
extern PageCursorState g_gtmenu_page_cursor_state;

int get_front_ot(void);
int load_mdec_image(void *, PageRect *);
int find_link_area_group();
void draw_page_rect();
PageCursorPoint load_page_tim_tex(PageImage *, int, int);
PageCursorPoint draw_page_cached_image(void *, PageImage *);

#ifdef VERSION_EU
#define BG_TOP_Y 16
#else
#define BG_TOP_Y 0
#endif

void apply_volume_noop_us(void *ot, PageImage *node)
{
    PageLinkAreaAnchor *anchor = 0;
    int width = g_gtmenu_page_cursor_state.font.right - g_gtmenu_page_cursor_state.font.left;
    PageRect bg = { 0, 256, 0, 0 };
    PageRect r;

    if (node->flags & 0x80000000) {
        return;
    }
    node->flags |= 0x80000000;

    if (node->flags & PAGE_IMAGE_BACKGROUND) {
        if (node->flags & 0x00100000) {
            r.x = 0;
            r.y = BG_TOP_Y;
            r.w = g_gtmenu_page_screen_cfg.w;
            r.h = 480;
            if (load_mdec_image(node->name, &r) == 0) {
                anchor = (PageLinkAreaAnchor *)find_link_area_group(g_gtmenu_page_screen_cfg.bg_anchor_name);
                if (anchor != 0) {
                    anchor->pos.x = 0;
                    anchor->pos.y = BG_TOP_Y;
                }
            }
        } else if (node->flags & 0x00010000) {
            anchor = (PageLinkAreaAnchor *)find_link_area_group(g_gtmenu_page_screen_cfg.bg_anchor_name);
            if (anchor != 0) {
                anchor->pos.x = 0;
                anchor->pos.y = BG_TOP_Y;
            }
        } else if (node->flags & PAGE_IMAGE_SOLID) {
            if (g_gtmenu_cur_page_id == 655) {
                bg.y = 0;
            } else {
                bg.y = g_gtmenu_page_screen_cfg.top;
            }
            bg.w = g_gtmenu_page_screen_cfg.w;
            bg.h = g_gtmenu_page_screen_cfg.h - bg.y;
            draw_page_rect(ot, node->color, bg);
        }
    } else {
        if (node->tag != 0) {
            anchor = (PageLinkAreaAnchor *)find_link_area_group(node->tag);
        }
        if (node->flags & 0x00010000) {
            {
                int c = g_gtmenu_page_screen_cfg.clut_x;
                int im;
                PageCursorPoint dim;
                c |= g_gtmenu_page_screen_cfg.clut_y << 16;
                im = g_gtmenu_page_screen_cfg.img_x;
                im |= g_gtmenu_page_screen_cfg.img_y << 16;
                dim = load_page_tim_tex(node, c, im);
                if (dim.x >= width) {
                    g_gtmenu_page_cursor_state.cur_x = g_gtmenu_page_cursor_state.font.left;
                } else {
                    g_gtmenu_page_cursor_state.cur_x = (width - dim.x) / 2;
                }
            }
            {
                PageCursorPoint pos = draw_page_cached_image((void *)get_front_ot(), node);
                if (anchor != 0) {
                    anchor->pos = pos;
                }
            }
        } else if (node->flags & 0x00100000) {
            r.x = g_gtmenu_page_cursor_state.cur_x;
            r.y = g_gtmenu_page_cursor_state.cur_y;
            if (anchor != 0) {
                anchor->pos.x = r.x;
                anchor->pos.y = r.y;
            }
            r.w = g_gtmenu_page_screen_cfg.w;
            r.h = 480;
            load_mdec_image(node->name, &r);
        }
    }
}
