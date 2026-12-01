typedef union {
    struct { short left, top, right, bottom; } edges;
    int words[2];
} SetupCellRect;

typedef struct {
    const char *label;
    short value1, value2;
    signed char f8, f9;
} SetupPairRow;

int menu_gray_color();
int draw_spaced_text();
void tune_value_text_draw();
int font_set_face();
int font_set_tint();
int draw_rect_outline();

int setup_row_pair_draw(int layer, SetupPairRow *row, int x, int y, int color, int alpha)
{
    SetupCellRect box, bounds;
    short middle, right, bottom;

    font_set_face(1);
    draw_spaced_text(layer, x + 3, y + 4, row->label, 0);
    middle = x + 112;
    bottom = y + 17;
    right = x + 176;

    bounds.edges.left = x;
    bounds.edges.top = y;
    bounds.edges.right = middle;
    bounds.edges.bottom = bottom;
    box = bounds;
    font_set_face(2);
    alpha >>= 1;
    font_set_tint(menu_gray_color(alpha));
    tune_value_text_draw(layer + 4, x + 148, y, row->value1, row->f8, row->f9, alpha, 2);
    tune_value_text_draw(layer + 4, x + 212, y, row->value2, row->f8, row->f9, alpha, 2);
    draw_rect_outline(layer, &box, color);

    bounds.edges.left = middle;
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
