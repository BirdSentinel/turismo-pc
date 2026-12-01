extern char g_gtmain_track_banner_labels[];
extern int g_gtmain_track_banner_text_base;
int font_set_face();
int font_set_tint();
int font_print_string();

static void draw_race_label_by_index(int ot, int y, int color, int index)
{
    int offset;

    font_set_face(2);
    font_set_tint(color);
    offset = index << 3;
    font_print_string(ot, *(short *)(g_gtmain_track_banner_labels + offset), y, *(int *)((char *)&g_gtmain_track_banner_text_base + offset));
}
