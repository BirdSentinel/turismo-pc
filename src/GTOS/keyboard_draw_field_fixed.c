typedef union { struct { short x0, y0, x1, y1; } s; int w[2]; } R;
struct Edit { signed char pos; char pad[3]; char *str; unsigned short width; unsigned short count; };
int menu_pulse_channel(int, int);
int font_string_width_gtos(int, char *);
int pack_gray_rgb(int);
void *add_rect_outline();
void bmp_font_select(int);
extern int bmp_font_draw_string();
void keyboard_draw_field_fixed(int a0, struct Edit *a1, int a2, int a3, int a4)
{
    int x;
    int i;
    int n;
    int more;
    short y;
    R r;
    char buf[2];
    R r2;

    more = 1;
    buf[0] = 0;
    buf[1] = 0;
    n = a1->count;
    bmp_font_select(3);
    x = a2 - (n * 12 + (n - 1) * 4);
    for (i = 0; i < n; i++) {
        y = a3 + 26;
        r2.s.x0 = x; r2.s.y0 = y; r2.s.x1 = x + 23; r2.s.y1 = y;
        r = r2;
        if (i == a1->pos) {
            add_rect_outline(a0, &r, menu_pulse_channel(2, a4) & 0xff);
        } else {
            add_rect_outline(a0, &r, pack_gray_rgb(a4 >> 2));
        }
        if (more) {
            buf[0] = a1->str[i];
            if (buf[0] == 0) {
                more = 0;
            } else {
                bmp_font_draw_string(a0, x + ((24 - font_string_width_gtos(3, buf)) >> 1), a3, buf);
            }
        }
        x += 32;
    }
}
