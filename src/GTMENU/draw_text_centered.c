/* A line of text centred across a box at a given height, eight pixels a byte (Japan). */
#include <string.h>
#include "menu_box.h"

int draw_kanji_text();

void draw_text_centered(int ot, struct MenuBox *bounds, int y, unsigned int color, char *text)
{
    unsigned int width = bounds->right - bounds->left;
    int left = bounds->left;
    int w;

    w = strlen(text) * 8;
    draw_kanji_text(ot, (short)(left + ((width - w) >> 1)), (short)y, color, 0, text);
}
