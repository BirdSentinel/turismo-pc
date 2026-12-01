int font_set_face();
int font_set_tint();
int font_string_width();
int font_print_string();
int draw_rect_poly();
int draw_rect_outline();

/* box: x0, y0, x1, y1 */
void draw_choice_box(unsigned int *ot, unsigned int fill, const char *label, short *box, int left)
{
    int width;

    font_set_face(1);
    font_set_tint(0x808080);
    width = font_string_width(1, label);
    font_print_string(ot, left + (box[2] - box[0] - width) / 2, box[1] + 4, label);
    draw_rect_outline(ot, box, 0x404040);
    draw_rect_poly(ot, box, fill);
}
