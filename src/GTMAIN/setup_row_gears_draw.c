typedef union {
    struct { short left, top, right, bottom; } edges;
    int words[2];
} SetupRowBounds;

typedef struct {
    const char *label;
    signed char count;
    const char *names[8];
    short values[8];
} SetupGearRatioRow;

int menu_gray_color();
int draw_spaced_text();
void tune_value_text_draw();
int font_draw_mono_string();
int font_set_tint();
int draw_rect_outline();

static inline void set_bounds(SetupRowBounds *b, short left, short top, short right, short bottom)
{
    b->edges.left = left;
    b->edges.top = top;
    b->edges.right = right;
    b->edges.bottom = bottom;
}

int setup_row_gears_draw(int layer, SetupGearRatioRow *row, int x, int y, int color, int alpha)
{
    SetupRowBounds box, bounds;
    /* kept: the plain form compiles differently; cause not established */
    SetupRowBounds unused;
    int count = row->count;
    int i;
    int row_y;
    short right, top, bottom;

    draw_spaced_text(layer, x + 2, y + 4, row->label, 0);
    row_y = y + 2;
    i = 0;
    alpha >>= 1;
    font_set_tint(menu_gray_color(alpha));
    if (count > 0) {
        int number_alpha = alpha;
        const char *names = (const char *)row;
        const char *values = (const char *)row;
        do {
            int three = 3;
            int one = 1;
            font_draw_mono_string(layer, x + 120, row_y, *(const char *const *)(names + (int)&((SetupGearRatioRow *)0)->names));
            tune_value_text_draw(layer, x + 168, row_y, *(const short *)(values + (int)&((SetupGearRatioRow *)0)->values), three, 0, number_alpha, one);
            row_y += 8;
            names += sizeof(row->names[0]);
            values += sizeof(row->values[0]);
            i++;
        } while (i < count);
    }
    row_y = count * 8 + 4;
    right = x + 112;
    bottom = y + row_y;
    top = y;
    set_bounds(&bounds, x, top, right, bottom);
    box = bounds;
    draw_rect_outline(layer, &box, color);
    set_bounds(&bounds, right, top, x + 239, bottom);
    box = bounds;
    draw_rect_outline(layer, &box, color);
    return row_y;
}
