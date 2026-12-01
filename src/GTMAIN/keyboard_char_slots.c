/* Keyboard text field with a separate slot for each character. */
typedef union { struct { short x0, y0, x1, y1; } s; int w[2]; } R;
struct Edit { signed char pos; char pad[3]; char *str; unsigned short width; unsigned short count; };
int menu_pulse_channel_gtmain(int, int); int font_string_width(int, char *);
int menu_gray_color(int); void draw_rect_outline(int, R *, int);
void font_set_face(int); void font_print_string(int, int, int, char *);

static void keyboard_draw_char_slots(int ot, struct Edit *kb, int center_x, int top, int shade)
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
    n = kb->count;
    font_set_face(3);
    x = center_x - (n * 12 + (n - 1) * 4);
    for (i = 0; i < n; i++) {
        y = top + 26;
        r2.s.x0 = x; r2.s.y0 = y; r2.s.x1 = x + 23; r2.s.y1 = y;
        r = r2;
        if (i == kb->pos) {
            draw_rect_outline(ot, &r, menu_pulse_channel_gtmain(2, shade) & 0xff);
        } else {
            draw_rect_outline(ot, &r, menu_gray_color(shade >> 2));
        }
        if (more) {
            buf[0] = kb->str[i];
            if (buf[0] == 0) {
                more = 0;
            } else {
                font_print_string(ot, x + ((24 - font_string_width(3, buf)) >> 1), top, buf);
            }
        }
        x += 32;
    }
}
asm("\t.globl\tkeyboard_draw_field_fixed\nkeyboard_draw_field_fixed = keyboard_draw_char_slots\n");
