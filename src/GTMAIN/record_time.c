/* One record time row: a rule in the row colour, its label and the record entry's time. */
int menu_palette_color_gtmain();
int menu_gray_color();
int draw_spaced_text();
int draw_record_row();
int font_set_face();
int font_set_tint();
int draw_rect_outline();

typedef union {
    struct {
        short left, top, right, bottom;
    } edges;
    int words[2];
} Box;

typedef struct {
    char lead_padding[12];
    int time;
    unsigned short flags;
} TimeEntry;

void draw_record_time(int layer, int x, int y, int fade, TimeEntry *entry, const char *label, int colour)
{
    Box box;
    Box bounds;
    short top, right;
    int left, half;

    font_set_face(2);
    top = y - 2;
    right = x + 197;
    left = x - 122;
    bounds.edges.left = left;
    bounds.edges.top = top;
    bounds.edges.right = right;
    bounds.edges.bottom = top;
    box = bounds;
    draw_rect_outline(layer, &box, menu_palette_color_gtmain(colour, fade) | 0x2000000);
    half = fade >> 1;
    font_set_tint(menu_gray_color(half));
    draw_spaced_text(layer, left, y - 18, label, 0);
    draw_record_row(layer, -1, 1, x - 130, y, half, entry, entry->time, entry->flags, 1, 1);
}
