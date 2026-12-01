#include "choice.h"

typedef struct {
    short x0, y0, x1, y1;
} __attribute__((aligned(4))) Rect;


static __inline__ void set_rect(Rect *dst, short x0, short y0, short x1, short y1)
{
    Rect rect;
    rect.x0 = x0;
    rect.y0 = y0;
    rect.x1 = x1;
    rect.y1 = y1;
    *dst = rect;
}

int pack_gray_rgb(int);
int menu_pulse_channel(int, int);
void *add_draw_mode(unsigned int *, unsigned short);
void *add_rect_f4(unsigned int *, unsigned int *, unsigned int);
void bmp_font_select(int);
void font_set_code(int);
void bmp_font_set_color(unsigned int);
int font_string_width_gtos(int, char *);
int bmp_font_draw_string(int, int, int, int);
void *add_rect_outline();

void choice_draw(unsigned int *ot, Choice *choice, int x, int y, int fade,
                   int highlight, int from_left, int below)
{
    Rect rect;
    short center;
    short yy;
    int level;
    char *text;
    int width;
    int title_y;
    int option_y;

    if (choice->countdown > 0) {
        choice->countdown--;
    }
    yy = y;
    if (from_left == 0) {
        center = x + choice->countdown * 160 / 12;
    } else {
        center = x - choice->countdown * 160 / 12;
    }
    level = (fade >> 1) * (12 - choice->countdown) / 12;
    bmp_font_set_color(pack_gray_rgb(level));
    bmp_font_select(1);
    font_set_code(0);
    text = choice->title;
    width = font_string_width_gtos(1, text);
    if (below == 0) {
        title_y = yy - 12;
    } else {
        title_y = yy + 20;
    }
    bmp_font_draw_string((int)ot, center - (width >> 1), title_y, (int)text);
    text = choice->options[0];
    width = font_string_width_gtos(1, text);
    option_y = yy + 3;
    bmp_font_draw_string((int)ot, center - ((width + 96) >> 1), option_y, (int)text);
    text = choice->options[1];
    width = font_string_width_gtos(1, text);
    bmp_font_draw_string((int)ot, center + ((96 - width) >> 1), option_y, (int)text);

    title_y = (level * 51) >> 7;
    set_rect(&rect, center - 96, yy, center - 1, yy + 15);
    add_rect_outline(ot, &rect, pack_gray_rgb(title_y));
    set_rect(&rect, center, yy, center + 95, yy + 15);
    add_rect_outline(ot, &rect, pack_gray_rgb(title_y));
    if (choice->countdown == 0) {
        if (choice->selected == 0) {
            set_rect(&rect, center - 96, yy, center - 1, yy + 15);
        } else {
            set_rect(&rect, center, yy, center + 95, yy + 15);
        }
        if (highlight == 1) {
            add_rect_f4(ot, (unsigned int *)&rect, (menu_pulse_channel(2, fade) & 255) << 16);
        } else {
            add_rect_f4(ot, (unsigned int *)&rect, menu_pulse_channel(2, fade) & 255);
        }
    }
    set_rect(&rect, center - 96, yy, center + 95, yy + 15);
    add_rect_f4(ot, (unsigned int *)&rect, 0x02000000);
    add_draw_mode(ot, 512);
}
