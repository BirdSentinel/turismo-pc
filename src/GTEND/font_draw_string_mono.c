void font_putc_mono(int);
void font_set_pos(int, int);
void font_begin_ot(int);

static void font_draw_string_mono(int a0, int a1, int a2, char *s)
{
    int c;

    font_begin_ot(a0);
    font_set_pos(a1, a2);
    while ((c = *s) != 0) {
        s++;
        font_putc_mono(c);
    }
}
