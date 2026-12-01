void font_mono_putc(int);
void font_set_pos(int, int);
void font_set_ot(int);

static void font_mono_puts(int a0, int a1, int a2, char *s)
{
    int c;

    font_set_ot(a0);
    font_set_pos(a1, a2);
    while ((c = *s) != 0) {
        s++;
        font_mono_putc(c);
    }
}
