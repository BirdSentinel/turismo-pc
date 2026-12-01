int menu_gray_color();
int font_set_face();
int font_set_tint();

void setup_row_set_color(int flags, int level)
{
    int color;

    font_set_face(1);
    if (flags & 0x40) {
        color = menu_gray_color(level >> 2);
    } else if (flags & 0x20) {
        color = menu_gray_color(level >> 1);
    } else {
        color = menu_gray_color(level);
    }
    font_set_tint(color);
}
