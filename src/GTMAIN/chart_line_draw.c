struct ChartScreenRect {
    short start_x, start_y, end_x, end_y;
} __attribute__((aligned(4)));
struct ChartLineScale {
    short sx;
    short sy;
    short dx;
    short dy;
};
int menu_palette_color_gtmain(int, int);
void draw_line_f2(int, struct ChartScreenRect *, int);

void chart_line_draw(int a0, int a1, int a2, int a3, int a4, int a5, int a6, struct ChartLineScale *a7, int a8, int a9)
{
    struct ChartScreenRect r;
    struct ChartScreenRect line_rect;
    line_rect.start_x = a1 + (a3 * a7->sx) / a7->dx;
    line_rect.start_y = a2 - (a4 * a7->sy) / a7->dy;
    line_rect.end_x = a1 + (a5 * a7->sx) / a7->dx;
    line_rect.end_y = a2 - (a6 * a7->sy) / a7->dy;
    r = line_rect;
    draw_line_f2(a0, &r, menu_palette_color_gtmain(a8, a9) | 0x02000000);
}
