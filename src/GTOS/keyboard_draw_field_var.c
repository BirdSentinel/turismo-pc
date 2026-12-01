typedef union { struct { short x0, y0, x1, y1; } s; int w[2]; } R;
struct Edit { signed char pos; char pad[3]; char *str; unsigned short width; };
int menu_pulse_channel(int, int); int font_string_width_gtos(int, char *);
void draw_arrow_up(int, int, int, int); void draw_arrow_down(int, int, int, int);
int pack_gray_rgb(int); void *add_rect_outline();
void bmp_font_select(int); void bmp_font_draw_string(int, int, int, char *);
void keyboard_draw_field_var(int a0, struct Edit *a1, int a2, int a3, int a4) {
    int col; char *str; char *cp; unsigned char saved; int cx; R r, r2;
    a2 -= a1->width >> 1;
    col = menu_pulse_channel(2, a4) & 0xff;
    str = a1->str; cp = str + a1->pos; saved = *cp; *cp = 0;
    cx = a2 + font_string_width_gtos(2, str); *cp = saved;
    draw_arrow_up(a0, cx, a3 + 27, col);
    draw_arrow_down(a0, cx, a3 + 8, col);
    r2.s.x0 = a2; r2.s.y0 = a3 + 26; r2.s.x1 = a1->width + a2 - 1; r2.s.y1 = a3 + 26;
    r = r2;
    add_rect_outline(a0, &r, pack_gray_rgb(a4 >> 2));
    bmp_font_select(2);
    bmp_font_draw_string(a0, a2, a3 + 8, a1->str);
}
