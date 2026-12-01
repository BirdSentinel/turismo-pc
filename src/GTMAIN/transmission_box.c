/* AT and MT boxes on the license test screen. */
#include "transmission_box.h"

void font_set_face(int);
void font_set_tint(unsigned int);
int font_string_width(int, char *);
int font_print_string(int, int, int, int);
void *draw_rect_poly(unsigned int *, unsigned int *, unsigned int);
int draw_rect_outline(unsigned int *, unsigned int *, unsigned int);

enum { TRANSMISSION_BOX_FONT = 1 };

void draw_transmission_box(unsigned int *ot, unsigned int color, const char *label,
                           const short box[4], int x)
{
    int space;

    font_set_face(TRANSMISSION_BOX_FONT);
    font_set_tint(0x808080);
    space = 0x60 - font_string_width(TRANSMISSION_BOX_FONT, (char *)label);
    font_print_string((int)ot, x + space / 2, 0xd5, (int)label);
    draw_rect_outline(ot, (unsigned int *)box, 0x404040);
    draw_rect_poly(ot, (unsigned int *)box, color);
}
