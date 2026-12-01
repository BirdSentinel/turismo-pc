extern char g_gtmain_race_caption_labels[16];
extern int g_gtmain_race_caption_text_base;
int font_set_face();
int font_set_tint();
int font_print_string();

void draw_caption(int ot, int y, int color, int index)
{
    int offset;

    font_set_face(3);
    font_set_tint(color);
    offset = index << 3;
    font_print_string(ot, *(short *)(g_gtmain_race_caption_labels + offset), y, *(int *)((int)&g_gtmain_race_caption_text_base + offset));
}
