int font_draw_mono_string();
int font_set_face();
int font_set_tint();
int draw_rect_poly();

void draw_gear(int ctx, int x, int y, int box, unsigned char *car)
{
    char text[2];
    int gear;
    int flag;
    int color;

    gear = car[0x48];
    flag = car[0x6c3];
    if (gear != 0) {
        text[0] = gear + '0';
    } else {
        text[0] = 'R';
    }
    text[1] = '\0';
    color = 0x4080;
    if (flag != 1) {
        color = 0x2040;
    }
    font_set_face(2);
    font_set_tint(color);
    font_draw_mono_string(ctx, x, y, text);
    draw_rect_poly(ctx, box, 0);
}
