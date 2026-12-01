typedef struct {
    unsigned short f0;
    unsigned short f2;
} PageFontDimensions;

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
    unsigned char after_font_padding[0x14];
    int *f68;
    int f6C;
    unsigned char before_wrap_bottom_padding[2];
    unsigned short f72;
} PageCursorState;

typedef struct {
    unsigned char tag;
    unsigned char after_tag_padding[3];
    int flags;
} TagNode;

typedef struct {
    unsigned short w, h, dy, f6;
} PageBodyFontConfig;

typedef struct {
    unsigned short left;
    unsigned short right;
} PageBounds;

extern PageFontDimensions g_gtmenu_page_saved_font_size;
extern PageBounds g_gtmenu_page_default_bounds;
extern PageBodyFontConfig g_gtmenu_page_body_font_cfg;
extern PageFontDimensions g_gtmenu_page_h1_font_size;
extern PageFontDimensions g_gtmenu_page_h2_font_size;
extern PageFontDimensions g_gtmenu_page_h3_font_size;
extern PageFontDimensions g_gtmenu_page_h4_font_size;
extern PageFontDimensions g_gtmenu_page_h5_font_size;
extern PageCursorState g_gtmenu_page_cursor_state;

void end_image_wrap(void);

#define SET_FONT(src)                      \
    do {                                   \
        g_gtmenu_page_saved_font_size.f0 = g_gtmenu_page_cursor_state.font.w; \
        g_gtmenu_page_saved_font_size.f2 = g_gtmenu_page_cursor_state.font.h; \
        g_gtmenu_page_cursor_state.font.w = (src).f0;      \
        g_gtmenu_page_cursor_state.font.h = (src).f2;      \
    } while (0)

void apply_page_tag(TagNode *node)
{
    unsigned short w = g_gtmenu_page_cursor_state.font.w;
    int h = g_gtmenu_page_cursor_state.font.h;
    int dy = g_gtmenu_page_cursor_state.font.dy;
    short left = g_gtmenu_page_cursor_state.font.left;
    unsigned char code = node->tag;
    int line_h;
    code -= 8;
    line_h = dy + h;
    if (node->flags & 0x80000000) {
        return;
    }
    node->flags |= 0x80000000;

    if (code & 0x80) {
        switch (code & 0x7f) {
        case 1:
            g_gtmenu_page_cursor_state.flags &= ~0x100;
            break;
        case 0x2f:
            g_gtmenu_page_cursor_state.flags &= ~0x1000;
            break;
        case 7:
        case 0x11:
        case 0x3d:
            g_gtmenu_page_cursor_state.flags &= ~0x10000;
            break;
        case 2:
        case 3:
        case 4:
        case 6:
        case 0x28:
        case 0x36:
        case 0x4a:
            g_gtmenu_page_cursor_state.flags &= ~0x20000;
            break;
        case 0x48:
            g_gtmenu_page_cursor_state.flags &= ~0x40000;
            break;
        case 0x10:
            g_gtmenu_page_cursor_state.flags &= ~1;
            if (g_gtmenu_page_cursor_state.cur_x != left) {
                if (*g_gtmenu_page_cursor_state.f68 == 0x8001) {
                    g_gtmenu_page_cursor_state.cur_y = g_gtmenu_page_cursor_state.f72;
                } else {
                    g_gtmenu_page_cursor_state.cur_y = line_h + g_gtmenu_page_cursor_state.cur_y;
                }
            }
            g_gtmenu_page_cursor_state.cur_x = left;
            break;
        case 0x40:
            g_gtmenu_page_cursor_state.flags &= ~0x200;
            break;
        case 0x1f:
        case 0x20:
        case 0x21:
        case 0x22:
        case 0x23:
        case 0x24:
            g_gtmenu_page_cursor_state.font.w = g_gtmenu_page_saved_font_size.f0;
            g_gtmenu_page_cursor_state.font.h = g_gtmenu_page_saved_font_size.f2;
            break;
        }
    } else {
        switch (code & 0x7f) {
        case 0x35:
            if (*g_gtmenu_page_cursor_state.f68 == 0x8001) {
                g_gtmenu_page_cursor_state.cur_y = g_gtmenu_page_cursor_state.f72;
            } else if (g_gtmenu_page_cursor_state.cur_x != left) {
                g_gtmenu_page_cursor_state.cur_y += (short)line_h * 2;
            } else {
                g_gtmenu_page_cursor_state.cur_y = line_h + g_gtmenu_page_cursor_state.cur_y;
            }
            end_image_wrap();
            g_gtmenu_page_cursor_state.cur_x = left;
            break;
        case 0xe:
            if (*g_gtmenu_page_cursor_state.f68 == 0x8001) {
                g_gtmenu_page_cursor_state.cur_y = g_gtmenu_page_cursor_state.f72;
            } else {
                g_gtmenu_page_cursor_state.cur_y = line_h + g_gtmenu_page_cursor_state.cur_y;
            }
            end_image_wrap();
            g_gtmenu_page_cursor_state.cur_x = left;
            break;
        case 0x19:
            if (g_gtmenu_page_cursor_state.cur_y <= g_gtmenu_page_cursor_state.f72) {
                g_gtmenu_page_cursor_state.cur_y = g_gtmenu_page_cursor_state.f72;
                g_gtmenu_page_cursor_state.font.left = g_gtmenu_page_default_bounds.left;
                g_gtmenu_page_cursor_state.font.right = g_gtmenu_page_default_bounds.right;
                left = g_gtmenu_page_default_bounds.left;
            } else if (g_gtmenu_page_cursor_state.cur_x != left) {
                g_gtmenu_page_cursor_state.cur_y = line_h + g_gtmenu_page_cursor_state.cur_y;
            }
            g_gtmenu_page_cursor_state.cur_x = left;
            break;
        case 0x14:
            if (g_gtmenu_page_cursor_state.cur_y <= g_gtmenu_page_cursor_state.f72) {
                g_gtmenu_page_cursor_state.cur_y = g_gtmenu_page_cursor_state.f72;
                g_gtmenu_page_cursor_state.font.left = g_gtmenu_page_default_bounds.left;
                g_gtmenu_page_cursor_state.font.right = g_gtmenu_page_default_bounds.right;
                left = g_gtmenu_page_default_bounds.left;
            } else if (g_gtmenu_page_cursor_state.cur_x != left) {
                g_gtmenu_page_cursor_state.cur_y = line_h + g_gtmenu_page_cursor_state.cur_y;
            }
            g_gtmenu_page_cursor_state.cur_x = left + (short)w * 6;
            break;
        case 7:
        case 0x11:
        case 0x3d:
            g_gtmenu_page_cursor_state.flags |= 0x10000;
            break;
        case 2:
        case 3:
        case 4:
        case 6:
        case 0x28:
        case 0x36:
        case 0x4a:
            g_gtmenu_page_cursor_state.flags |= 0x20000;
            break;
        case 0x48:
            g_gtmenu_page_cursor_state.flags |= 0x40000;
            break;
        case 0x10:
            g_gtmenu_page_cursor_state.flags |= 1;
            break;
        case 0x46:
            g_gtmenu_page_cursor_state.font.left = *(short *)(g_gtmenu_page_cursor_state.f6C + 8);
            break;
        case 0x1f:
            SET_FONT(g_gtmenu_page_h1_font_size);
            break;
        case 0x20:
            SET_FONT(g_gtmenu_page_h2_font_size);
            break;
        case 0x21:
            SET_FONT(g_gtmenu_page_h3_font_size);
            break;
        case 0x22:
            SET_FONT(g_gtmenu_page_h4_font_size);
            break;
        case 0x23:
            SET_FONT(g_gtmenu_page_h5_font_size);
            break;
        case 0x24:
            g_gtmenu_page_saved_font_size.f0 = g_gtmenu_page_cursor_state.font.w;
            g_gtmenu_page_saved_font_size.f2 = g_gtmenu_page_cursor_state.font.h;
            g_gtmenu_page_cursor_state.font.w = g_gtmenu_page_body_font_cfg.w;
            g_gtmenu_page_cursor_state.font.h = g_gtmenu_page_body_font_cfg.h;
            break;
        case 0x8006:
            g_gtmenu_page_cursor_state.flags |= 0x1000;
            break;
        }
    }
}
