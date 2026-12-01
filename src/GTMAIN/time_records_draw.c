/* Draw of the Records screen showing course times: two courses' times over the course grid. */
extern char g_gtmain_records_selected_course;

typedef struct PanelSlotLayout {
    char id[2];
    short x0;
    short y0;
    short x1;
    short y1;
    unsigned char alpha[2];
    char pad[4];
} PanelSlotLayout;

typedef struct PanelRect {
    short x0;
    short y0;
    short x1;
    short y1;
} __attribute__((aligned(4))) PanelRect;

extern char g_gtmain_records_course_grid_state[];
extern int g_gtmain_time_records_table_ptr;
int menu_palette_color_gtmain();
void draw_backdrop();
void draw_course_times();
void menu_list_draw();
int draw_rect_poly();

int time_records_draw(int layer, int x, int y, int state, int alpha)
{
    PanelSlotLayout layout;
    PanelRect rect;
    int records;
    int idx;

    records = g_gtmain_time_records_table_ptr;
    menu_list_draw(&layout, layer, g_gtmain_records_course_grid_state, x + 160, y + 56, alpha, 1);
    idx = layout.id[1];
    if (idx >= 0) {
        draw_course_times(layer, layout.x1, y, layout.alpha[1], idx, records, idx == g_gtmain_records_selected_course);
    }
    idx = layout.id[0];
    draw_course_times(layer, layout.x0, y, layout.alpha[0], idx, records, idx == g_gtmain_records_selected_course);
    rect = ({
        PanelRect r;
        r.x0 = x;
        r.y0 = y + 48;
        r.x1 = x + 319;
        r.y1 = y + 64;
        r;
    });
    draw_rect_poly(layer, &rect, menu_palette_color_gtmain(5, alpha >> 1));
    draw_backdrop(layer, x, y, alpha);
    return 0;
}
