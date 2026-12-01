int draw_spaced_text();
int font_text_width_spaced_gtos_us();
int font_set_face();
int draw_rect_outline();

typedef union {
    struct { short left, top, right, bottom; } edges;
    int words[2];
} Box;

static int setup_row_text_draw(int layer, const char **text, int x, int y, int color)
{
    Box box;
    Box bounds;
    short right, bottom;
    int offset;
    int endpoint;

    font_set_face(1);
    draw_spaced_text(layer, x + 2, y + 4, text[0], 0);
    endpoint = x + 112;
    right = endpoint;
    bottom = y + 17;
    font_set_face(2);
    offset = (font_text_width_spaced_gtos_us(2, text[1], 0) >> 1) - 176;
    draw_spaced_text(layer + 4, x - offset, y, text[1], 0);

    bounds.edges.left = x;
    bounds.edges.top = y;
    bounds.edges.right = right;
    bounds.edges.bottom = bottom;
    box = bounds;
    draw_rect_outline(layer, &box, color);

    bounds.edges.left = right;
    bounds.edges.top = y;
    bounds.edges.right = x + 239;
    bounds.edges.bottom = bottom;
    box = bounds;
    draw_rect_outline(layer, &box, color);
    return 17;
}

int menu_gray_color();
int menu_pulse_channel_gtmain();
void setup_row_set_color();
int setup_row_pair_draw();
int setup_row_single_draw();
int setup_row_gears_draw();
static int setup_row_text_draw();
void font_set_mode();
int font_set_tint();
int draw_rect_poly();
int add_tpage_prim();

typedef union {
    struct { short left, top, right, bottom; } edges;
    int words[2];
} SetupPageRect;

static inline void setup_set_box_edges(SetupPageRect *r, short x0, short y0, short x1, short y1)
{
    r->edges.left = x0;
    r->edges.top = y0;
    r->edges.right = x1;
    r->edges.bottom = y1;
}

typedef struct {
    signed char kind;
    unsigned char pad[3];
    void *data;
} SetupPageRowEntry;

typedef struct {
    signed char count;
    signed char selected;
    unsigned char after_selected_padding[2];
    SetupPageRowEntry *entries;
    const char *title;
    const char *col1;
    const char *col2;
    unsigned char before_color_padding;
    unsigned char r;
    unsigned char g;
    unsigned char b;
} SetupPageMenu;

void setup_page_draw(int layer, SetupPageMenu *menu, int x, int y, int fb_y, int alpha, int flags)
{
    SetupPageRect box;
    SetupPageRect bounds;
    int count;
    int selected;
    int half_alpha;
    SetupPageRowEntry *entries;
    int color;
    int row_y;
    int i;
    int w;
    short xm3, x242, y5, ym3, x111, y7, x109;
    short y_end, border_bottom;

    entries = menu->entries;
    half_alpha = alpha >> 1;
    count = menu->count;
    selected = menu->selected;

    color = menu_gray_color(alpha >> 2);
    font_set_face(1);
    font_set_mode(0);
    w = menu_gray_color(half_alpha);
    font_set_tint(w);
    row_y = 8;

    {
        int o = ((64 - font_text_width_spaced_gtos_us(1, menu->col1, 0)) >> 1) + 112;
        draw_spaced_text(layer, x + o, y, menu->col1, 0);
    }
    {
        int o = ((64 - font_text_width_spaced_gtos_us(1, menu->col2, 0)) >> 1) + 176;
        draw_spaced_text(layer, x + o, y, menu->col2, 0);
    }

    {
        short l = x + 112;
        short r0 = x + 239;
        short b0 = y + 7;
        bounds.edges.left = l;
        bounds.edges.top = y;
        bounds.edges.right = r0;
        bounds.edges.bottom = b0;
        box = bounds;
        draw_rect_poly(layer, &box, color);
    }

    for (i = 0; i < count; i++) {
        int kind = entries->kind;
        int h;

        setup_row_set_color(kind, alpha >> 1);
        switch (kind & 0x1f) {
        case 0:
            h = setup_row_pair_draw(layer, entries->data, x, y + (short)row_y, color, alpha);
            break;
        case 1:
            h = setup_row_single_draw(layer, entries->data, x, y + (short)row_y, color, alpha);
            break;
        case 2:
            h = setup_row_gears_draw(layer, entries->data, x, y + (short)row_y, color, alpha);
            break;
        case 3:
            h = setup_row_text_draw(layer, entries->data, x, y + (short)row_y, color);
            break;
        default:
            h = 0;
            break;
        }

        if (i == selected && (flags & 1)) {
            int lr, lg, lb;
            w = menu_pulse_channel_gtmain(0, half_alpha);
            lr = menu->r * w;
            lg = menu->g * w;
            lb = menu->b * w;
            setup_set_box_edges(&bounds, x, row_y + y, x + 111, h + (row_y + y) - 1);
            box = bounds;
            draw_rect_poly(layer, &box, (((lr >> 8) & 0xff) | (((lg >> 8) & 0xff) << 8)) | (((lb >> 8) & 0xff) << 16));
        }
        row_y += h;
        entries++;
    }

    {
        int tr = menu->r * half_alpha;
        int tg = menu->g * half_alpha;
        int tb = menu->b * half_alpha;
        xm3 = x - 3;
        x242 = x + 242;
        y5 = y + 5;
        ym3 = y - 3;
        x111 = x + 111;
        y7 = y + 7;
        x109 = x + 109;
        font_set_tint((((tr >> 8) & 0xff) | (((tg >> 8) & 0xff) << 8)) | (((tb >> 8) & 0xff) << 16));
    }
    font_set_face(1);
    draw_spaced_text(layer, x, y - 5, menu->title, 0);

    y_end = row_y + y;
    bounds.edges.left = xm3;
    bounds.edges.top = y_end;
    bounds.edges.bottom = y_end + 2;
    bounds.edges.right = x242;
    box = bounds;
    draw_rect_poly(layer, &box, color);

    {
        short r1 = x - 1;
        __asm__ ("" : "=r"(y) : "0"(y) : "memory");
        border_bottom = row_y + y + 2;
        bounds.edges.left = xm3;
        bounds.edges.right = r1;
        bounds.edges.bottom = border_bottom;
        bounds.edges.top = y5;
    }
    box = bounds;
    draw_rect_poly(layer, &box, color);

    bounds.edges.top = ym3;
    bounds.edges.left = x + 240;
    bounds.edges.bottom = border_bottom;
    bounds.edges.right = x242;
    box = bounds;
    draw_rect_poly(layer, &box, color);

    bounds.edges.top = y5;
    bounds.edges.right = x111;
    bounds.edges.left = xm3;
    bounds.edges.bottom = y7;
    box = bounds;
    draw_rect_poly(layer, &box, color);

    bounds.edges.left = x109;
    bounds.edges.top = ym3;
    bounds.edges.bottom = y - 1;
    bounds.edges.right = x242;
    box = bounds;
    draw_rect_poly(layer, &box, color);

    bounds.edges.left = x109;
    bounds.edges.top = ym3;
    bounds.edges.right = x111;
    bounds.edges.bottom = y7;
    box = bounds;
    draw_rect_poly(layer, &box, color);

    {
        short t0 = y + 8;
        short r0 = x + 239;
        short b0 = y_end - 1;
        short l0 = x;
        int lay = layer + 4;
        bounds.edges.left = l0;
        bounds.edges.top = t0;
        bounds.edges.right = r0;
        bounds.edges.bottom = b0;
        half_alpha = alpha >> 4;
        box = bounds;
        {
            int c = half_alpha & 0xff;
            draw_rect_poly(lay, &box, (c | (c << 8)) | (c << 16));
        }
        add_tpage_prim(lay, 512);
    }
}
