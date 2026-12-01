/* Race display: one tyre's temperature bar, filled in the colour of its temperature. */
int tire_temperature_color();
int draw_rect_poly();

void draw_tire_temperature_bar(int ot, int x, int y, int temperature_index)
{
    int color;
    short rect[4];

    rect[0] = x;
    rect[1] = y;
    rect[2] = x + 2;
    rect[3] = y + 6;
    color = tire_temperature_color(temperature_index);
    draw_rect_poly(ot, rect, color);
}
