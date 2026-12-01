int menu_gray_color();
void font_set_face();
void font_set_mode();
void font_set_tint();

void mc_set_text_style_west(int brightness)
{
    int v1;

    font_set_face(2);
    font_set_mode(2);
    v1 = menu_gray_color(brightness >> 1);
    font_set_tint(v1);
}
