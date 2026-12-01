void font_draw_char(int);
void font_set_pos(int, int);
void font_set_ot(int);

void font_draw_mono_string(int a0, int a1, int a2, char *s)
{
    int c;

    font_set_ot(a0);
    font_set_pos(a1, a2);
    while ((c = *s) != 0) {
        s++;
        font_draw_char(c);
    }
}
