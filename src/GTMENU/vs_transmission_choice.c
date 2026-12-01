/* The VS screen's AT/MT choice for one player (Japan; the Western builds' is transmission_choice.c). */
#include "vs_screen.h"

/* One box per player: x0, y0, x1, y1. */
static short at_boxes[8] = { 273, 237, 353, 253, 273, 422, 353, 438 };
static short mt_boxes[8] = { 353, 237, 433, 253, 353, 422, 433, 438 };
int draw_choice_pair();

void draw_transmission_choice(VsState *vs, int player, int ot, int steady)
{
    draw_choice_pair(vs, vs->transmission[player], ot, &at_boxes[player * 4], &mt_boxes[player * 4], "AT", "MT", steady ? 0 : vs->frame);
}
asm("\t.rdata\n\t.align\t2\n\t.word\t0\n\t.text\n");
