typedef union {
    struct { short left, top, right, bottom; } edges;
    int words[2];
} SetupRowBounds;

typedef struct {
    const char *label;
    short val;
    signed char f6;
    signed char f7;
} SetupSingleRow;

int menu_gray_color();
int draw_spaced_text();
void tune_value_text_draw();
int font_set_face();
int font_set_tint();
int draw_rect_outline();

int setup_row_single_draw(int layer, SetupSingleRow *row, int x, int y, int color, int alpha)
{
    SetupRowBounds box;
    SetupRowBounds bounds;
    short right, bottom;
    int endpoint;
    int half_alpha = alpha;

    draw_spaced_text(layer, x + 2, y + 4, row->label, 0);
    endpoint = x + 112;
    right = endpoint;
    bottom = y + 16;
    font_set_face(2);
    half_alpha >>= 1;
    font_set_tint(menu_gray_color(half_alpha));
    tune_value_text_draw(layer + 4, x + 200, y, row->val, row->f6, row->f7, half_alpha, 2);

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
    return 16;
}
